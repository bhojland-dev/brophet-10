#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <cmath>
#include <random>
#include "Patch.h"

// The Brophet-10 sound engine, modelled on the signal path of the classic five-voice American
// polysynth from 1978 in its modern ten-voice form:
//   10 voices, each: OSC A (saw and/or pulse, can be synced to B) and OSC B (saw, triangle,
//   pulse; LO FREQ and KEYBOARD switches) -> MIXER (A, B, noise) -> 4-pole resonant low-pass
//   filter (REV 1/2 or REV 3 character) with its own ADSR -> VCA with its own ADSR.
//   POLY-MOD: the filter envelope and OSC B modulate OSC A's frequency, A's pulse width and the
//   filter, per voice (the source of its FM and sync sweeps). WHEEL-MOD: LFO and/or noise,
//   by the initial amount plus the mod wheel, onto A, B, both pulse widths and the filter.
//   VINTAGE adds the small per-voice differences and drift of the old analog voices.
namespace brophet
{
    struct Controls
    {
        float pitchWheel = 0.0f;   // -1..1 (the on-screen wheel; MIDI pitch bend is added)
        float modWheel = 0.0f;     // 0..1 (the on-screen wheel; MIDI CC 1 is added)
        float masterTune = 0.5f;   // knob, 0.5 = A 440
        float volume = 0.75f;
        bool hold = false;         // RELEASE/HOLD
        bool a440 = false;         // A440 reference tone
        int bendRange = 2;         // semitones
    };

    namespace detail
    {
        // Output gain: one key at the default VOLUME peaks around -9 dBFS, like a hardware synth
        // into a line input. Before 0.1.1 it came out about 9.5 dB lower.
        constexpr float outputGain = 2.0f;

        // The output stage: clean up to 0.6, then a smooth knee up to 0.98 (-0.2 dBFS).
        inline float softLimit (float x)
        {
            const float a = std::abs (x);
            if (a <= 0.6f) return x;
            return std::copysign (0.6f + 0.38f * std::tanh ((a - 0.6f) / 0.38f), x);
        }

        inline float polyBlep (float t, float dt)
        {
            if (t < dt) { t /= dt; return t + t - t * t - 1.0f; }
            if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
            return 0.0f;
        }

        struct OnePole
        {
            float y = 0.0f, a = 0.0f;
            void set (double sr, double ms) { a = (float) std::exp (-1.0 / (sr * ms * 0.001)); }
            float operator() (float x) { y = x + (y - x) * a; return y; }
        };

        inline float expMap (float v, float lo, float hi) { return lo * std::pow (hi / lo, juce::jlimit (0.0f, 1.0f, v)); }
        // Envelope knob: 1 ms at 0, `longest` seconds at 10, cubic in between (like the original's exponential pots).
        inline float envTime (float v, float longest) { v = juce::jlimit (0.0f, 1.0f, v); return 0.001f + longest * v * v * v; }
        // Oscillator FREQUENCY knob: 4 octaves in semitone steps, 0.5 = no transpose.
        inline float oscSemis (float v) { return std::round (juce::jlimit (0.0f, 1.0f, v) * 48.0f) - 24.0f; }
    }

    class Engine
    {
    public:
        static constexpr int numVoices = 10;

        void prepare (double sampleRate)
        {
            sr = sampleRate;
            for (auto& v : voices) v = Voice {};
            for (auto& s : smooth) s.set (sr, 5.0);
            std::mt19937 r (10);
            std::uniform_real_distribution<float> u (-1.0f, 1.0f);
            for (auto& v : voices)
            {
                v.vDetuneA = u (r); v.vDetuneB = u (r); v.vCutoff = u (r); v.vEnv = u (r); v.vPw = u (r);
            }
            lfoPhase = 0.0; noiseLp = 0.0f; a440Phase = 0.0;
            dc = dcX = 0.0f;
            heldNotes.clear();
        }

        void setPatch (const Patch& p)
        {
            if (p.unison != patch.unison) allNotesOff();
            patch = p;
        }
        const Patch& getPatch() const { return patch; }

        void setControls (const Controls& c)
        {
            const bool wasHolding = controls.hold;
            controls = c;
            if (wasHolding && ! c.hold && ! midiSustain) releaseHeld();
        }

        void allNotesOff()
        {
            for (auto& v : voices) { if (v.gate || v.sustained) v.releaseNow(); v.gate = false; v.sustained = false; }
            heldNotes.clear();
        }

        void process (juce::AudioBuffer<float>& buffer, const juce::MidiBuffer& midi)
        {
            const int n = buffer.getNumSamples();
            int pos = 0;
            for (const auto m : midi)
            {
                const int at = juce::jlimit (0, n, m.samplePosition);
                render (buffer, pos, at - pos);
                pos = at;
                handle (m.getMessage());
            }
            render (buffer, pos, n - pos);
        }

        int activeVoices() const
        {
            int c = 0;
            for (auto& v : voices) if (v.active) ++c;
            return c;
        }

        void noteOn (int note, float velocity)
        {
            if (patch.unison) { unisonOn (note, velocity); return; }

            int chosen = -1;
            for (int i = 0; i < numVoices; ++i)   // a voice already playing this note
                if (voices[(size_t) i].active && voices[(size_t) i].note == note && ! voices[(size_t) i].gate) { chosen = i; break; }
            for (int i = 0; chosen < 0 && i < numVoices; ++i)
            {
                const int k = (nextVoice + i) % numVoices;
                if (! voices[(size_t) k].active) chosen = k;
            }
            if (chosen < 0)   // the voice released longest ago
            {
                juce::uint64 oldest = ~(juce::uint64) 0;
                for (int i = 0; i < numVoices; ++i)
                {
                    const auto& v = voices[(size_t) i];
                    if (! v.gate && ! v.sustained && v.age < oldest) { oldest = v.age; chosen = i; }
                }
            }
            if (chosen < 0)   // all ten held: the oldest
            {
                chosen = 0;
                for (int i = 1; i < numVoices; ++i)
                    if (voices[(size_t) i].age < voices[(size_t) chosen].age) chosen = i;
            }
            nextVoice = (chosen + 1) % numVoices;
            start (voices[(size_t) chosen], note, velocity, lastNote);
            lastNote = note;
        }

        void noteOff (int note)
        {
            if (patch.unison) { unisonOff (note); return; }
            for (auto& v : voices)
                if (v.gate && v.note == note)
                {
                    v.gate = false;
                    if (controls.hold || midiSustain) v.sustained = true;
                    else v.releaseNow();
                }
        }

    private:
        struct Env
        {
            enum class Stage { idle, attack, decay, release };
            Stage stage = Stage::idle;
            float value = 0.0f;
        };

        struct Voice
        {
            int note = 60;
            bool gate = false, sustained = false, active = false;
            float velocity = 0.8f;
            juce::uint64 age = 0;
            float pitch = 60.0f;          // glides towards note
            float phaseA = 0.0f, phaseB = 0.0f;
            float lastB = 0.0f;           // OSC B's last output, for POLY-MOD
            Env fenv, aenv;
            float s1 = 0, s2 = 0, s3 = 0, s4 = 0, pre = 0;
            float unisonDetune = 0.0f;
            // Vintage: fixed differences between voices (-1..1) and a slow drift.
            float vDetuneA = 0, vDetuneB = 0, vCutoff = 0, vEnv = 0, vPw = 0;
            float drift = 0.0f, driftTarget = 0.0f;
            int driftCount = 0;

            void releaseNow() { fenv.stage = Env::Stage::release; aenv.stage = Env::Stage::release; }
        };

        void start (Voice& v, int note, float velocity, int fromNote)
        {
            const bool wasActive = v.active;
            v.note = note;
            v.velocity = velocity;
            v.gate = true;
            v.sustained = false;
            v.age = ++ageCounter;
            v.fenv.stage = Env::Stage::attack;
            v.aenv.stage = Env::Stage::attack;
            if (! wasActive)
            {
                v.phaseA = v.phaseB = 0.0f;
                v.fenv.value = v.aenv.value = 0.0f;
                v.s1 = v.s2 = v.s3 = v.s4 = v.pre = 0.0f;
                v.pitch = (float) (patch.glide > 0.001f && fromNote >= 0 ? fromNote : note);
            }
            if (patch.glide <= 0.001f) v.pitch = (float) note;
            v.active = true;
        }

        // UNISON: all ten voices on the last note held, slightly spread.
        void unisonOn (int note, float velocity)
        {
            heldNotes.removeFirstMatchingValue (note);
            heldNotes.add (note);
            for (int i = 0; i < numVoices; ++i)
            {
                auto& v = voices[(size_t) i];
                v.unisonDetune = ((float) i - 4.5f) / 4.5f;
                start (v, note, velocity, lastNote);
            }
            lastNote = note;
        }

        void unisonOff (int note)
        {
            const bool wasLast = ! heldNotes.isEmpty() && heldNotes.getLast() == note;
            heldNotes.removeFirstMatchingValue (note);
            if (! wasLast) return;
            if (! heldNotes.isEmpty())
            {
                // Back to the previous key still held, without a new attack.
                const int prev = heldNotes.getLast();
                for (auto& v : voices) { v.note = prev; if (patch.glide <= 0.001f) v.pitch = (float) prev; }
                lastNote = prev;
                return;
            }
            for (auto& v : voices)
                if (v.gate)
                {
                    v.gate = false;
                    if (controls.hold || midiSustain) v.sustained = true;
                    else v.releaseNow();
                }
        }

        void releaseHeld()
        {
            for (auto& v : voices)
                if (v.sustained) { v.sustained = false; v.releaseNow(); }
        }

        void handle (const juce::MidiMessage& m)
        {
            if (m.isNoteOn()) noteOn (m.getNoteNumber(), m.getFloatVelocity());
            else if (m.isNoteOff()) noteOff (m.getNoteNumber());
            else if (m.isPitchWheel()) midiBend = (float) (m.getPitchWheelValue() - 8192) / 8192.0f;
            else if (m.isController() && m.getControllerNumber() == 1) midiMod = (float) m.getControllerValue() / 127.0f;
            else if (m.isController() && m.getControllerNumber() == 64)
            {
                const bool on = m.getControllerValue() >= 64;
                if (midiSustain && ! on && ! controls.hold) releaseHeld();
                midiSustain = on;
            }
            else if (m.isChannelPressure()) pressure = (float) m.getChannelPressureValue() / 127.0f;
            else if (m.isAftertouch()) pressure = (float) m.getAfterTouchValue() / 127.0f;
            else if (m.isAllNotesOff() || m.isAllSoundOff()) allNotesOff();
        }

        static void runEnv (Env& e, bool, float attackStep, float decayCoef, float sustain, float releaseCoef)
        {
            switch (e.stage)
            {
                case Env::Stage::attack:
                    e.value += attackStep;
                    if (e.value >= 1.0f) { e.value = 1.0f; e.stage = Env::Stage::decay; }
                    break;
                case Env::Stage::decay: e.value = sustain + (e.value - sustain) * decayCoef; break;
                case Env::Stage::release: e.value *= releaseCoef; break;
                case Env::Stage::idle: break;
            }
        }

        float white() { return dist (rng); }

        void render (juce::AudioBuffer<float>& buffer, int start, int count)
        {
            if (count <= 0) return;
            const float invSr = (float) (1.0 / sr);
            const auto& p = patch;
            constexpr float twoPi = juce::MathConstants<float>::twoPi;

            const float lfoHz = detail::expMap (p.lfoFreq, 0.04f, 30.0f);
            const float vin = p.vintage;
            // Envelope times; VINTAGE spreads them a little per voice.
            const float fAtt = detail::envTime (p.fA, 10.0f), fDec = detail::envTime (p.fD, 14.0f), fRel = detail::envTime (p.fR, 14.0f);
            const float aAtt = detail::envTime (p.aA, 10.0f), aDec = detail::envTime (p.aD, 14.0f), aRel = detail::envTime (p.aR, 14.0f);
            const float glideTime = p.glide <= 0.001f ? 0.0f : 0.004f + 2.5f * p.glide * p.glide;
            const float glideCoef = glideTime > 0.0f ? std::exp (-invSr / (glideTime * 0.35f)) : 0.0f;
            const float semisA = detail::oscSemis (p.oscAFreq);
            const float semisB = detail::oscSemis (p.oscBFreq) + (p.oscBFine - 0.5f) * 2.0f;
            const float tune = (controls.masterTune - 0.5f) * 2.0f;
            const float bend = juce::jlimit (-1.0f, 1.0f, controls.pitchWheel + midiBend) * (float) controls.bendRange;
            const float atAmount = pressure;
            const float wheelAmount = juce::jlimit (0.0f, 1.0f, p.lfoAmount + juce::jmax (controls.modWheel, midiMod)
                                                    + ((p.aftertouch & 2) ? atAmount : 0.0f));
            const float kbdTrack = p.filterKbd == 0 ? 0.0f : (p.filterKbd == 1 ? 0.5f : 1.0f);
            const bool rev3 = p.filterRev == 1;
            const float kMax = rev3 ? 4.05f : 3.9f;
            const float bassComp = rev3 ? 0.35f : 0.6f;
            const float drive = rev3 ? 1.35f : 1.0f;
            const float preA = std::exp (-twoPi * 9000.0f * invSr);   // REV 1/2's softer top
            const float noiseA = std::exp (-twoPi * 18.0f * invSr);
            const float unisonGain = p.unison ? 0.3f : 1.0f;

            auto* left = buffer.getWritePointer (0);
            auto* right = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : nullptr;

            for (int i = start; i < start + count; ++i)
            {
                const float cutoffK = smooth[0] (p.cutoff), resK = smooth[1] (p.resonance);
                const float mixA = smooth[2] (p.mixA), mixB = smooth[3] (p.mixB), mixN = smooth[4] (p.mixNoise);
                const float pwAk = smooth[5] (p.oscAPw), pwBk = smooth[6] (p.oscBPw);
                const float vol = smooth[7] (controls.volume);
                const float envAmt = smooth[8] (p.filtEnv);
                const float pmEnvAmt = smooth[9] (p.pmFiltEnv), pmBAmt = smooth[10] (p.pmOscB);

                // LFO: saw (ramp up), triangle and square (unipolar, for trills), added.
                lfoPhase += lfoHz * invSr;
                if (lfoPhase >= 1.0) lfoPhase -= 1.0;
                const float ph = (float) lfoPhase;
                float lfo = 0.0f;
                if (p.lfoSaw) lfo += 2.0f * ph - 1.0f;
                if (p.lfoTri) lfo += ph < 0.5f ? 4.0f * ph - 1.0f : 3.0f - 4.0f * ph;
                if (p.lfoSq) lfo += ph < 0.5f ? 1.0f : 0.0f;
                // Noise for WHEEL-MOD: low-passed white noise, a random wobble.
                const float wn = white() * 2.2f;
                noiseLp = wn + (noiseLp - wn) * noiseA;
                const float wmSource = (1.0f - p.wmMix) * lfo + p.wmMix * juce::jlimit (-1.0f, 1.0f, noiseLp * 6.0f);
                const float wm = wmSource * wheelAmount;
                const float wmPitch = wm * wheelAmount * 7.0f;   // semitones (amount squared, as it feels on the knob)

                const float k = kMax * std::pow (resK, 0.9f);
                float mix = 0.0f;

                for (auto& v : voices)
                {
                    if (! v.active) continue;

                    // Vintage drift: a new random target now and then, approached slowly.
                    if (--v.driftCount <= 0)
                    {
                        v.driftCount = (int) (sr * 0.35);
                        v.driftTarget = white();
                    }
                    v.drift += (v.driftTarget - v.drift) * 0.00002f;

                    const float envScale = 1.0f + vin * 0.18f * v.vEnv;
                    runEnv (v.fenv, v.gate, invSr / (fAtt * envScale), std::exp (-4.0f * invSr / (fDec * envScale)), p.fS, std::exp (-4.0f * invSr / (fRel * envScale)));
                    runEnv (v.aenv, v.gate, invSr / (aAtt * envScale), std::exp (-4.0f * invSr / (aDec * envScale)), p.aS, std::exp (-4.0f * invSr / (aRel * envScale)));

                    // Glide.
                    if (glideCoef > 0.0f) v.pitch = (float) v.note + (v.pitch - (float) v.note) * glideCoef;
                    else v.pitch = (float) v.note;

                    const float vel = v.velocity;
                    const float fenv = v.fenv.value * ((p.velocity & 1) ? (0.25f + 0.75f * vel) : 1.0f);
                    const float spread = p.unison ? v.unisonDetune * (0.06f + 0.1f * vin) : 0.0f;
                    const float vintageA = vin * (0.12f * v.vDetuneA + 0.10f * v.drift);
                    const float vintageB = vin * (0.12f * v.vDetuneB - 0.10f * v.drift);
                    const float base = v.pitch - 69.0f + tune + bend;

                    // POLY-MOD sources (per voice): the filter envelope and OSC B's last output.
                    const float pm = fenv * pmEnvAmt * pmEnvAmt + v.lastB * pmBAmt * pmBAmt;

                    // OSC B.
                    float pitchB = (p.oscBKbd ? base : (48.0f - 69.0f + tune)) + semisB + vintageB - spread;
                    if (p.oscBLo) pitchB -= 72.0f;
                    if (p.wmFreqB) pitchB += wmPitch;
                    const float hzB = 440.0f * std::exp2 (pitchB / 12.0f);
                    const float dtB = juce::jlimit (1.0e-7f, 0.45f, hzB * invSr);
                    float pwB = 0.5f + 0.47f * (pwBk * 2.0f - 1.0f) + vin * 0.01f * v.vPw;
                    if (p.wmPwB) pwB += 0.45f * wm;
                    pwB = juce::jlimit (0.03f, 0.97f, pwB);
                    v.phaseB += dtB;
                    bool bWrapped = false;
                    float bFrac = 0.0f;
                    if (v.phaseB >= 1.0f) { v.phaseB -= 1.0f; bWrapped = true; bFrac = v.phaseB / dtB; }
                    const float tB = v.phaseB;
                    float oscB = 0.0f;
                    if (p.oscBSaw) oscB += (2.0f * tB - 1.0f) - detail::polyBlep (tB, dtB);
                    if (p.oscBTri) oscB += tB < 0.5f ? 4.0f * tB - 1.0f : 3.0f - 4.0f * tB;
                    if (p.oscBSq)
                    {
                        float sq = tB < pwB ? 1.0f : -1.0f;
                        sq += detail::polyBlep (tB, dtB);
                        float t2 = tB - pwB; if (t2 < 0.0f) t2 += 1.0f;
                        sq -= detail::polyBlep (t2, dtB);
                        oscB += sq;
                    }
                    v.lastB = juce::jlimit (-1.0f, 1.0f, oscB);

                    // OSC A, with POLY-MOD and WHEEL-MOD.
                    float pitchA = base + semisA + vintageA + spread;
                    if (p.pmFreqA) pitchA += pm * 36.0f;
                    if (p.wmFreqA) pitchA += wmPitch;
                    const float hzA = 440.0f * std::exp2 (juce::jlimit (-140.0f, 70.0f, pitchA) / 12.0f);
                    const float dtA = juce::jlimit (1.0e-7f, 0.45f, hzA * invSr);
                    float pwA = 0.5f + 0.47f * (pwAk * 2.0f - 1.0f) - vin * 0.01f * v.vPw;
                    if (p.pmPwA) pwA += 0.45f * pm;
                    if (p.wmPwA) pwA += 0.45f * wm;
                    pwA = juce::jlimit (0.03f, 0.97f, pwA);

                    float oscA = 0.0f;
                    v.phaseA += dtA;
                    bool synced = false;
                    float before = 0.0f;
                    if (p.sync && bWrapped)
                    {
                        // Hard sync: A restarts with B. The jump is band limited like a reset.
                        before = juce::jlimit (0.0f, 1.0f, v.phaseA - bFrac * dtA);
                        v.phaseA = bFrac * dtA;
                        synced = true;
                    }
                    if (v.phaseA >= 1.0f) v.phaseA -= std::floor (v.phaseA);
                    const float tA = v.phaseA;
                    if (p.oscASaw) oscA += (2.0f * tA - 1.0f) - detail::polyBlep (tA, dtA);
                    if (p.oscASq)
                    {
                        float sq = tA < pwA ? 1.0f : -1.0f;
                        sq += detail::polyBlep (tA, dtA);
                        float t2 = tA - pwA; if (t2 < 0.0f) t2 += 1.0f;
                        sq -= detail::polyBlep (t2, dtA);
                        oscA += sq;
                    }
                    if (synced)
                    {
                        // The resets above assume full jumps; correct them to the jump that happened.
                        const float blep = detail::polyBlep (tA, dtA);
                        if (p.oscASaw) oscA += (1.0f - before) * blep;
                        if (p.oscASq && before < pwA) oscA -= blep;
                    }

                    // MIXER.
                    float x = oscA * mixA * mixA + oscB * mixB * mixB + white() * mixN * mixN * 0.9f;
                    x = x * 0.55f + white() * 0.0002f;

                    // FILTER: cutoff in octaves above 10 Hz.
                    float oct = cutoffK * 11.0f
                              + kbdTrack * (v.pitch - 60.0f) / 12.0f
                              + envAmt * fenv * 9.0f
                              + vin * 0.25f * v.vCutoff;
                    if (p.pmFilter) oct += pm * 6.0f;
                    if (p.wmFilter) oct += wm * 4.0f;
                    if (p.aftertouch & 1) oct += atAmount * 2.5f;
                    const float fc = juce::jlimit (8.0f, (float) sr * 0.45f, 10.0f * std::exp2 (oct));
                    const float g = std::tan (juce::MathConstants<float>::pi * fc * invSr);
                    const float G = g / (1.0f + g);
                    const float inv = 1.0f / (1.0f + g);
                    if (! rev3) { v.pre = x + (v.pre - x) * preA; x = v.pre; }
                    const float S = G * G * G * v.s1 * inv + G * G * v.s2 * inv + G * v.s3 * inv + v.s4 * inv;
                    const float G4 = G * G * G * G;
                    const float y4est = (G4 * x + S) / (1.0f + k * G4);
                    float u = x * drive - k * y4est;
                    u = std::tanh (u) ;
                    auto stage = [G] (float in, float& s) { const float vv = (in - s) * G; const float y = vv + s; s = y + vv; return y; };
                    const float y1 = stage (u, v.s1);
                    const float y2 = stage (y1, v.s2);
                    const float y3 = stage (y2, v.s3);
                    const float y4 = stage (y3, v.s4);
                    const float filtered = y4 * (1.0f + bassComp * k) / drive;

                    float amp = v.aenv.value;
                    if (p.velocity & 2) amp *= 0.2f + 0.8f * vel;
                    mix += filtered * amp;

                    if (v.aenv.stage == Env::Stage::release && v.aenv.value < 0.0001f)
                    {
                        v.active = false;
                        v.aenv.stage = v.fenv.stage = Env::Stage::idle;
                        v.aenv.value = v.fenv.value = 0.0f;
                        v.s1 = v.s2 = v.s3 = v.s4 = v.pre = 0.0f;
                    }
                }

                float y = mix * 0.42f * unisonGain;
                if (controls.a440)
                {
                    a440Phase += 440.0 * invSr;
                    if (a440Phase >= 1.0) a440Phase -= 1.0;
                    y += 0.25f * std::sin (twoPi * (float) a440Phase);
                }
                // DC blocker, volume, and the output stage's gentle limit.
                const float yy = y - dcX + 0.9995f * dc; dcX = y; dc = yy;
                const float out = detail::softLimit (yy * vol * vol * 1.6f * detail::outputGain);
                if (right != nullptr) { left[i] += out; right[i] += out; }
                else left[i] += out;
            }
        }

        double sr = 48000.0;
        Patch patch;
        Controls controls;
        std::array<Voice, numVoices> voices {};
        int nextVoice = 0, lastNote = -1;
        juce::uint64 ageCounter = 0;
        juce::Array<int> heldNotes;
        std::array<detail::OnePole, 11> smooth {};
        double lfoPhase = 0.0, a440Phase = 0.0;
        float noiseLp = 0.0f;
        bool midiSustain = false;
        float midiBend = 0.0f, midiMod = 0.0f, pressure = 0.0f;
        float dc = 0.0f, dcX = 0.0f;
        std::minstd_rand rng { 10 };
        std::uniform_real_distribution<float> dist { -1.0f, 1.0f };
    };
}

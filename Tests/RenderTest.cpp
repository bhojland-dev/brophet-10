// Offline test of the Brophet-10 sound engine: plays every factory program, checks that it
// sounds, does not clip and goes quiet after the release; checks the ten voices, UNISON, HOLD
// and the program file format; and writes a demo WAV (a tour of the programs).
//   BrophetRenderTest [demo.wav]      BrophetRenderTest --levels
#include <juce_audio_formats/juce_audio_formats.h>
#include <iostream>
#include <set>
#include "ProphetEngine.h"
#include "Presets.h"
#include "PatchFile.h"

namespace
{
    constexpr double sr = 48000.0;
    int failures = 0;

    void check (bool ok, const juce::String& what)
    {
        if (! ok) { ++failures; std::cout << "FAIL: " << what << "\n"; }
    }

    struct Stats { float peak = 0, rms = 0; };
    Stats stats (const juce::AudioBuffer<float>& b, int start, int len)
    {
        Stats s; double sum = 0;
        len = std::min (len, b.getNumSamples() - start);
        for (int ch = 0; ch < b.getNumChannels(); ++ch)
            for (int i = start; i < start + len; ++i)
            {
                const float x = b.getSample (ch, i);
                s.peak = std::max (s.peak, std::abs (x));
                sum += (double) x * x;
            }
        s.rms = (float) std::sqrt (sum / std::max (1, len * b.getNumChannels()));
        return s;
    }

    void render (brophet::Engine& e, juce::AudioBuffer<float>& out, const juce::MidiBuffer& midi)
    {
        const int block = 256;
        for (int pos = 0; pos < out.getNumSamples(); pos += block)
        {
            const int n = std::min (block, out.getNumSamples() - pos);
            juce::MidiBuffer part;
            for (const auto m : midi)
                if (m.samplePosition >= pos && m.samplePosition < pos + n)
                    part.addEvent (m.getMessage(), m.samplePosition - pos);
            juce::AudioBuffer<float> chunk (out.getArrayOfWritePointers(), 2, pos, n);
            e.process (chunk, part);
        }
    }

    bool isLow (const std::string& name) { return juce::String (name).containsIgnoreCase ("bass"); }
    bool isSolo (const brophet::Patch& p)
    {
        const juce::String n (p.name);
        return p.unison || n.containsIgnoreCase ("lead") || n.containsIgnoreCase ("solo") || n.containsIgnoreCase ("sync")
            || n.containsIgnoreCase ("sweep") || n == "Space Wind" || n == "Laser Drops";
    }

    // Plays a chord (a low note for basses, one note for leads) for `hold` s, then `tail` s more.
    juce::AudioBuffer<float> play (const brophet::Patch& p, double hold, double tail)
    {
        brophet::Engine e;
        e.prepare (sr);
        e.setPatch (p);
        juce::MidiBuffer midi;
        std::vector<int> notes = isLow (p.name) ? std::vector<int> { 36 } : std::vector<int> { 57, 60, 64, 67 };
        if (isSolo (p) && ! isLow (p.name)) notes = { 64 };
        for (int k : notes) midi.addEvent (juce::MidiMessage::noteOn (1, k, (juce::uint8) 100), 0);
        for (int k : notes) midi.addEvent (juce::MidiMessage::noteOff (1, k), (int) (hold * sr));
        juce::AudioBuffer<float> out (2, (int) ((hold + tail) * sr));
        out.clear();
        render (e, out, midi);
        return out;
    }

    float loudness (const juce::AudioBuffer<float>& b, int len)
    {
        const int win = (int) (0.1 * sr);
        float best = 0.0f;
        for (int s = 0; s + win <= len; s += win / 2) best = std::max (best, stats (b, s, win).rms);
        return best;
    }

    // Output level: one key (a low one for basses) at velocity 100 must come out at a healthy
    // level when the VOLUME control is at its default, as on hardware played into a mixer, and
    // a full chord must still stay below full scale (the output stage limits gently).
    juce::AudioBuffer<float> playNotes (const brophet::Patch& p, std::vector<int> notes)
    {
        brophet::Engine e;
        e.prepare (sr);
        e.setPatch (p);
        juce::MidiBuffer midi;
        for (int k : notes) midi.addEvent (juce::MidiMessage::noteOn (1, k, (juce::uint8) 100), 0);
        for (int k : notes) midi.addEvent (juce::MidiMessage::noteOff (1, k), (int) (1.0 * sr));
        juce::AudioBuffer<float> out (2, (int) (1.2 * sr));
        out.clear();
        render (e, out, midi);
        return out;
    }

    void testLevels()
    {
        std::vector<float> onePeak, oneLoud;
        float chordPeak = 0.0f;
        std::vector<float> chordPeaks;
        for (const auto& p : brophet::factoryPrograms())
        {
            const bool low = isLow (p.name);
            const auto one = playNotes (p, { low ? 36 : 60 });
            onePeak.push_back (stats (one, 0, one.getNumSamples()).peak);
            oneLoud.push_back (loudness (one, (int) (1.0 * sr)));
            const auto chord = playNotes (p, low ? std::vector<int> { 36, 48 } : std::vector<int> { 48, 55, 60, 64, 67, 72 });
            chordPeaks.push_back (stats (chord, 0, chord.getNumSamples()).peak);
            chordPeak = std::max (chordPeak, chordPeaks.back());
        }
        auto median = [] (std::vector<float> v) { std::sort (v.begin(), v.end()); return v[v.size() / 2]; };
        const float mp = median (onePeak), ml = median (oneLoud);
        std::cout << "Levels: one key median peak " << juce::String (mp, 3) << " ("
                  << juce::String (juce::Decibels::gainToDecibels (mp), 1) << " dB), median loudness "
                  << juce::String (ml, 3) << " (" << juce::String (juce::Decibels::gainToDecibels (ml), 1)
                  << " dB); chord peak median " << juce::String (median (chordPeaks), 3)
                  << ", loudest " << juce::String (chordPeak, 3) << "\n";
        check (mp > 0.2f, "one key is loud enough (median peak " + juce::String (mp, 3) + ")");
        check (chordPeak < 1.0f, "a six-note chord stays below full scale (peak " + juce::String (chordPeak, 3) + ")");
    }

    void testPrograms()
    {
        const auto& bank = brophet::factoryPrograms();
        std::set<std::string> names;
        for (int i = 0; i < brophet::numPrograms; ++i)
        {
            const auto& p = bank[(size_t) i];
            const auto tag = juce::String (brophet::groupOf (i) + 1) + juce::String (brophet::bankOf (i) + 1)
                           + juce::String (brophet::numberOf (i) + 1) + " " + juce::String (p.name);
            check (! p.name.empty() && p.name.size() <= 16, tag + ": name of 1..16 letters");
            check (names.insert (p.name).second, tag + ": name used twice");

            const double hold = 1.5;
            const float releaseSec = std::max (brophet::detail::envTime (p.aR, 14.0f), brophet::detail::envTime (p.fR, 14.0f));
            const double tail = juce::jlimit (1.0, 25.0, releaseSec * 3.0 + 0.6);
            const auto out = play (p, hold, tail);
            const auto held = stats (out, 0, (int) (hold * sr));
            const auto end = stats (out, out.getNumSamples() - (int) (0.2 * sr), (int) (0.2 * sr));
            bool finite = true;
            for (int ch = 0; ch < 2; ++ch)
                for (int s = 0; s < out.getNumSamples(); ++s) finite &= std::isfinite (out.getSample (ch, s));
            check (finite, tag + ": NaN or infinity");
            check (held.rms > 0.01f, tag + ": too quiet (rms " + juce::String (held.rms, 4) + ")");
            check (held.peak < 0.99f, tag + ": clips (peak " + juce::String (held.peak, 3) + ")");
            check (end.peak < 0.01f, tag + ": still sounds after the release (" + juce::String (end.peak, 4) + ")");
            std::cout << tag.paddedRight (' ', 24) << " rms " << juce::String (held.rms, 3)
                      << "  loud " << juce::String (loudness (out, (int) (hold * sr)), 3)
                      << "  peak " << juce::String (held.peak, 3) << "\n";
        }
    }

    void testVoices()
    {
        auto p = brophet::initPatch();
        p.aR = 0.5f;
        {
            brophet::Engine e;
            e.prepare (sr);
            e.setPatch (p);
            juce::MidiBuffer midi;
            for (int k = 0; k < 12; ++k) midi.addEvent (juce::MidiMessage::noteOn (1, 48 + k, (juce::uint8) 100), k * 100);
            juce::AudioBuffer<float> out (2, (int) (0.5 * sr));
            out.clear();
            render (e, out, midi);
            check (e.activeVoices() == brophet::Engine::numVoices, "twelve keys use all ten voices, not more");
        }
        {
            // UNISON: one key plays on all ten voices.
            auto u = p; u.unison = true;
            brophet::Engine e;
            e.prepare (sr);
            e.setPatch (u);
            juce::MidiBuffer midi;
            midi.addEvent (juce::MidiMessage::noteOn (1, 60, (juce::uint8) 100), 0);
            juce::AudioBuffer<float> out (2, (int) (0.3 * sr));
            out.clear();
            render (e, out, midi);
            check (e.activeVoices() == brophet::Engine::numVoices, "UNISON uses all ten voices for one key");
            check (stats (out, 0, out.getNumSamples()).peak < 0.99f, "UNISON does not clip");
        }
        {
            // HOLD keeps notes after their keys are released, and lets go when switched off.
            auto q = p; q.aR = 0.05f; q.fR = 0.05f;
            brophet::Engine h;
            h.prepare (sr);
            h.setPatch (q);
            brophet::Controls c; c.hold = true;
            h.setControls (c);
            juce::MidiBuffer m2;
            m2.addEvent (juce::MidiMessage::noteOn (1, 60, (juce::uint8) 100), 0);
            m2.addEvent (juce::MidiMessage::noteOff (1, 60), 1000);
            juce::AudioBuffer<float> o2 (2, (int) sr);
            o2.clear();
            render (h, o2, m2);
            check (stats (o2, (int) (0.8 * sr), (int) (0.2 * sr)).rms > 0.01f, "HOLD keeps the note sounding");
            c.hold = false;
            h.setControls (c);
            o2.clear();
            render (h, o2, {});
            check (stats (o2, (int) (0.6 * sr), (int) (0.4 * sr)).peak < 0.001f, "the note stops when HOLD is switched off");
        }
        {
            // Hard sync with a sweeping OSC A stays clean (finite, not clipping).
            auto s = p; s.sync = true; s.oscBSaw = true; s.mixB = 0.0f; s.pmFreqA = true; s.pmFiltEnv = 0.8f; s.fD = 0.5f; s.fS = 0.0f;
            brophet::Engine e;
            e.prepare (sr);
            e.setPatch (s);
            juce::MidiBuffer midi;
            midi.addEvent (juce::MidiMessage::noteOn (1, 48, (juce::uint8) 100), 0);
            juce::AudioBuffer<float> out (2, (int) sr);
            out.clear();
            render (e, out, midi);
            const auto st = stats (out, 0, out.getNumSamples());
            check (std::isfinite (st.rms) && st.rms > 0.01f && st.peak < 0.99f, "SYNC sweep sounds cleanly");
        }
    }

    void testFile()
    {
        const auto& bank = brophet::factoryPrograms();
        const auto json = brophet::patchfile::toJson (bank);
        brophet::Bank back;
        juce::String error;
        check (brophet::patchfile::fromJson (json, back, error), "program file reads back: " + error);
        check (brophet::patchfile::toJson (back) == json, "program file round trip");
        check (! brophet::patchfile::fromJson ("{\"x\":1}", back, error), "a wrong file is refused");
    }

    void writeDemo (const juce::File& file)
    {
        const char* tour[] = { "Poly Brass", "Brophet Strings", "Sync Lead", "Brophet Bass", "Glass Pad", "Bell Tones",
                               "Unison Lead", "Poly Keys", "Sweep Pad", "Brass Stab", "Whistle Lead", "Laser Drops" };
        const auto& bank = brophet::factoryPrograms();
        juce::AudioBuffer<float> all (2, 0);
        for (const char* name : tour)
        {
            const auto* p = std::find_if (bank.begin(), bank.end(), [&] (const brophet::Patch& x) { return x.name == name; });
            if (p == bank.end()) { check (false, juce::String ("demo program missing: ") + name); continue; }
            // A little phrase: a chord, then (for solo sounds) a short line.
            brophet::Engine e;
            e.prepare (sr);
            e.setPatch (*p);
            juce::MidiBuffer midi;
            const bool low = isLow (p->name), solo = isSolo (*p);
            std::vector<std::pair<int, double>> notes;
            if (low) notes = { { 36, 0.0 }, { 36, 0.5 }, { 43, 1.0 }, { 46, 1.25 }, { 48, 1.5 } };
            else if (solo) notes = { { 64, 0.0 }, { 67, 0.6 }, { 69, 1.0 }, { 72, 1.4 } };
            const double len = 2.4;
            juce::AudioBuffer<float> out (2, (int) ((len + 1.2) * sr));
            out.clear();
            if (notes.empty())
            {
                for (int k : { 53, 57, 60, 64 }) midi.addEvent (juce::MidiMessage::noteOn (1, k, (juce::uint8) 100), 0);
                for (int k : { 53, 57, 60, 64 }) midi.addEvent (juce::MidiMessage::noteOff (1, k), (int) (len * sr));
            }
            else
                for (size_t i = 0; i < notes.size(); ++i)
                {
                    const double end = i + 1 < notes.size() ? notes[i + 1].second : len;
                    midi.addEvent (juce::MidiMessage::noteOn (1, notes[i].first, (juce::uint8) 100), (int) (notes[i].second * sr));
                    midi.addEvent (juce::MidiMessage::noteOff (1, notes[i].first), (int) (std::min (end, len) * sr) - 1);
                }
            render (e, out, midi);
            const int start = all.getNumSamples();
            all.setSize (2, start + out.getNumSamples(), true, true);
            for (int ch = 0; ch < 2; ++ch) all.copyFrom (ch, start, out, ch, 0, out.getNumSamples());
        }
        file.deleteFile();
        juce::WavAudioFormat wav;
        std::unique_ptr<juce::OutputStream> stream (file.createOutputStream().release());
        const auto options = juce::AudioFormatWriterOptions().withSampleRate (sr).withNumChannels (2).withBitsPerSample (24);
        if (auto writer = wav.createWriterFor (stream, options))
            writer->writeFromAudioSampleBuffer (all, 0, all.getNumSamples());
    }
}

int main (int argc, char** argv)
{
    testPrograms();
    testVoices();
    testLevels();
    testFile();
    if (argc > 1) writeDemo (juce::File::getCurrentWorkingDirectory().getChildFile (argv[1]));
    std::cout << (failures == 0 ? "All tests passed\n" : juce::String (failures) + " failures\n");
    return failures == 0 ? 0 : 1;
}

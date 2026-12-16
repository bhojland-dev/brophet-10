#pragma once
#include <array>
#include <string>

namespace brophet
{
    // One program, holding what the original's program memory holds: every knob (0..1, as the
    // knob's position) and every button of the panel's sound sections.
    struct Patch
    {
        std::string name;

        // Knobs.
        float pmFiltEnv = 0.0f, pmOscB = 0.0f;                    // POLY-MOD source amounts
        float lfoFreq = 0.5f, lfoAmount = 0.0f;                   // LFO frequency, initial amount
        float wmMix = 0.0f;                                       // WHEEL-MOD source mix: 0 = LFO, 1 = noise
        float oscAFreq = 0.5f, oscAPw = 0.5f;                     // OSC A: 0.5 = no transpose (4 octaves in semitones)
        float oscBFreq = 0.5f, oscBFine = 0.5f, oscBPw = 0.5f;    // OSC B
        float mixA = 0.8f, mixB = 0.0f, mixNoise = 0.0f;          // MIXER
        float glide = 0.0f, vintage = 0.0f;
        float cutoff = 1.0f, resonance = 0.0f, filtEnv = 0.0f;    // FILTER
        float fA = 0.0f, fD = 0.5f, fS = 1.0f, fR = 0.3f;         // filter envelope
        float aA = 0.0f, aD = 0.5f, aS = 1.0f, aR = 0.3f;         // amplifier envelope

        // Buttons.
        bool pmFreqA = false, pmPwA = false, pmFilter = false;
        bool lfoSaw = false, lfoTri = true, lfoSq = false;
        bool wmFreqA = false, wmFreqB = false, wmPwA = false, wmPwB = false, wmFilter = false;
        bool oscASaw = true, oscASq = false, sync = false;
        bool oscBSaw = false, oscBTri = false, oscBSq = false, oscBLo = false, oscBKbd = true;
        bool unison = false;
        int filterRev = 1;      // 0 = REV 1/2 filter, 1 = REV 3 filter
        int filterKbd = 2;      // keyboard tracking: 0 = off, 1 = half, 2 = full
        int velocity = 0;       // bit 0: to the filter envelope, bit 1: to the amplifier
        int aftertouch = 0;     // bit 0: to the filter, bit 1: to the LFO amount
    };

    // Field tables, shared by the parameters, the program files and the factory programs.
    struct FloatField { const char* id; const char* name; float Patch::*field; };
    struct BoolField { const char* id; const char* name; bool Patch::*field; };
    struct IntField { const char* id; const char* name; int Patch::*field; int maxValue; };

    inline const std::array<FloatField, 26>& floatFields()
    {
        static const std::array<FloatField, 26> f { {
            { "pmFiltEnv", "Poly-Mod Filt Env", &Patch::pmFiltEnv }, { "pmOscB", "Poly-Mod Osc B", &Patch::pmOscB },
            { "lfoFreq", "LFO Frequency", &Patch::lfoFreq }, { "lfoAmount", "LFO Initial Amount", &Patch::lfoAmount },
            { "wmMix", "Wheel-Mod Source Mix", &Patch::wmMix },
            { "oscAFreq", "Osc A Frequency", &Patch::oscAFreq }, { "oscAPw", "Osc A Pulse Width", &Patch::oscAPw },
            { "oscBFreq", "Osc B Frequency", &Patch::oscBFreq }, { "oscBFine", "Osc B Fine", &Patch::oscBFine },
            { "oscBPw", "Osc B Pulse Width", &Patch::oscBPw },
            { "mixA", "Mixer Osc A", &Patch::mixA }, { "mixB", "Mixer Osc B", &Patch::mixB }, { "mixNoise", "Mixer Noise", &Patch::mixNoise },
            { "glide", "Glide Rate", &Patch::glide }, { "vintage", "Vintage", &Patch::vintage },
            { "cutoff", "Filter Cutoff", &Patch::cutoff }, { "resonance", "Filter Resonance", &Patch::resonance },
            { "filtEnv", "Filter Envelope Amount", &Patch::filtEnv },
            { "fA", "Filter Attack", &Patch::fA }, { "fD", "Filter Decay", &Patch::fD }, { "fS", "Filter Sustain", &Patch::fS }, { "fR", "Filter Release", &Patch::fR },
            { "aA", "Amp Attack", &Patch::aA }, { "aD", "Amp Decay", &Patch::aD }, { "aS", "Amp Sustain", &Patch::aS }, { "aR", "Amp Release", &Patch::aR },
        } };
        return f;
    }

    inline const std::array<BoolField, 20>& boolFields()
    {
        static const std::array<BoolField, 20> f { {
            { "pmFreqA", "Poly-Mod Freq A", &Patch::pmFreqA }, { "pmPwA", "Poly-Mod PW A", &Patch::pmPwA }, { "pmFilter", "Poly-Mod Filter", &Patch::pmFilter },
            { "lfoSaw", "LFO Saw", &Patch::lfoSaw }, { "lfoTri", "LFO Triangle", &Patch::lfoTri }, { "lfoSq", "LFO Square", &Patch::lfoSq },
            { "wmFreqA", "Wheel-Mod Freq A", &Patch::wmFreqA }, { "wmFreqB", "Wheel-Mod Freq B", &Patch::wmFreqB },
            { "wmPwA", "Wheel-Mod PW A", &Patch::wmPwA }, { "wmPwB", "Wheel-Mod PW B", &Patch::wmPwB }, { "wmFilter", "Wheel-Mod Filter", &Patch::wmFilter },
            { "oscASaw", "Osc A Saw", &Patch::oscASaw }, { "oscASq", "Osc A Pulse", &Patch::oscASq }, { "sync", "Osc A Sync", &Patch::sync },
            { "oscBSaw", "Osc B Saw", &Patch::oscBSaw }, { "oscBTri", "Osc B Triangle", &Patch::oscBTri }, { "oscBSq", "Osc B Pulse", &Patch::oscBSq },
            { "oscBLo", "Osc B Lo Freq", &Patch::oscBLo }, { "oscBKbd", "Osc B Keyboard", &Patch::oscBKbd },
            { "unison", "Unison", &Patch::unison },
        } };
        return f;
    }

    inline const std::array<IntField, 4>& intFields()
    {
        static const std::array<IntField, 4> f { {
            { "filterRev", "Filter Rev", &Patch::filterRev, 1 },
            { "filterKbd", "Filter Keyboard", &Patch::filterKbd, 2 },
            { "velocity", "Velocity", &Patch::velocity, 3 },
            { "aftertouch", "Aftertouch", &Patch::aftertouch, 3 },
        } };
        return f;
    }

    // Program memory, as on the original: 5 groups x 5 banks x 8 programs = 200, shown as
    // group, bank, program (1..5, 1..5, 1..8) on the display.
    constexpr int numPrograms = 200;
    using Bank = std::array<Patch, numPrograms>;

    inline int programIndex (int group, int bank, int number) { return group * 40 + bank * 8 + number; }
    inline int groupOf (int index) { return index / 40; }
    inline int bankOf (int index) { return (index % 40) / 8; }
    inline int numberOf (int index) { return index % 8; }
}

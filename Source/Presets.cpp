// Made by tools/presets/make_presets.py. Do not edit by hand.
#include "Presets.h"
#include <sstream>
#include <vector>

// The 200 factory programs. They are Brophet-10's own, programmed by ear after the kind of
// sounds the original is known for; no data is taken from its factory programs.
namespace brophet
{
    Patch parsePatch (const char* name, const char* specText)
    {
        Patch p;
        p.name = name;
        std::istringstream in (specText);
        std::string item;
        while (in >> item)
        {
            const auto eq = item.find ('=');
            if (eq == std::string::npos) continue;
            const auto key = item.substr (0, eq);
            const float v = std::stof (item.substr (eq + 1));
            for (const auto& f : floatFields()) if (key == f.id) p.*(f.field) = v;
            for (const auto& f : boolFields()) if (key == f.id) p.*(f.field) = v > 0.5f;
            for (const auto& f : intFields()) if (key == f.id) p.*(f.field) = (int) v;
        }
        return p;
    }

    Patch initPatch() { return parsePatch ("Init", ""); }

    namespace
    {
        Patch P (const char* name, const char* s) { return parsePatch (name, s); }
    }

    const Bank& factoryPrograms()
    {
        static const Bank bank = []
        {
            const std::vector<Patch> list {
        P ("Poly Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.53 cutoff=0.42 resonance=0.08 filtEnv=0.45 fA=0.14 fD=0.42 fS=0.55 fR=0.32 aA=0.06 aD=0.5 aS=0.92 aR=0.3 vintage=0.3"),   // 111
        P ("Brass 78", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.53 cutoff=0.46 resonance=0.08 filtEnv=0.55 fA=0.2 fD=0.42 fS=0.55 fR=0.32 aA=0.06 aD=0.5 aS=0.92 aR=0.3 vintage=0.6"),   // 112
        P ("Soft Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.53 cutoff=0.36 resonance=0 filtEnv=0.35 fA=0.3 fD=0.42 fS=0.55 fR=0.32 aA=0.18 aD=0.5 aS=0.92 aR=0.3 vintage=0.3"),   // 113
        P ("Brass Stab", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.53 cutoff=0.42 resonance=0.08 filtEnv=0.45 fA=0.06 fD=0.3 fS=0.2 fR=0.32 aA=0.06 aD=0.36 aS=0.45 aR=0.2 vintage=0.3"),   // 114
        P ("Fanfare", "oscBSaw=1 mixA=0.75 mixB=0.5 oscBFine=0.5 cutoff=0.48 resonance=0.08 filtEnv=0.5 fA=0.14 fD=0.42 fS=0.55 fR=0.32 aA=0.06 aD=0.5 aS=0.92 aR=0.3 vintage=0.3 oscBFreq=0.75"),   // 115
        P ("Funk Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.53 cutoff=0.34 resonance=0.08 filtEnv=0.6 fA=0.03 fD=0.28 fS=0.35 fR=0.32 aA=0.06 aD=0.5 aS=0.92 aR=0.3 vintage=0.3"),   // 116
        P ("Brass Swell", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.53 cutoff=0.42 resonance=0.08 filtEnv=0.45 fA=0.5 fD=0.6 fS=0.7 fR=0.32 aA=0.45 aD=0.5 aS=0.92 aR=0.45 vintage=0.3"),   // 117
        P ("Pulse Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.53 cutoff=0.44 resonance=0.08 filtEnv=0.45 fA=0.14 fD=0.42 fS=0.55 fR=0.32 aA=0.06 aD=0.5 aS=0.92 aR=0.3 vintage=0.3 oscASaw=0 oscASq=1 oscAPw=0.3"),   // 118
        P ("Brophet Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.545 cutoff=0.56 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.36 aD=0.5 aS=1 aR=0.46 lfoFreq=0.45 lfoAmount=0 wmFreqA=1 wmFreqB=1 vintage=0.35"),   // 121
        P ("Slow Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.545 cutoff=0.5 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.5 aD=0.5 aS=1 aR=0.55 lfoFreq=0.45 lfoAmount=0 wmFreqA=1 wmFreqB=1 vintage=0.35"),   // 122
        P ("Glass Pad", "oscASaw=0 oscASq=1 oscAPw=0.32 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.5 cutoff=0.6 resonance=0.25 filtEnv=0.2 fA=0.55 fD=0.6 fS=0.6 fR=0.55 aA=0.5 aD=0.6 aS=1 aR=0.55 vintage=0.4 pmPwA=1 pmOscB=0.25 oscBFreq=0.75"),   // 123
        P ("Warm Pad", "oscASaw=0 oscASq=1 oscAPw=0.32 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.48 resonance=0.15 filtEnv=0.2 fA=0.55 fD=0.6 fS=0.6 fR=0.55 aA=0.5 aD=0.6 aS=1 aR=0.55 vintage=0.4"),   // 124
        P ("Choir Pad", "oscASaw=0 oscASq=1 oscAPw=0.32 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.47 resonance=0.45 filtEnv=0.08 fA=0.55 fD=0.6 fS=0.6 fR=0.55 aA=0.5 aD=0.6 aS=1 aR=0.55 vintage=0.4 lfoAmount=0.06 wmPwA=1"),   // 125
        P ("Sweep Pad", "oscASaw=0 oscASq=1 oscAPw=0.32 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.32 resonance=0.4 filtEnv=0.42 fA=0.65 fD=0.7 fS=0.15 fR=0.55 aA=0.5 aD=0.6 aS=1 aR=0.55 vintage=0.4"),   // 126
        P ("Dark Pad", "oscASaw=0 oscASq=1 oscAPw=0.32 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.36 resonance=0.05 filtEnv=0.1 fA=0.55 fD=0.6 fS=0.6 fR=0.55 aA=0.5 aD=0.6 aS=1 aR=0.55 vintage=0.4 oscBFreq=0.25"),   // 127
        P ("Shimmer", "oscASaw=0 oscASq=1 oscAPw=0.32 oscBSaw=0 mixA=0.75 mixB=0.8 oscBFine=0.5 cutoff=0.62 resonance=0.15 filtEnv=0.2 fA=0.55 fD=0.6 fS=0.6 fR=0.55 aA=0.5 aD=0.6 aS=1 aR=0.55 vintage=0.4 oscBTri=1 oscBFreq=0.75 lfoFreq=0.62 lfoAmount=0.12 wmPwA=1"),   // 128
        P ("Brophet Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.7 cutoff=0.3 resonance=0.18 filtEnv=0.45 fD=0.3 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2"),   // 131
        P ("Pluck Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.7 cutoff=0.3 resonance=0.18 filtEnv=0.5 fD=0.22 fS=0 fR=0.18 aD=0.35 aS=0.2 aR=0.12 filterKbd=1 vintage=0.2"),   // 132
        P ("Sync Bass", "oscBSq=0 oscBFreq=0.25 mixA=0.85 mixB=0 cutoff=0.36 resonance=0.18 filtEnv=0.45 fD=0.3 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 sync=1 oscAFreq=0.6 pmFreqA=1 pmFiltEnv=0.45 oscBSaw=1"),   // 133
        P ("Rubber Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.7 cutoff=0.26 resonance=0.55 filtEnv=0.4 fD=0.3 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2"),   // 134
        P ("Sub Bass", "oscBSq=0 oscBFreq=0.25 mixA=0.85 mixB=0.9 cutoff=0.28 resonance=0.05 filtEnv=0.25 fD=0.3 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscBTri=1"),   // 135
        P ("Unison Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.5 cutoff=0.32 resonance=0.18 filtEnv=0.45 fD=0.3 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 unison=1"),   // 136
        P ("Funk Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.7 cutoff=0.3 resonance=0.3 filtEnv=0.55 fD=0.25 fS=0.05 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscASaw=0 oscASq=1 oscAPw=0.35"),   // 137
        P ("Deep Saw Bass", "oscBSq=0 oscBFreq=0.25 mixA=0.85 mixB=0.7 cutoff=0.33 resonance=0.18 filtEnv=0.35 fD=0.3 fS=0.3 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscBSaw=1 oscBFine=0.52"),   // 138
        P ("Sync Lead", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.62 pmFreqA=1 pmFiltEnv=0.55 cutoff=0.6 resonance=0.1 filtEnv=0.25 fA=0.05 fD=0.5 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25"),   // 141
        P ("Unison Lead", "oscBSaw=1 mixA=0.85 mixB=0.6 oscBFine=0.52 cutoff=0.48 resonance=0.25 filtEnv=0.4 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 unison=1 glide=0.25"),   // 142
        P ("Glide Lead", "oscBSaw=0 mixA=0.85 mixB=0.6 oscBFine=0.52 cutoff=0.5 resonance=0.25 filtEnv=0.4 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.35 oscBSq=1 oscBFreq=0.25"),   // 143
        P ("Whistle Lead", "oscBSaw=1 mixA=0.4 mixB=0 oscBFine=0.52 cutoff=0.38 resonance=0.92 filtEnv=0.1 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 oscASaw=0 oscASq=1 oscAPw=0.5 lfoAmount=0.12"),   // 144
        P ("Square Lead", "oscBSaw=1 mixA=0.85 mixB=0 oscBFine=0.52 cutoff=0.6 resonance=0.25 filtEnv=0.4 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 oscASaw=0 oscASq=1 oscAPw=0.5"),   // 145
        P ("Wah Lead", "oscBSaw=1 mixA=0.85 mixB=0.6 oscBFine=0.52 cutoff=0.3 resonance=0.6 filtEnv=0.55 fA=0.05 fD=0.35 fS=0.1 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25"),   // 146
        P ("Solo Saw", "oscBSaw=1 mixA=0.85 mixB=0 oscBFine=0.52 cutoff=0.62 resonance=0.15 filtEnv=0.4 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25"),   // 147
        P ("Vibrato Lead", "oscBSaw=1 mixA=0.85 mixB=0.6 oscBFine=0.52 cutoff=0.5 resonance=0.25 filtEnv=0.4 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.58 wmFreqA=1 wmFreqB=1 vintage=0.25 lfoAmount=0.22"),   // 148
        P ("Poly Keys", "oscASaw=0 oscASq=1 oscAPw=0.4 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.4 cutoff=0.45 filtEnv=0.4 fD=0.4 fS=0 fR=0.35 aD=0.55 aS=0 aR=0.35 velocity=3 vintage=0.2"),   // 151
        P ("Clavi Pulse", "oscASaw=0 oscASq=1 oscAPw=0.15 oscBSaw=1 oscBFreq=0.5 mixA=0.8 mixB=0 cutoff=0.5 filtEnv=0.4 fD=0.25 fS=0 fR=0.35 aD=0.4 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.3"),   // 152
        P ("Bell Tones", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.45 oscAFreq=0.75 oscBFreq=0.71 cutoff=0.62 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.62 aS=0 aR=0.55 vintage=0.15"),   // 153
        P ("Metal Bells", "oscASaw=1 oscASq=0 oscBTri=0 mixA=0.7 mixB=0.3 pmFreqA=1 pmOscB=0.3 oscAFreq=0.83 oscBFreq=0.6 cutoff=0.62 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.62 aS=0 aR=0.55 vintage=0.15 sync=1 oscBSq=1"),   // 154
        P ("Harpsi", "oscASaw=1 oscASq=0 oscAPw=0.4 oscBSaw=0 oscBFreq=0.75 mixA=0.8 mixB=0.5 cutoff=0.62 filtEnv=0.3 fD=0.3 fS=0 fR=0.35 aD=0.48 aS=0 aR=0.35 velocity=3 vintage=0.2 oscBSq=1"),   // 155
        P ("Marimba Pop", "oscASaw=0 oscASq=0 oscAPw=0.4 oscBSaw=0 oscBFreq=0.5 mixA=0 mixB=0.9 cutoff=0.5 filtEnv=0.2 fD=0.18 fS=0 fR=0.35 aD=0.33 aS=0 aR=0.35 velocity=3 vintage=0.2 oscBTri=1"),   // 156
        P ("Space Wind", "mixA=0 mixNoise=1 cutoff=0.5 resonance=0.72 filtEnv=0 lfoFreq=0.25 lfoAmount=0.5 wmFilter=1 aA=0.5 aD=0.5 aS=1 aR=0.6 filterKbd=0 vintage=0.3"),   // 157
        P ("Laser Drops", "oscBSaw=1 mixA=1 mixB=0.5 pmFreqA=1 pmFiltEnv=0.75 oscAFreq=0.75 cutoff=0.55 resonance=0.35 filtEnv=0.3 fD=0.32 fS=0 aD=0.4 aS=0 aR=0.3 vintage=0.2"),   // 158
        P ("Bright Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.551 cutoff=0.434 resonance=0.08 filtEnv=0.437 fA=0.215 fD=0.362 fS=0.625 fR=0.32 aA=0.048 aD=0.5 aS=0.92 aR=0.3 vintage=0.492"),   // 211
        P ("Mellow Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.54 cutoff=0.37 resonance=0.08 filtEnv=0.605 fA=0.349 fD=0.313 fS=0.644 fR=0.32 aA=0.085 aD=0.5 aS=0.92 aR=0.3 vintage=0.329"),   // 212
        P ("Punch Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.558 cutoff=0.457 resonance=0.08 filtEnv=0.512 fA=0.073 fD=0.53 fS=0.693 fR=0.32 aA=0.013 aD=0.5 aS=0.92 aR=0.3 vintage=0.468 unison=1 oscASq=1 oscAPw=0.485"),   // 213
        P ("Wide Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.532 cutoff=0.381 resonance=0.08 filtEnv=0.417 fA=0.317 fD=0.394 fS=0.52 fR=0.32 aA=0.175 aD=0.5 aS=0.92 aR=0.3 vintage=0.139 oscASq=1 oscAPw=0.306"),   // 214
        P ("Velvet Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.537 cutoff=0.403 resonance=0.08 filtEnv=0.312 fA=0.189 fD=0.545 fS=0.563 fR=0.32 aA=0.045 aD=0.5 aS=0.92 aR=0.3 vintage=0.613"),   // 215
        P ("Bold Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.55 cutoff=0.44 resonance=0.08 filtEnv=0.336 fA=0.278 fD=0.329 fS=0.367 fR=0.32 aA=0.13 aD=0.5 aS=0.92 aR=0.3 vintage=0.669 oscASq=1 oscAPw=0.319"),   // 216
        P ("Stack Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.542 cutoff=0.443 resonance=0.08 filtEnv=0.357 fA=0.068 fD=0.437 fS=0.366 fR=0.32 aA=0.233 aD=0.5 aS=0.92 aR=0.3 vintage=0.593"),   // 217
        P ("Swell Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.514 cutoff=0.407 resonance=0.08 filtEnv=0.302 fA=0.258 fD=0.399 fS=0.428 fR=0.32 aA=0.175 aD=0.5 aS=0.92 aR=0.3 vintage=0.369"),   // 218
        P ("Hollow Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.54 cutoff=0.455 resonance=0.08 filtEnv=0.377 fA=0.198 fD=0.573 fS=0.508 fR=0.32 aA=0.147 aD=0.5 aS=0.92 aR=0.3 vintage=0.138"),   // 221
        P ("Thick Brass", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.532 cutoff=0.404 resonance=0.08 filtEnv=0.487 fA=0.202 fD=0.447 fS=0.366 fR=0.32 aA=0.125 aD=0.5 aS=0.92 aR=0.3 vintage=0.681 unison=1 oscASq=1 oscAPw=0.384"),   // 222
        P ("Bright Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.534 cutoff=0.33 resonance=0.08 filtEnv=0.33 fA=0.065 fD=0.436 fS=0.697 fR=0.32 aA=0.131 aD=0.5 aS=0.92 aR=0.3 vintage=0.375"),   // 223
        P ("Mellow Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.555 cutoff=0.465 resonance=0.08 filtEnv=0.587 fA=0.253 fD=0.427 fS=0.56 fR=0.32 aA=0.071 aD=0.5 aS=0.92 aR=0.3 vintage=0.192"),   // 224
        P ("Punch Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.558 cutoff=0.449 resonance=0.08 filtEnv=0.488 fA=0.295 fD=0.444 fS=0.623 fR=0.32 aA=0.258 aD=0.5 aS=0.92 aR=0.3 vintage=0.361"),   // 225
        P ("Wide Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.524 cutoff=0.329 resonance=0.08 filtEnv=0.592 fA=0.275 fD=0.589 fS=0.693 fR=0.32 aA=0.042 aD=0.5 aS=0.92 aR=0.3 vintage=0.502"),   // 226
        P ("Velvet Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.515 cutoff=0.358 resonance=0.08 filtEnv=0.412 fA=0.056 fD=0.358 fS=0.383 fR=0.32 aA=0.266 aD=0.5 aS=0.92 aR=0.3 vintage=0.7"),   // 227
        P ("Bold Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.523 cutoff=0.459 resonance=0.08 filtEnv=0.467 fA=0.166 fD=0.499 fS=0.522 fR=0.32 aA=0.188 aD=0.5 aS=0.92 aR=0.3 vintage=0.319 oscASq=1 oscAPw=0.402"),   // 228
        P ("Stack Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.514 cutoff=0.495 resonance=0.08 filtEnv=0.579 fA=0.239 fD=0.321 fS=0.469 fR=0.32 aA=0.076 aD=0.5 aS=0.92 aR=0.3 vintage=0.133"),   // 231
        P ("Swell Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.523 cutoff=0.446 resonance=0.08 filtEnv=0.39 fA=0.252 fD=0.452 fS=0.503 fR=0.32 aA=0.102 aD=0.5 aS=0.92 aR=0.3 vintage=0.365"),   // 232
        P ("Hollow Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.55 cutoff=0.409 resonance=0.08 filtEnv=0.453 fA=0.184 fD=0.507 fS=0.588 fR=0.32 aA=0.238 aD=0.5 aS=0.92 aR=0.3 vintage=0.343"),   // 233
        P ("Thick Horns", "oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.526 cutoff=0.464 resonance=0.08 filtEnv=0.321 fA=0.301 fD=0.551 fS=0.307 fR=0.32 aA=0.222 aD=0.5 aS=0.92 aR=0.3 vintage=0.293"),   // 234
        P ("Electric Keys", "oscASaw=0 oscASq=1 oscAPw=0.478 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.288 cutoff=0.421 filtEnv=0.292 fD=0.274 fS=0 fR=0.35 aD=0.578 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.261 pmPwA=1"),   // 235
        P ("Soft Keys", "oscASaw=0 oscASq=1 oscAPw=0.156 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.281 cutoff=0.506 filtEnv=0.36 fD=0.494 fS=0 fR=0.35 aD=0.594 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.297"),   // 236
        P ("Pulse Keys", "oscASaw=0 oscASq=1 oscAPw=0.167 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.477 cutoff=0.558 filtEnv=0.441 fD=0.489 fS=0 fR=0.35 aD=0.485 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.018"),   // 237
        P ("Funky Keys", "oscASaw=0 oscASq=1 oscAPw=0.362 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.546 cutoff=0.467 filtEnv=0.4 fD=0.293 fS=0 fR=0.35 aD=0.452 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.35"),   // 238
        P ("Glass Keys", "oscASaw=0 oscASq=1 oscAPw=0.272 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.258 cutoff=0.492 filtEnv=0.337 fD=0.349 fS=0 fR=0.35 aD=0.536 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.303"),   // 241
        P ("Wood Keys", "oscASaw=0 oscASq=1 oscAPw=0.438 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.337 cutoff=0.539 filtEnv=0.497 fD=0.294 fS=0 fR=0.35 aD=0.585 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.196 pmPwA=1"),   // 242
        P ("Ballad Keys", "oscASaw=0 oscASq=1 oscAPw=0.372 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.428 cutoff=0.475 filtEnv=0.288 fD=0.483 fS=0 fR=0.35 aD=0.457 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.341"),   // 243
        P ("Tine Keys", "oscASaw=0 oscASq=1 oscAPw=0.482 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.22 cutoff=0.463 filtEnv=0.262 fD=0.263 fS=0 fR=0.35 aD=0.482 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.062"),   // 244
        P ("Reed Keys", "oscASaw=0 oscASq=1 oscAPw=0.3 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.338 cutoff=0.421 filtEnv=0.487 fD=0.261 fS=0 fR=0.35 aD=0.54 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.068"),   // 245
        P ("Bright Keys", "oscASaw=0 oscASq=1 oscAPw=0.211 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.552 cutoff=0.546 filtEnv=0.367 fD=0.444 fS=0 fR=0.35 aD=0.596 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.203"),   // 246
        P ("Electric Piano", "oscASaw=0 oscASq=1 oscAPw=0.191 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.243 cutoff=0.576 filtEnv=0.348 fD=0.274 fS=0 fR=0.35 aD=0.612 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.253"),   // 247
        P ("Soft Piano", "oscASaw=0 oscASq=1 oscAPw=0.367 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.443 cutoff=0.523 filtEnv=0.473 fD=0.336 fS=0 fR=0.35 aD=0.601 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.186 pmPwA=1"),   // 248
        P ("Pulse Piano", "oscASaw=0 oscASq=1 oscAPw=0.316 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.431 cutoff=0.529 filtEnv=0.423 fD=0.274 fS=0 fR=0.35 aD=0.547 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.14"),   // 251
        P ("Funky Piano", "oscASaw=0 oscASq=1 oscAPw=0.176 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.524 cutoff=0.593 filtEnv=0.297 fD=0.466 fS=0 fR=0.35 aD=0.526 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.006"),   // 252
        P ("Glass Piano", "oscASaw=0 oscASq=1 oscAPw=0.495 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.268 cutoff=0.582 filtEnv=0.432 fD=0.34 fS=0 fR=0.35 aD=0.545 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.072"),   // 253
        P ("Wood Piano", "oscASaw=0 oscASq=1 oscAPw=0.297 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.42 cutoff=0.434 filtEnv=0.312 fD=0.404 fS=0 fR=0.35 aD=0.537 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.011 pmPwA=1"),   // 254
        P ("Ballad Piano", "oscASaw=0 oscASq=1 oscAPw=0.285 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.206 cutoff=0.392 filtEnv=0.443 fD=0.495 fS=0 fR=0.35 aD=0.445 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.152"),   // 255
        P ("Tine Piano", "oscASaw=0 oscASq=1 oscAPw=0.311 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.334 cutoff=0.578 filtEnv=0.388 fD=0.263 fS=0 fR=0.35 aD=0.495 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.012"),   // 256
        P ("Reed Piano", "oscASaw=0 oscASq=1 oscAPw=0.212 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.384 cutoff=0.536 filtEnv=0.341 fD=0.268 fS=0 fR=0.35 aD=0.473 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.054"),   // 257
        P ("Bright Piano", "oscASaw=0 oscASq=1 oscAPw=0.432 oscBSaw=1 oscBFreq=0.75 mixA=0.8 mixB=0.524 cutoff=0.411 filtEnv=0.276 fD=0.28 fS=0 fR=0.35 aD=0.561 aS=0 aR=0.35 velocity=3 vintage=0.2 resonance=0.202"),   // 258
        P ("Lush Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.545 cutoff=0.537 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.464 aD=0.5 aS=1 aR=0.507 lfoFreq=0.45 lfoAmount=0.049 wmFreqA=1 wmFreqB=1 vintage=0.523 wmPwA=1"),   // 311
        P ("Silk Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.551 cutoff=0.515 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.376 aD=0.5 aS=1 aR=0.552 lfoFreq=0.45 lfoAmount=0.03 wmFreqA=1 wmFreqB=1 vintage=0.535 oscASq=1 wmPwA=1 oscAPw=0.463"),   // 312
        P ("Cinema Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.549 cutoff=0.492 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.258 aD=0.5 aS=1 aR=0.502 lfoFreq=0.45 lfoAmount=0.036 wmFreqA=1 wmFreqB=1 vintage=0.65"),   // 313
        P ("Analog Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.55 cutoff=0.521 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.296 aD=0.5 aS=1 aR=0.478 lfoFreq=0.45 lfoAmount=0.031 wmFreqA=1 wmFreqB=1 vintage=0.435 wmPwA=1"),   // 314
        P ("Ensemble Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.55 cutoff=0.554 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.419 aD=0.5 aS=1 aR=0.571 lfoFreq=0.45 lfoAmount=0.045 wmFreqA=1 wmFreqB=1 vintage=0.275"),   // 315
        P ("Velvet Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.534 cutoff=0.629 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.387 aD=0.5 aS=1 aR=0.515 lfoFreq=0.45 lfoAmount=0.078 wmFreqA=1 wmFreqB=1 vintage=0.461"),   // 316
        P ("Tape Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.557 cutoff=0.602 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.466 aD=0.5 aS=1 aR=0.406 lfoFreq=0.45 lfoAmount=0.079 wmFreqA=1 wmFreqB=1 vintage=0.665"),   // 317
        P ("Warm Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.558 cutoff=0.61 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.467 aD=0.5 aS=1 aR=0.398 lfoFreq=0.45 lfoAmount=0.005 wmFreqA=1 wmFreqB=1 vintage=0.383"),   // 318
        P ("Distant Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.553 cutoff=0.595 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.37 aD=0.5 aS=1 aR=0.52 lfoFreq=0.45 lfoAmount=0.015 wmFreqA=1 wmFreqB=1 vintage=0.676 wmPwA=1"),   // 321
        P ("Rich Strings", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.556 cutoff=0.529 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.429 aD=0.5 aS=1 aR=0.517 lfoFreq=0.45 lfoAmount=0.065 wmFreqA=1 wmFreqB=1 vintage=0.393"),   // 322
        P ("Lush Section", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.552 cutoff=0.556 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.506 aD=0.5 aS=1 aR=0.498 lfoFreq=0.45 lfoAmount=0.01 wmFreqA=1 wmFreqB=1 vintage=0.528"),   // 323
        P ("Silk Section", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.53 cutoff=0.498 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.304 aD=0.5 aS=1 aR=0.414 lfoFreq=0.45 lfoAmount=0.031 wmFreqA=1 wmFreqB=1 vintage=0.304"),   // 324
        P ("Cinema Section", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.545 cutoff=0.488 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.357 aD=0.5 aS=1 aR=0.381 lfoFreq=0.45 lfoAmount=0.054 wmFreqA=1 wmFreqB=1 vintage=0.451"),   // 325
        P ("Analog Section", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.551 cutoff=0.469 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.388 aD=0.5 aS=1 aR=0.555 lfoFreq=0.45 lfoAmount=0.009 wmFreqA=1 wmFreqB=1 vintage=0.619 wmPwA=1"),   // 326
        P ("Ensemble Section", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.556 cutoff=0.543 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.272 aD=0.5 aS=1 aR=0.456 lfoFreq=0.45 lfoAmount=0.006 wmFreqA=1 wmFreqB=1 vintage=0.204"),   // 327
        P ("Velvet Section", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.557 cutoff=0.563 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.275 aD=0.5 aS=1 aR=0.569 lfoFreq=0.45 lfoAmount=0.06 wmFreqA=1 wmFreqB=1 vintage=0.625"),   // 328
        P ("Tape Section", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.56 cutoff=0.464 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.44 aD=0.5 aS=1 aR=0.522 lfoFreq=0.45 lfoAmount=0.056 wmFreqA=1 wmFreqB=1 vintage=0.349"),   // 331
        P ("Warm Section", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.545 cutoff=0.501 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.39 aD=0.5 aS=1 aR=0.44 lfoFreq=0.45 lfoAmount=0.06 wmFreqA=1 wmFreqB=1 vintage=0.654 wmPwA=1"),   // 332
        P ("Distant Section", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.549 cutoff=0.558 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.495 aD=0.5 aS=1 aR=0.441 lfoFreq=0.45 lfoAmount=0.019 wmFreqA=1 wmFreqB=1 vintage=0.387 oscASq=1 oscAPw=0.257"),   // 333
        P ("Rich Section", "oscBSaw=1 mixA=0.72 mixB=0.72 oscBFine=0.555 cutoff=0.562 filtEnv=0.12 fA=0.4 fD=0.5 fS=0.8 fR=0.5 aA=0.26 aD=0.5 aS=1 aR=0.413 lfoFreq=0.45 lfoAmount=0.079 wmFreqA=1 wmFreqB=1 vintage=0.354 wmPwA=1"),   // 334
        P ("Air Pad", "oscASaw=0 oscASq=1 oscAPw=0.286 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.452 resonance=0.021 filtEnv=0.148 fA=0.308 fD=0.6 fS=0.6 fR=0.55 aA=0.533 aD=0.6 aS=1 aR=0.55 vintage=0.411"),   // 335
        P ("Haze Pad", "oscASaw=0 oscASq=1 oscAPw=0.222 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.402 resonance=0.077 filtEnv=0.067 fA=0.594 fD=0.6 fS=0.6 fR=0.55 aA=0.529 aD=0.6 aS=1 aR=0.55 vintage=0.509"),   // 336
        P ("Dream Pad", "oscASaw=0 oscASq=1 oscAPw=0.329 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.524 resonance=0.175 filtEnv=0.271 fA=0.65 fD=0.6 fS=0.6 fR=0.55 aA=0.538 aD=0.6 aS=1 aR=0.55 vintage=0.377 pmPwA=1"),   // 337
        P ("Dusk Pad", "oscASaw=0 oscASq=1 oscAPw=0.324 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.513 resonance=0.18 filtEnv=0.341 fA=0.512 fD=0.6 fS=0.6 fR=0.55 aA=0.369 aD=0.6 aS=1 aR=0.55 vintage=0.53 oscBTri=1"),   // 338
        P ("Halo Pad", "oscASaw=0 oscASq=1 oscAPw=0.198 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.577 resonance=0.293 filtEnv=0.34 fA=0.319 fD=0.6 fS=0.6 fR=0.55 aA=0.548 aD=0.6 aS=1 aR=0.55 vintage=0.49"),   // 341
        P ("Cloud Pad", "oscASaw=0 oscASq=1 oscAPw=0.413 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.53 resonance=0.101 filtEnv=0.428 fA=0.682 fD=0.6 fS=0.6 fR=0.55 aA=0.483 aD=0.6 aS=1 aR=0.55 vintage=0.53"),   // 342
        P ("Ocean Pad", "oscASaw=0 oscASq=1 oscAPw=0.223 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.575 resonance=0.372 filtEnv=0.313 fA=0.747 fD=0.6 fS=0.6 fR=0.55 aA=0.538 aD=0.6 aS=1 aR=0.55 vintage=0.588 pmPwA=1"),   // 343
        P ("Glow Pad", "oscASaw=0 oscASq=1 oscAPw=0.219 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.509 resonance=0.095 filtEnv=0.219 fA=0.403 fD=0.6 fS=0.6 fR=0.55 aA=0.462 aD=0.6 aS=1 aR=0.55 vintage=0.622"),   // 344
        P ("Moon Pad", "oscASaw=0 oscASq=1 oscAPw=0.372 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.511 resonance=0.377 filtEnv=0.373 fA=0.661 fD=0.6 fS=0.6 fR=0.55 aA=0.527 aD=0.6 aS=1 aR=0.55 vintage=0.638"),   // 345
        P ("Ice Pad", "oscASaw=0 oscASq=1 oscAPw=0.425 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.385 resonance=0.36 filtEnv=0.305 fA=0.543 fD=0.6 fS=0.6 fR=0.55 aA=0.513 aD=0.6 aS=1 aR=0.55 vintage=0.674"),   // 346
        P ("Air Wash", "oscASaw=0 oscASq=1 oscAPw=0.428 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.549 resonance=0.164 filtEnv=0.394 fA=0.699 fD=0.6 fS=0.6 fR=0.55 aA=0.507 aD=0.6 aS=1 aR=0.55 vintage=0.305 oscBTri=1"),   // 347
        P ("Haze Wash", "oscASaw=0 oscASq=1 oscAPw=0.168 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.436 resonance=0.254 filtEnv=0.219 fA=0.533 fD=0.6 fS=0.6 fR=0.55 aA=0.375 aD=0.6 aS=1 aR=0.55 vintage=0.635 pmPwA=1"),   // 348
        P ("Dream Wash", "oscASaw=0 oscASq=1 oscAPw=0.417 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.508 resonance=0.378 filtEnv=0.264 fA=0.668 fD=0.6 fS=0.6 fR=0.55 aA=0.445 aD=0.6 aS=1 aR=0.55 vintage=0.583"),   // 351
        P ("Dusk Wash", "oscASaw=0 oscASq=1 oscAPw=0.271 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.508 resonance=0.462 filtEnv=0.352 fA=0.503 fD=0.6 fS=0.6 fR=0.55 aA=0.382 aD=0.6 aS=1 aR=0.55 vintage=0.568 pmPwA=1"),   // 352
        P ("Halo Wash", "oscASaw=0 oscASq=1 oscAPw=0.231 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.438 resonance=0.238 filtEnv=0.076 fA=0.335 fD=0.6 fS=0.6 fR=0.55 aA=0.525 aD=0.6 aS=1 aR=0.55 vintage=0.293 oscBTri=1"),   // 353
        P ("Cloud Wash", "oscASaw=0 oscASq=1 oscAPw=0.281 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.509 resonance=0.412 filtEnv=0.409 fA=0.597 fD=0.6 fS=0.6 fR=0.55 aA=0.364 aD=0.6 aS=1 aR=0.55 vintage=0.725"),   // 354
        P ("Ocean Wash", "oscASaw=0 oscASq=1 oscAPw=0.25 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.518 resonance=0.289 filtEnv=0.194 fA=0.566 fD=0.6 fS=0.6 fR=0.55 aA=0.475 aD=0.6 aS=1 aR=0.55 vintage=0.242 pmPwA=1"),   // 355
        P ("Glow Wash", "oscASaw=0 oscASq=1 oscAPw=0.263 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.41 resonance=0.174 filtEnv=0.442 fA=0.346 fD=0.6 fS=0.6 fR=0.55 aA=0.418 aD=0.6 aS=1 aR=0.55 vintage=0.478"),   // 356
        P ("Moon Wash", "oscASaw=0 oscASq=1 oscAPw=0.379 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.376 resonance=0.278 filtEnv=0.118 fA=0.302 fD=0.6 fS=0.6 fR=0.55 aA=0.555 aD=0.6 aS=1 aR=0.55 vintage=0.417 oscBTri=1"),   // 357
        P ("Ice Wash", "oscASaw=0 oscASq=1 oscAPw=0.201 oscBSaw=1 mixA=0.75 mixB=0.65 oscBFine=0.535 cutoff=0.556 resonance=0.341 filtEnv=0.318 fA=0.323 fD=0.6 fS=0.6 fR=0.55 aA=0.556 aD=0.6 aS=1 aR=0.55 vintage=0.521 oscBTri=1"),   // 358
        P ("Round Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.432 cutoff=0.273 resonance=0.506 filtEnv=0.528 fD=0.248 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.493"),   // 411
        P ("Snap Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.658 cutoff=0.336 resonance=0.407 filtEnv=0.374 fD=0.352 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.404 oscBTri=1"),   // 412
        P ("Fat Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.551 cutoff=0.31 resonance=0.362 filtEnv=0.402 fD=0.312 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.217"),   // 413
        P ("Punch Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.482 cutoff=0.387 resonance=0.205 filtEnv=0.568 fD=0.308 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.341"),   // 414
        P ("Low Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.596 cutoff=0.278 resonance=0.151 filtEnv=0.402 fD=0.2 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.456 unison=1 oscBTri=1"),   // 415
        P ("Tight Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.487 cutoff=0.378 resonance=0.002 filtEnv=0.466 fD=0.321 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.303"),   // 416
        P ("Dirty Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.75 cutoff=0.25 resonance=0.005 filtEnv=0.572 fD=0.221 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.216 sync=1"),   // 417
        P ("Thump Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.76 cutoff=0.312 resonance=0.508 filtEnv=0.477 fD=0.213 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.388"),   // 418
        P ("Boom Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.616 cutoff=0.229 resonance=0.525 filtEnv=0.343 fD=0.324 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.457"),   // 421
        P ("Growl Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.714 cutoff=0.374 resonance=0.009 filtEnv=0.559 fD=0.366 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.249"),   // 422
        P ("Round Synth Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.662 cutoff=0.348 resonance=0.209 filtEnv=0.402 fD=0.229 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.372 oscBTri=1"),   // 423
        P ("Snap Synth Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.729 cutoff=0.246 resonance=0.072 filtEnv=0.382 fD=0.343 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.347 oscBTri=1"),   // 424
        P ("Fat Synth Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.413 cutoff=0.258 resonance=0.339 filtEnv=0.472 fD=0.225 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.426 unison=1"),   // 425
        P ("Punch Synth Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.829 cutoff=0.385 resonance=0.211 filtEnv=0.544 fD=0.284 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.291"),   // 426
        P ("Low Synth Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.592 cutoff=0.379 resonance=0.262 filtEnv=0.314 fD=0.195 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.306 unison=1"),   // 427
        P ("Tight Synth Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.503 cutoff=0.391 resonance=0.358 filtEnv=0.54 fD=0.217 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.213 sync=1"),   // 428
        P ("Dirty Synth Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.632 cutoff=0.274 resonance=0.436 filtEnv=0.314 fD=0.367 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.3"),   // 431
        P ("Thump Synth Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.431 cutoff=0.266 resonance=0.213 filtEnv=0.467 fD=0.18 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.268"),   // 432
        P ("Boom Synth Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.545 cutoff=0.341 resonance=0.019 filtEnv=0.398 fD=0.374 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.34 unison=1 oscBTri=1"),   // 433
        P ("Growl Synth Bass", "oscBSq=1 oscBFreq=0.25 mixA=0.85 mixB=0.835 cutoff=0.285 resonance=0.174 filtEnv=0.491 fD=0.381 fS=0.12 fR=0.18 aD=0.45 aS=0.9 aR=0.14 filterKbd=1 vintage=0.2 oscAPw=0.422"),   // 434
        P ("Hero Lead", "oscBSaw=1 mixA=0.85 mixB=0.375 oscBFine=0.52 cutoff=0.413 resonance=0.366 filtEnv=0.507 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.009 lfoAmount=0.045"),   // 435
        P ("Silver Lead", "oscBSaw=1 mixA=0.85 mixB=0.643 oscBFine=0.52 cutoff=0.495 resonance=0.412 filtEnv=0.391 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.246 lfoAmount=0.078"),   // 436
        P ("Scream Lead", "oscBSaw=1 mixA=0.85 mixB=0.439 oscBFine=0.52 cutoff=0.566 resonance=0.212 filtEnv=0.536 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.106 lfoAmount=0.069"),   // 437
        P ("Soft Lead", "oscBSaw=1 mixA=0.85 mixB=0.21 oscBFine=0.52 cutoff=0.633 resonance=0.298 filtEnv=0.279 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.161 lfoAmount=0.135 sync=1"),   // 438
        P ("Flute Lead", "oscBSaw=1 mixA=0.85 mixB=0.254 oscBFine=0.52 cutoff=0.416 resonance=0.259 filtEnv=0.445 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.047 lfoAmount=0.193 unison=1 oscASq=1 oscAPw=0.461"),   // 441
        P ("Portamento Lead", "oscBSaw=1 mixA=0.85 mixB=0.047 oscBFine=0.52 cutoff=0.566 resonance=0.082 filtEnv=0.425 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.007 lfoAmount=0.047"),   // 442
        P ("Saw Lead", "oscBSaw=1 mixA=0.85 mixB=0.442 oscBFine=0.52 cutoff=0.649 resonance=0.348 filtEnv=0.497 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.059 lfoAmount=0.159 unison=1"),   // 443
        P ("Steel Lead", "oscBSaw=1 mixA=0.85 mixB=0.164 oscBFine=0.52 cutoff=0.494 resonance=0.196 filtEnv=0.226 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.181 lfoAmount=0.06 oscASq=1 oscAPw=0.331"),   // 444
        P ("Talk Lead", "oscBSaw=1 mixA=0.85 mixB=0.527 oscBFine=0.52 cutoff=0.473 resonance=0.288 filtEnv=0.352 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.13 lfoAmount=0.051"),   // 445
        P ("Pierce Lead", "oscBSaw=1 mixA=0.85 mixB=0.387 oscBFine=0.52 cutoff=0.603 resonance=0.207 filtEnv=0.504 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.171 lfoAmount=0.127"),   // 446
        P ("Hero Solo", "oscBSaw=1 mixA=0.85 mixB=0.508 oscBFine=0.52 cutoff=0.465 resonance=0.138 filtEnv=0.389 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.247 lfoAmount=0.029 unison=1 oscASq=1 oscAPw=0.265"),   // 447
        P ("Silver Solo", "oscBSaw=1 mixA=0.85 mixB=0.092 oscBFine=0.52 cutoff=0.505 resonance=0.411 filtEnv=0.446 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.23 lfoAmount=0.02"),   // 448
        P ("Scream Solo", "oscBSaw=1 mixA=0.85 mixB=0.426 oscBFine=0.52 cutoff=0.506 resonance=0.205 filtEnv=0.415 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.129 lfoAmount=0.004"),   // 451
        P ("Soft Solo", "oscBSaw=1 mixA=0.85 mixB=0.175 oscBFine=0.52 cutoff=0.418 resonance=0.387 filtEnv=0.529 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.082 lfoAmount=0.064"),   // 452
        P ("Flute Solo", "oscBSaw=1 mixA=0.85 mixB=0.297 oscBFine=0.52 cutoff=0.569 resonance=0.35 filtEnv=0.466 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.062 lfoAmount=0.05"),   // 453
        P ("Portamento Solo", "oscBSaw=1 mixA=0.85 mixB=0.016 oscBFine=0.52 cutoff=0.481 resonance=0.517 filtEnv=0.492 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.095 lfoAmount=0.079"),   // 454
        P ("Saw Solo", "oscBSaw=1 mixA=0.85 mixB=0.168 oscBFine=0.52 cutoff=0.626 resonance=0.297 filtEnv=0.285 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.143 lfoAmount=0.034 sync=1"),   // 455
        P ("Steel Solo", "oscBSaw=1 mixA=0.85 mixB=0.543 oscBFine=0.52 cutoff=0.584 resonance=0.475 filtEnv=0.388 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.183 lfoAmount=0.122"),   // 456
        P ("Talk Solo", "oscBSaw=1 mixA=0.85 mixB=0.453 oscBFine=0.52 cutoff=0.517 resonance=0.128 filtEnv=0.435 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.193 lfoAmount=0.154 oscASq=1 oscAPw=0.419"),   // 457
        P ("Pierce Solo", "oscBSaw=1 mixA=0.85 mixB=0.052 oscBFine=0.52 cutoff=0.434 resonance=0.18 filtEnv=0.362 fA=0.05 fD=0.45 fS=0.45 fR=0.3 aD=0.5 aS=1 aR=0.3 lfoFreq=0.6 wmFreqA=1 wmFreqB=1 vintage=0.25 glide=0.035 lfoAmount=0.199 sync=1"),   // 458
        P ("Glass Bells", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.418 oscAFreq=0.893 oscBFreq=0.688 cutoff=0.617 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.673 aS=0 aR=0.55 vintage=0.15"),   // 511
        P ("Temple Bells", "oscASaw=0 oscASq=1 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.287 oscAFreq=0.792 oscBFreq=0.622 cutoff=0.642 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.663 aS=0 aR=0.55 vintage=0.15"),   // 512
        P ("Chime Bells", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.346 oscAFreq=0.762 oscBFreq=0.638 cutoff=0.54 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.672 aS=0 aR=0.55 vintage=0.15"),   // 513
        P ("Toy Bells", "oscASaw=0 oscASq=1 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.441 oscAFreq=0.734 oscBFreq=0.66 cutoff=0.501 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.5 aS=0 aR=0.55 vintage=0.15"),   // 514
        P ("Steel Bells", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.463 oscAFreq=0.729 oscBFreq=0.682 cutoff=0.673 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.554 aS=0 aR=0.55 vintage=0.15"),   // 515
        P ("Crystal Bells", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.273 oscAFreq=0.655 oscBFreq=0.727 cutoff=0.509 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.666 aS=0 aR=0.55 vintage=0.15"),   // 516
        P ("Tube Bells", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.389 oscAFreq=0.812 oscBFreq=0.613 cutoff=0.658 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.631 aS=0 aR=0.55 vintage=0.15"),   // 517
        P ("Gong Bells", "oscASaw=0 oscASq=1 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.389 oscAFreq=0.871 oscBFreq=0.73 cutoff=0.545 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.553 aS=0 aR=0.55 vintage=0.15"),   // 518
        P ("Music Box Bells", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.545 oscAFreq=0.603 oscBFreq=0.635 cutoff=0.594 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.547 aS=0 aR=0.55 vintage=0.15"),   // 521
        P ("Clock Bells", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.553 oscAFreq=0.896 oscBFreq=0.786 cutoff=0.631 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.605 aS=0 aR=0.55 vintage=0.15"),   // 522
        P ("Glass Tones", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.491 oscAFreq=0.723 oscBFreq=0.621 cutoff=0.584 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.654 aS=0 aR=0.55 vintage=0.15"),   // 523
        P ("Temple Tones", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.52 oscAFreq=0.7 oscBFreq=0.745 cutoff=0.667 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.59 aS=0 aR=0.55 vintage=0.15"),   // 524
        P ("Chime Tones", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.267 oscAFreq=0.75 oscBFreq=0.687 cutoff=0.577 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.528 aS=0 aR=0.55 vintage=0.15 sync=1"),   // 525
        P ("Toy Tones", "oscASaw=0 oscASq=1 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.299 oscAFreq=0.68 oscBFreq=0.744 cutoff=0.672 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.677 aS=0 aR=0.55 vintage=0.15"),   // 526
        P ("Steel Tones", "oscASaw=0 oscASq=1 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.283 oscAFreq=0.701 oscBFreq=0.685 cutoff=0.685 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.538 aS=0 aR=0.55 vintage=0.15"),   // 527
        P ("Crystal Tones", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.413 oscAFreq=0.838 oscBFreq=0.665 cutoff=0.503 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.603 aS=0 aR=0.55 vintage=0.15"),   // 528
        P ("Tube Tones", "oscASaw=0 oscASq=1 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.341 oscAFreq=0.678 oscBFreq=0.687 cutoff=0.559 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.524 aS=0 aR=0.55 vintage=0.15"),   // 531
        P ("Gong Tones", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.45 oscAFreq=0.859 oscBFreq=0.764 cutoff=0.642 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.583 aS=0 aR=0.55 vintage=0.15"),   // 532
        P ("Music Box Tones", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.303 oscAFreq=0.841 oscBFreq=0.764 cutoff=0.622 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.548 aS=0 aR=0.55 vintage=0.15"),   // 533
        P ("Clock Tones", "oscASaw=0 oscASq=0 oscBTri=1 mixA=0 mixB=0.9 pmFreqA=1 pmOscB=0.296 oscAFreq=0.741 oscBFreq=0.639 cutoff=0.588 filtEnv=0.2 fD=0.5 fS=0 fR=0.5 aD=0.558 aS=0 aR=0.55 vintage=0.15 sync=1"),   // 534
        P ("Tear Sync", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.59 pmFreqA=1 pmFiltEnv=0.388 cutoff=0.597 resonance=0.198 filtEnv=0.25 fA=0.05 fD=0.557 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.146"),   // 535
        P ("Scream Sync", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.627 pmFreqA=1 pmFiltEnv=0.497 cutoff=0.639 resonance=0.194 filtEnv=0.25 fA=0.05 fD=0.371 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.059"),   // 536
        P ("Rip Sync", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.566 pmFreqA=1 pmFiltEnv=0.387 cutoff=0.565 resonance=0.122 filtEnv=0.25 fA=0.05 fD=0.46 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.129 oscBSq=1"),   // 537
        P ("Edge Sync", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.799 pmFreqA=1 pmFiltEnv=0.676 cutoff=0.652 resonance=0.236 filtEnv=0.25 fA=0.05 fD=0.595 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.113 unison=1 oscBSq=1"),   // 538
        P ("Spark Sync", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.673 pmFreqA=1 pmFiltEnv=0.689 cutoff=0.502 resonance=0.023 filtEnv=0.25 fA=0.05 fD=0.455 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.056"),   // 541
        P ("Laser Sync", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.724 pmFreqA=1 pmFiltEnv=0.524 cutoff=0.594 resonance=0.209 filtEnv=0.25 fA=0.05 fD=0.537 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.038"),   // 542
        P ("Chrome Sync", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.712 pmFreqA=1 pmFiltEnv=0.567 cutoff=0.533 resonance=0.026 filtEnv=0.25 fA=0.05 fD=0.369 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.008"),   // 543
        P ("Razor Sync", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.55 pmFreqA=1 pmFiltEnv=0.685 cutoff=0.51 resonance=0.171 filtEnv=0.25 fA=0.05 fD=0.453 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.055"),   // 544
        P ("Arc Sync", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.774 pmFreqA=1 pmFiltEnv=0.483 cutoff=0.64 resonance=0.16 filtEnv=0.25 fA=0.05 fD=0.539 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.063"),   // 545
        P ("Blade Sync", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.704 pmFreqA=1 pmFiltEnv=0.444 cutoff=0.583 resonance=0.166 filtEnv=0.25 fA=0.05 fD=0.42 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.028 unison=1 pmFilter=1"),   // 546
        P ("Tear Sweep", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.553 pmFreqA=1 pmFiltEnv=0.411 cutoff=0.643 resonance=0.288 filtEnv=0.25 fA=0.05 fD=0.582 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.08"),   // 547
        P ("Scream Sweep", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.736 pmFreqA=1 pmFiltEnv=0.683 cutoff=0.517 resonance=0.201 filtEnv=0.25 fA=0.05 fD=0.486 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.049 oscBSq=1"),   // 548
        P ("Rip Sweep", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.687 pmFreqA=1 pmFiltEnv=0.398 cutoff=0.636 resonance=0.143 filtEnv=0.25 fA=0.05 fD=0.587 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.181"),   // 551
        P ("Edge Sweep", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.791 pmFreqA=1 pmFiltEnv=0.698 cutoff=0.578 resonance=0.1 filtEnv=0.25 fA=0.05 fD=0.498 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.17"),   // 552
        P ("Spark Sweep", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.787 pmFreqA=1 pmFiltEnv=0.568 cutoff=0.512 resonance=0.259 filtEnv=0.25 fA=0.05 fD=0.385 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.186 unison=1 pmFilter=1"),   // 553
        P ("Laser Sweep", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.632 pmFreqA=1 pmFiltEnv=0.525 cutoff=0.66 resonance=0.114 filtEnv=0.25 fA=0.05 fD=0.463 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.104 unison=1 pmFilter=1"),   // 554
        P ("Chrome Sweep", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.589 pmFreqA=1 pmFiltEnv=0.373 cutoff=0.661 resonance=0.202 filtEnv=0.25 fA=0.05 fD=0.409 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.08"),   // 555
        P ("Razor Sweep", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.663 pmFreqA=1 pmFiltEnv=0.529 cutoff=0.638 resonance=0.117 filtEnv=0.25 fA=0.05 fD=0.579 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.009 unison=1"),   // 556
        P ("Arc Sweep", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.556 pmFreqA=1 pmFiltEnv=0.74 cutoff=0.599 resonance=0.006 filtEnv=0.25 fA=0.05 fD=0.396 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.077 unison=1 pmFilter=1"),   // 557
        P ("Blade Sweep", "sync=1 oscBSaw=1 mixA=0.85 mixB=0 oscAFreq=0.723 pmFreqA=1 pmFiltEnv=0.526 cutoff=0.667 resonance=0.195 filtEnv=0.25 fA=0.05 fD=0.471 fS=0.2 fR=0.35 aD=0.5 aS=0.9 aR=0.3 vintage=0.25 glide=0.198"),   // 558
            };
            Bank b;
            for (size_t i = 0; i < b.size() && i < list.size(); ++i) b[i] = list[i];
            return b;
        }();
        return bank;
    }
}

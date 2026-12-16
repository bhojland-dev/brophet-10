"""Writes Source/Presets.cpp: Brophet-10's 200 factory programs.

Group 1 (programs 111..158) holds 40 hand-made programs. Groups 2..5 are families made from
templates with seeded variations: 2 = brass and keys, 3 = strings and pads, 4 = basses and
leads, 5 = bells, sync, sweeps and effects. All are Brophet's own; nothing is copied from the
original's factory programs. Run: python3 tools/presets/make_presets.py
"""
import os, random

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))

# Defaults (Patch.h): A saw on, mixA .8, cutoff 1, kbd full, rev 3, tri LFO, B kbd on.
def P(name, **kw):
    return (name, kw)

def brass(**kw):
    d = dict(oscBSaw=1, mixA=.75, mixB=.65, oscBFine=.53, cutoff=.42, resonance=.08, filtEnv=.45,
             fA=.14, fD=.42, fS=.55, fR=.32, aA=.06, aD=.5, aS=.92, aR=.3, vintage=.3)
    d.update(kw); return d

def strings(**kw):
    d = dict(oscBSaw=1, mixA=.72, mixB=.72, oscBFine=.545, cutoff=.56, filtEnv=.12, fA=.4, fD=.5, fS=.8, fR=.5,
             aA=.36, aD=.5, aS=1, aR=.46, lfoFreq=.45, lfoAmount=0, wmFreqA=1, wmFreqB=1, vintage=.35)
    d.update(kw); return d

def pad(**kw):
    d = dict(oscASaw=0, oscASq=1, oscAPw=.32, oscBSaw=1, mixA=.75, mixB=.65, oscBFine=.535, cutoff=.48,
             resonance=.15, filtEnv=.2, fA=.55, fD=.6, fS=.6, fR=.55, aA=.5, aD=.6, aS=1, aR=.55, vintage=.4)
    d.update(kw); return d

def bass(**kw):
    d = dict(oscBSq=1, oscBFreq=.25, mixA=.85, mixB=.7, cutoff=.3, resonance=.18, filtEnv=.45, fD=.3, fS=.12,
             fR=.18, aD=.45, aS=.9, aR=.14, filterKbd=1, vintage=.2)
    d.update(kw); return d

def lead(**kw):
    d = dict(oscBSaw=1, mixA=.85, mixB=.6, oscBFine=.52, cutoff=.5, resonance=.25, filtEnv=.4, fA=.05, fD=.45,
             fS=.45, fR=.3, aD=.5, aS=1, aR=.3, lfoFreq=.6, wmFreqA=1, wmFreqB=1, vintage=.25)
    d.update(kw); return d

def keys(**kw):
    d = dict(oscASaw=0, oscASq=1, oscAPw=.4, oscBSaw=1, oscBFreq=.75, mixA=.8, mixB=.4, cutoff=.45, filtEnv=.4,
             fD=.4, fS=0, fR=.35, aD=.55, aS=0, aR=.35, velocity=3, vintage=.2)
    d.update(kw); return d

def bell(**kw):
    d = dict(oscASaw=0, oscASq=0, oscBTri=1, mixA=0, mixB=.9, pmFreqA=1, pmOscB=.45, oscAFreq=.75, oscBFreq=.71,
             cutoff=.62, filtEnv=.2, fD=.5, fS=0, fR=.5, aD=.62, aS=0, aR=.55, vintage=.15)
    d.update(kw); return d

def sync(**kw):
    d = dict(sync=1, oscBSaw=1, mixA=.85, mixB=0, oscAFreq=.62, pmFreqA=1, pmFiltEnv=.55, cutoff=.6,
             resonance=.1, filtEnv=.25, fA=.05, fD=.5, fS=.2, fR=.35, aD=.5, aS=.9, aR=.3, vintage=.25)
    d.update(kw); return d

GROUP1 = [
    # Bank 1: brass
    P("Poly Brass", **brass()),
    P("Brass 78", **brass(cutoff=.46, filtEnv=.55, fA=.2, vintage=.6)),
    P("Soft Horns", **brass(cutoff=.36, filtEnv=.35, fA=.3, aA=.18, resonance=0)),
    P("Brass Stab", **brass(fA=.06, fD=.3, fS=.2, aD=.36, aS=.45, aR=.2)),
    P("Fanfare", **brass(oscBFreq=.75, oscBFine=.5, mixB=.5, cutoff=.48, filtEnv=.5)),
    P("Funk Brass", **brass(fA=.03, fD=.28, fS=.35, filtEnv=.6, cutoff=.34)),
    P("Brass Swell", **brass(fA=.5, aA=.45, fD=.6, fS=.7, aR=.45)),
    P("Pulse Brass", **brass(oscASaw=0, oscASq=1, oscAPw=.3, cutoff=.44)),
    # Bank 2: strings and pads
    P("Brophet Strings", **strings()),
    P("Slow Strings", **strings(aA=.5, aR=.55, cutoff=.5)),
    P("Glass Pad", **pad(pmPwA=1, pmOscB=.25, oscBFreq=.75, oscBFine=.5, cutoff=.6, resonance=.25)),
    P("Warm Pad", **pad()),
    P("Choir Pad", **pad(resonance=.45, cutoff=.47, filtEnv=.08, lfoAmount=.06, wmPwA=1)),
    P("Sweep Pad", **pad(filtEnv=.42, fA=.65, fD=.7, fS=.15, cutoff=.32, resonance=.4)),
    P("Dark Pad", **pad(cutoff=.36, resonance=.05, filtEnv=.1, oscBFreq=.25)),
    P("Shimmer", **pad(oscBSaw=0, oscBTri=1, oscBFreq=.75, oscBFine=.5, mixB=.8, cutoff=.62, lfoFreq=.62, lfoAmount=.12, wmPwA=1)),
    # Bank 3: basses
    P("Brophet Bass", **bass()),
    P("Pluck Bass", **bass(fD=.22, fS=0, aD=.35, aS=.2, aR=.12, filtEnv=.5)),
    P("Sync Bass", **bass(sync=1, oscAFreq=.6, pmFreqA=1, pmFiltEnv=.45, oscBSq=0, oscBSaw=1, mixB=0, cutoff=.36)),
    P("Rubber Bass", **bass(resonance=.55, filtEnv=.4, fD=.3, cutoff=.26)),
    P("Sub Bass", **bass(oscBSq=0, oscBTri=1, mixB=.9, cutoff=.28, filtEnv=.25, resonance=.05)),
    P("Unison Bass", **bass(unison=1, cutoff=.32, mixB=.5)),
    P("Funk Bass", **bass(oscASaw=0, oscASq=1, oscAPw=.35, fD=.25, fS=.05, filtEnv=.55, resonance=.3)),
    P("Deep Saw Bass", **bass(oscBSq=0, oscBSaw=1, oscBFine=.52, cutoff=.33, filtEnv=.35, fS=.3)),
    # Bank 4: leads
    P("Sync Lead", **sync()),
    P("Unison Lead", **lead(unison=1, glide=.25, cutoff=.48)),
    P("Glide Lead", **lead(glide=.35, oscBSaw=0, oscBSq=1, oscBFreq=.25)),
    P("Whistle Lead", **lead(oscASaw=0, oscASq=1, oscAPw=.5, mixA=.4, mixB=0, cutoff=.38, resonance=.92, filtEnv=.1, lfoAmount=.12)),
    P("Square Lead", **lead(oscASaw=0, oscASq=1, oscAPw=.5, mixB=0, cutoff=.6)),
    P("Wah Lead", **lead(resonance=.6, filtEnv=.55, fD=.35, fS=.1, cutoff=.3)),
    P("Solo Saw", **lead(mixB=0, cutoff=.62, resonance=.15)),
    P("Vibrato Lead", **lead(lfoAmount=.22, lfoFreq=.58)),
    # Bank 5: keys, bells and effects
    P("Poly Keys", **keys()),
    P("Clavi Pulse", **keys(oscAPw=.15, cutoff=.5, resonance=.3, fD=.25, aD=.4, oscBFreq=.5, mixB=0)),
    P("Bell Tones", **bell()),
    P("Metal Bells", **bell(sync=1, oscBFreq=.6, oscAFreq=.83, pmOscB=.3, oscBTri=0, oscBSq=1, mixB=.3, mixA=.7, oscASaw=1)),
    P("Harpsi", **keys(oscASq=0, oscASaw=1, oscBSq=1, oscBSaw=0, cutoff=.62, filtEnv=.3, fD=.3, aD=.48, mixB=.5)),
    P("Marimba Pop", **keys(oscASq=0, mixA=0, oscBSaw=0, oscBTri=1, oscBFreq=.5, mixB=.9, fD=.18, aD=.33, cutoff=.5, filtEnv=.2)),
    P("Space Wind", mixA=0, mixNoise=1, cutoff=.5, resonance=.72, filtEnv=0, lfoFreq=.25, lfoAmount=.5, wmFilter=1,
      aA=.5, aD=.5, aS=1, aR=.6, filterKbd=0, vintage=.3),
    P("Laser Drops", oscBSaw=1, mixA=1, mixB=.5, pmFreqA=1, pmFiltEnv=.75, oscAFreq=.75, cutoff=.55, resonance=.35, filtEnv=.3,
      fD=.32, fS=0, aD=.4, aS=0, aR=.3, vintage=.2),
]

FAMILIES = {
    2: [("brass", brass, ["Bright", "Mellow", "Punch", "Wide", "Velvet", "Bold", "Stack", "Swell", "Hollow", "Thick"], ["Brass", "Horns"]),
        ("keys", keys, ["Electric", "Soft", "Pulse", "Funky", "Glass", "Wood", "Ballad", "Tine", "Reed", "Bright"], ["Keys", "Piano"])],
    3: [("strings", strings, ["Lush", "Silk", "Cinema", "Analog", "Ensemble", "Velvet", "Tape", "Warm", "Distant", "Rich"], ["Strings", "Section"]),
        ("pad", pad, ["Air", "Haze", "Dream", "Dusk", "Halo", "Cloud", "Ocean", "Glow", "Moon", "Ice"], ["Pad", "Wash"])],
    4: [("bass", bass, ["Round", "Snap", "Fat", "Punch", "Low", "Tight", "Dirty", "Thump", "Boom", "Growl"], ["Bass", "Synth Bass"]),
        ("lead", lead, ["Hero", "Silver", "Scream", "Soft", "Flute", "Portamento", "Saw", "Steel", "Talk", "Pierce"], ["Lead", "Solo"])],
    5: [("bell", bell, ["Glass", "Temple", "Chime", "Toy", "Steel", "Crystal", "Tube", "Gong", "Music Box", "Clock"], ["Bells", "Tones"]),
        ("sync", sync, ["Tear", "Scream", "Rip", "Edge", "Spark", "Laser", "Chrome", "Razor", "Arc", "Blade"], ["Sync", "Sweep"])],
}

# Ranges each family may wander in (key: (low, high)).
WANDER = {
    "brass": dict(cutoff=(.32, .52), filtEnv=(.3, .62), fA=(.03, .35), fD=(.3, .6), fS=(.3, .7), oscBFine=(.51, .56), vintage=(.1, .7), aA=(0, .3)),
    "keys": dict(cutoff=(.38, .6), filtEnv=(.25, .5), fD=(.25, .5), aD=(.42, .62), oscAPw=(.15, .5), mixB=(.2, .6), resonance=(0, .35)),
    "strings": dict(cutoff=(.46, .64), oscBFine=(.53, .56), aA=(.25, .55), aR=(.38, .58), lfoAmount=(0, .08), vintage=(.2, .7)),
    "pad": dict(cutoff=(.34, .58), resonance=(0, .5), filtEnv=(.05, .45), fA=(.3, .75), aA=(.35, .62), oscAPw=(.15, .45), vintage=(.2, .8)),
    "bass": dict(cutoff=(.22, .4), resonance=(0, .55), filtEnv=(.3, .6), fD=(.18, .4), oscAPw=(.2, .5), mixB=(.4, .85)),
    "lead": dict(cutoff=(.4, .65), resonance=(.05, .6), filtEnv=(.2, .55), glide=(0, .3), lfoAmount=(0, .2), mixB=(0, .7)),
    "bell": dict(pmOscB=(.25, .6), oscBFreq=(.6, .8), oscAFreq=(.6, .9), aD=(.5, .68), cutoff=(.5, .7)),
    "sync": dict(oscAFreq=(.55, .8), pmFiltEnv=(.35, .75), cutoff=(.5, .68), fD=(.35, .6), resonance=(0, .3), glide=(0, .2)),
}
TOGGLES = {
    "brass": ["unison:.1", "oscASq:.25"],
    "keys": ["oscBSaw:.5", "pmPwA:.2"],
    "strings": ["oscASq:.2", "wmPwA:.3"],
    "pad": ["pmPwA:.3", "oscBTri:.25"],
    "bass": ["unison:.25", "sync:.15", "oscBTri:.2"],
    "lead": ["unison:.3", "oscASq:.3", "sync:.15"],
    "bell": ["sync:.2", "oscASq:.3"],
    "sync": ["unison:.2", "oscBSq:.3", "pmFilter:.25"],
}


def make_group(g, rng, used):
    out = []
    for fam, base, adjs, nouns in FAMILIES[g]:
        for i in range(20):
            kw = {}
            for k, (lo, hi) in WANDER[fam].items():
                kw[k] = round(rng.uniform(lo, hi), 3)
            for t in TOGGLES[fam]:
                key, prob = t.split(":")
                if rng.random() < float(prob):
                    kw[key] = 1
            if kw.get("oscASq") and fam in ("brass", "strings", "lead"):
                kw["oscAPw"] = round(rng.uniform(.25, .5), 3)
            name = f"{adjs[i % 10]} {nouns[i // 10]}"
            if len(name) > 16:
                name = f"{adjs[i % 10]} {nouns[0]}"[:16]
            assert name not in used, name
            used.add(name)
            out.append(P(name, **base(**kw)))
    return out


def spec(kw):
    parts = []
    for k, v in kw.items():
        if isinstance(v, float):
            parts.append(f"{k}={v:g}")
        else:
            parts.append(f"{k}={v}")
    return " ".join(parts)


def main():
    rng = random.Random(10)
    used = {n for n, _ in GROUP1}
    assert len(GROUP1) == 40, len(GROUP1)
    progs = list(GROUP1)
    for g in (2, 3, 4, 5):
        progs += make_group(g, rng, used)
    assert len(progs) == 200
    lines = []
    for i, (name, kw) in enumerate(progs):
        label = f"{i // 40 + 1}{(i % 40) // 8 + 1}{i % 8 + 1}"
        lines.append(f'        P ("{name}", "{spec(kw)}"),   // {label}')
    cpp = f'''// Made by tools/presets/make_presets.py. Do not edit by hand.
#include "Presets.h"
#include <sstream>
#include <vector>

// The 200 factory programs. They are Brophet-10's own, programmed by ear after the kind of
// sounds the original is known for; no data is taken from its factory programs.
namespace brophet
{{
    Patch parsePatch (const char* name, const char* specText)
    {{
        Patch p;
        p.name = name;
        std::istringstream in (specText);
        std::string item;
        while (in >> item)
        {{
            const auto eq = item.find ('=');
            if (eq == std::string::npos) continue;
            const auto key = item.substr (0, eq);
            const float v = std::stof (item.substr (eq + 1));
            for (const auto& f : floatFields()) if (key == f.id) p.*(f.field) = v;
            for (const auto& f : boolFields()) if (key == f.id) p.*(f.field) = v > 0.5f;
            for (const auto& f : intFields()) if (key == f.id) p.*(f.field) = (int) v;
        }}
        return p;
    }}

    Patch initPatch() {{ return parsePatch ("Init", ""); }}

    namespace
    {{
        Patch P (const char* name, const char* s) {{ return parsePatch (name, s); }}
    }}

    const Bank& factoryPrograms()
    {{
        static const Bank bank = []
        {{
            const std::vector<Patch> list {{
{chr(10).join(lines)}
            }};
            Bank b;
            for (size_t i = 0; i < b.size() && i < list.size(); ++i) b[i] = list[i];
            return b;
        }}();
        return bank;
    }}
}}
'''
    open(os.path.join(ROOT, "Source", "Presets.cpp"), "w").write(cpp)
    # The program list for the READMEs.
    titles = {1: "Group 1: the classics", 2: "Group 2: brass and keys", 3: "Group 3: strings and pads",
              4: "Group 4: basses and leads", 5: "Group 5: bells, sync and sweeps"}
    md = []
    for g in range(5):
        md.append(f"**{titles[g + 1]}**\n")
        md.append("| Bank | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |")
        md.append("|---|---|---|---|---|---|---|---|---|")
        for b in range(5):
            names = [progs[g * 40 + b * 8 + n][0] for n in range(8)]
            md.append(f"| {b + 1} | " + " | ".join(names) + " |")
        md.append("")
    open(os.path.join(ROOT, "tools", "presets", "programs.md"), "w").write("\n".join(md))
    print("Wrote Source/Presets.cpp with", len(progs), "programs")


if __name__ == "__main__":
    main()

# Brophet-10

![Brophet-10](docs/brophet-10.jpg)

Brophet-10 is a ten-voice analog-style polysynth for the Mac (Audio Unit, VST3 and a standalone
app), modelled on the classic American five-voice programmable polysynth of 1978 in its modern
ten-voice form: oscillators A and B with sync, mixer with noise, a resonant 4-pole filter (REV 1/2
and REV 3 characters), two ADSRs, POLY-MOD, WHEEL-MOD, glide, unison, VINTAGE, 200 factory and
200 user programs, and a photo-style walnut panel seen from above. It is the sibling of
[Briiz](https://github.com/bhojland-dev/briiz-download), [Friiz7](https://github.com/bhojland-dev/friiz7-download)
and [Briino-106](https://github.com/bhojland-dev/briino-106-download).

**Download page:** https://github.com/bhojland-dev/brophet-10-download (its content lives in
[`download-page/`](download-page) here and is copied there by CI). How to play it is described there.

## Building

Mac only (CI: `.github/workflows/build.yml` builds a universal AU, VST3 and app, runs the sound
tests and auval, and makes `Brophet-10-Installer.pkg`). Pushing a new version number
(`project(Brophet10 VERSION x.y.z)` in `CMakeLists.txt`) with a `CHANGELOG.md` section to
`main` publishes it on the download page.

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

- `Source/ProphetEngine.h`: the sound engine. `Source/Patch.h`: what a program holds.
- `Source/Presets.cpp`: the 200 factory programs, made by `python3 tools/presets/make_presets.py`.
- `Tests/RenderTest.cpp`: plays every program and checks it; writes the demo.
- `tools/ui/`: draws the panel, its moving parts and `Source/PanelGeometry.h`
  (`python3 tools/ui/wood.py && python3 tools/ui/panel.py && node tools/ui/render-assets.js`).
  `tools/icon`: the app icon.

## The 200 factory programs

**Group 1: the classics**

| Bank | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| 1 | Poly Brass | Brass 78 | Soft Horns | Brass Stab | Fanfare | Funk Brass | Brass Swell | Pulse Brass |
| 2 | Brophet Strings | Slow Strings | Glass Pad | Warm Pad | Choir Pad | Sweep Pad | Dark Pad | Shimmer |
| 3 | Brophet Bass | Pluck Bass | Sync Bass | Rubber Bass | Sub Bass | Unison Bass | Funk Bass | Deep Saw Bass |
| 4 | Sync Lead | Unison Lead | Glide Lead | Whistle Lead | Square Lead | Wah Lead | Solo Saw | Vibrato Lead |
| 5 | Poly Keys | Clavi Pulse | Bell Tones | Metal Bells | Harpsi | Marimba Pop | Space Wind | Laser Drops |

**Group 2: brass and keys**

| Bank | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| 1 | Bright Brass | Mellow Brass | Punch Brass | Wide Brass | Velvet Brass | Bold Brass | Stack Brass | Swell Brass |
| 2 | Hollow Brass | Thick Brass | Bright Horns | Mellow Horns | Punch Horns | Wide Horns | Velvet Horns | Bold Horns |
| 3 | Stack Horns | Swell Horns | Hollow Horns | Thick Horns | Electric Keys | Soft Keys | Pulse Keys | Funky Keys |
| 4 | Glass Keys | Wood Keys | Ballad Keys | Tine Keys | Reed Keys | Bright Keys | Electric Piano | Soft Piano |
| 5 | Pulse Piano | Funky Piano | Glass Piano | Wood Piano | Ballad Piano | Tine Piano | Reed Piano | Bright Piano |

**Group 3: strings and pads**

| Bank | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| 1 | Lush Strings | Silk Strings | Cinema Strings | Analog Strings | Ensemble Strings | Velvet Strings | Tape Strings | Warm Strings |
| 2 | Distant Strings | Rich Strings | Lush Section | Silk Section | Cinema Section | Analog Section | Ensemble Section | Velvet Section |
| 3 | Tape Section | Warm Section | Distant Section | Rich Section | Air Pad | Haze Pad | Dream Pad | Dusk Pad |
| 4 | Halo Pad | Cloud Pad | Ocean Pad | Glow Pad | Moon Pad | Ice Pad | Air Wash | Haze Wash |
| 5 | Dream Wash | Dusk Wash | Halo Wash | Cloud Wash | Ocean Wash | Glow Wash | Moon Wash | Ice Wash |

**Group 4: basses and leads**

| Bank | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| 1 | Round Bass | Snap Bass | Fat Bass | Punch Bass | Low Bass | Tight Bass | Dirty Bass | Thump Bass |
| 2 | Boom Bass | Growl Bass | Round Synth Bass | Snap Synth Bass | Fat Synth Bass | Punch Synth Bass | Low Synth Bass | Tight Synth Bass |
| 3 | Dirty Synth Bass | Thump Synth Bass | Boom Synth Bass | Growl Synth Bass | Hero Lead | Silver Lead | Scream Lead | Soft Lead |
| 4 | Flute Lead | Portamento Lead | Saw Lead | Steel Lead | Talk Lead | Pierce Lead | Hero Solo | Silver Solo |
| 5 | Scream Solo | Soft Solo | Flute Solo | Portamento Solo | Saw Solo | Steel Solo | Talk Solo | Pierce Solo |

**Group 5: bells, sync and sweeps**

| Bank | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| 1 | Glass Bells | Temple Bells | Chime Bells | Toy Bells | Steel Bells | Crystal Bells | Tube Bells | Gong Bells |
| 2 | Music Box Bells | Clock Bells | Glass Tones | Temple Tones | Chime Tones | Toy Tones | Steel Tones | Crystal Tones |
| 3 | Tube Tones | Gong Tones | Music Box Tones | Clock Tones | Tear Sync | Scream Sync | Rip Sync | Edge Sync |
| 4 | Spark Sync | Laser Sync | Chrome Sync | Razor Sync | Arc Sync | Blade Sync | Tear Sweep | Scream Sweep |
| 5 | Rip Sweep | Edge Sweep | Spark Sweep | Laser Sweep | Chrome Sweep | Razor Sweep | Arc Sweep | Blade Sweep |

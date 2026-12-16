<p align="center"><img src="docs/icon.png" width="120" alt="Brophet-10"></p>

<h1 align="center">Brophet-10</h1>

<p align="center">A ten-voice analog-style polysynth in walnut, for Mac, as AU, VST3 and a standalone app.</p>

<p align="center"><a href="https://github.com/bhojland-dev/brophet-10-download/releases/latest/download/Brophet-10-Installer.pkg"><b>⬇&nbsp;&nbsp;Download Brophet-10 for Mac</b></a></p>

<p align="center"><img src="docs/brophet-10.jpg" alt="Brophet-10"></p>

<p align="center">🔊&nbsp;&nbsp;<a href="https://github.com/bhojland-dev/brophet-10-download/releases/latest/download/Brophet-10-Demo.m4a"><b>Hear Brophet-10</b></a>: a short tour of its programs.</p>

Runs on macOS 11 or later, on both Apple Silicon and Intel Macs.
[What's new and earlier versions](https://github.com/bhojland-dev/brophet-10-download/releases).

Brophet-10 is modelled on the classic American five-voice programmable polysynth of 1978, in its
modern ten-voice form with one keyboard: two oscillators per voice (A with saw and pulse, B with
saw, triangle and pulse, hard sync and a low-frequency mode), noise, a resonant 24 dB low-pass
filter with two characters (REV 1/2 and REV 3), two ADSR envelopes, POLY-MOD for its famous sync
sweeps and FM bells, WHEEL-MOD, glide, unison, VINTAGE for the drift of the old voices, and 200
programs. It has a photo-style panel seen from above and nothing the original doesn't have.
Brophet-10 is the sibling of [Briiz](https://github.com/bhojland-dev/briiz-download),
[Friiz7](https://github.com/bhojland-dev/friiz7-download) and
[Briino-106](https://github.com/bhojland-dev/briino-106-download).

## How to install

1. Click **Download Brophet-10 for Mac** above and double-click the downloaded **Brophet-10-Installer.pkg**.
2. The first time, macOS says it cannot verify that the file is free of malware, because Brophet-10
   is not signed by Apple. Click **Done** (not "Move to Bin"), and then:
   - Open **System Settings → Privacy & Security**
   - Scroll down to the message about "Brophet-10-Installer.pkg" and click **Open Anyway**
   - Enter your password
3. Follow the installer: **Continue → Install**. Under *Customize* you can leave out the AU, the VST3 or the app.
4. Restart your music app and find **Brophet-10** among your instruments.

| Part | For | Location |
|---|---|---|
| Audio Unit | GarageBand, Logic Pro, MainStage | `/Library/Audio/Plug-Ins/Components/Brophet-10.component` |
| VST3 | Ableton Live, Bitwig, Cubase, Reaper and others | `/Library/Audio/Plug-Ins/VST3/Brophet-10.vst3` |
| App | Play without a music app | `/Applications/Brophet-10.app` |

**Updating?** Install the new version the same way. Quit your music app completely first (**⌘Q**) and open it again afterwards, so it loads the new version.

**Logic Pro doesn't find it?** Open *Logic Pro → Settings → Plug-in Manager* and click *Reset & Rescan Selection*.

**Uninstall:** delete the three files above.

## How to play it

- **Choose a program:** press a **PROGRAM SELECT** button (1–8). To change group or bank, press
  **GROUP SELECT** or **BANK SELECT** (its light blinks) and then a button 1–5. The display shows
  group, bank and program, and the program's name shows above it for a moment. Your music app can
  also choose programs (it lists all 200 factory programs and the 200 user programs).
- **FACTORY** (light on) plays the 200 factory programs; light off plays your 200 user programs,
  which start as a copy of the factory ones.
- **Shape the sound:** every knob and button works. Drag a knob up or down (hold **Shift** for fine
  steps) or use the mouse wheel over it. Your music app can record and automate them.
- **RECORD** and then a **PROGRAM SELECT** button stores the panel's sound as that user program
  (in the group and bank shown). **PRESET** off plays the panel as it is, without a program.
- **POLY-MOD:** the filter envelope and oscillator B bend oscillator A's pitch, its pulse width or
  the filter. With **SYNC** on this gives the classic sync sweep; with B at audio rate it gives
  metallic FM tones and bells.
- **WHEEL-MOD:** the LFO and/or noise (SOURCE MIX), by the LFO's INITIAL AMOUNT plus the mod wheel,
  to the oscillators' pitch, their pulse widths or the filter.
- **FILTER REV** switches between the softer REV 1/2 filter and the brighter REV 3 filter.
  **KEYBOARD** sets the filter's key tracking (off, half, full).
- **VELOCITY** and **AFTERTOUCH** (for a MIDI keyboard) can each go to the filter and/or the
  amplifier / LFO amount. **UNISON** stacks all ten voices on one note; **GLIDE RATE** slides
  between notes. **VINTAGE** (from 4 to 1) adds the small differences and drift of the old voices.
- **RELEASE/HOLD** holds the notes you play (a sustain pedal works too). **A440** plays a tuning
  tone. **GLOBALS** sets the pitch wheel's range (2, 5 or 12 semitones).
- Play the keys with the mouse (nearer the front is louder) or a MIDI keyboard. Drag the **PITCH**
  wheel (it springs back) and the **MOD** wheel. Brophet-10 plays ten notes at a time.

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
Your user programs and the panel as you left it are saved with your music project.

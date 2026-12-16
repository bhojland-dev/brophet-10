"""Brophet-10 panel, seen from above. Coordinates are panel units (2000 x 875).

Writes into tools/ui/build-ui/:
  design.html   the whole panel as it looks with a patch set (for pictures)
  static.html   the background for the plugin: knob tops, lit LEDs, display segments and the
                wheels are left out (the plugin draws them)
  knobTop.html, knobShine.html, wheel.html   sprites
  geometry.json where every control is (read by render-assets.js)
Run: python3 tools/ui/wood.py && python3 tools/ui/panel.py && node tools/ui/render-assets.js
"""
import base64, json, math, os

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "build-ui")
os.makedirs(OUT, exist_ok=True)

W, H = 2000, 875
WHITE = "#ecebe6"
LBL = "#e9e8e3"

DEFS = '''<defs>
<linearGradient id="woodShade" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#000" stop-opacity="0.28"/><stop offset="0.12" stop-color="#000" stop-opacity="0"/><stop offset="0.85" stop-color="#fff" stop-opacity="0.04"/><stop offset="1" stop-color="#000" stop-opacity="0.25"/></linearGradient>
<linearGradient id="sideShade" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#000" stop-opacity="0.35"/><stop offset="0.5" stop-color="#fff" stop-opacity="0.05"/><stop offset="1" stop-color="#000" stop-opacity="0.35"/></linearGradient>
<linearGradient id="panelG" x1="0" y1="0" x2="0.25" y2="1"><stop offset="0" stop-color="#27272a"/><stop offset="1" stop-color="#1b1b1d"/></linearGradient>
<filter id="noise"><feTurbulence type="fractalNoise" baseFrequency="1.1" numOctaves="2" seed="3"/><feColorMatrix values="0 0 0 0 0.5  0 0 0 0 0.5  0 0 0 0 0.5  0 0 0 0.06 0"/><feComposite in2="SourceGraphic" operator="in"/></filter>
<radialGradient id="knobTop" cx="0.5" cy="0.5" r="0.6"><stop offset="0" stop-color="#2c2c2f"/><stop offset="0.7" stop-color="#18181a"/><stop offset="1" stop-color="#070708"/></radialGradient>
<radialGradient id="knobShine" cx="0.4" cy="0.3" r="0.6"><stop offset="0" stop-color="#fff" stop-opacity="0.16"/><stop offset="0.6" stop-color="#fff" stop-opacity="0.03"/><stop offset="1" stop-color="#fff" stop-opacity="0"/></radialGradient>
<radialGradient id="knobSkirt" cx="0.5" cy="0.4" r="0.6"><stop offset="0.7" stop-color="#202022"/><stop offset="1" stop-color="#050505"/></radialGradient>
<radialGradient id="silverTop" cx="0.4" cy="0.32" r="0.75"><stop offset="0" stop-color="#ffffff"/><stop offset="0.45" stop-color="#d8d9dc"/><stop offset="0.8" stop-color="#a3a5aa"/><stop offset="1" stop-color="#6e7075"/></radialGradient>
<linearGradient id="btnBlack" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#3a3a3d"/><stop offset="0.15" stop-color="#1c1c1e"/><stop offset="0.9" stop-color="#0d0d0e"/><stop offset="1" stop-color="#000"/></linearGradient>
<linearGradient id="btnGrey" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#e4e4e2"/><stop offset="0.2" stop-color="#bdbdbb"/><stop offset="0.9" stop-color="#9a9a98"/><stop offset="1" stop-color="#6c6c6a"/></linearGradient>
<linearGradient id="btnRed" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ff5b4a"/><stop offset="0.2" stop-color="#e2281c"/><stop offset="0.9" stop-color="#b81409"/><stop offset="1" stop-color="#7c0a04"/></linearGradient>
<radialGradient id="ledR"><stop offset="0" stop-color="#fff0e8"/><stop offset="0.35" stop-color="#ff2a1a"/><stop offset="1" stop-color="#8a0a04"/></radialGradient>
<radialGradient id="ledY"><stop offset="0" stop-color="#fffbe0"/><stop offset="0.4" stop-color="#ffc21a"/><stop offset="1" stop-color="#8a5a04"/></radialGradient>
<radialGradient id="glowR"><stop offset="0" stop-color="#ff2a10" stop-opacity="0.55"/><stop offset="1" stop-color="#ff2a10" stop-opacity="0"/></radialGradient>
<radialGradient id="glowY"><stop offset="0" stop-color="#ffb010" stop-opacity="0.5"/><stop offset="1" stop-color="#ffb010" stop-opacity="0"/></radialGradient>
<filter id="sh" x="-40%" y="-40%" width="180%" height="190%"><feDropShadow dx="0" dy="2.2" stdDeviation="1.8" flood-color="#000" flood-opacity="0.8"/></filter>
<filter id="shS" x="-30%" y="-30%" width="160%" height="170%"><feDropShadow dx="0" dy="1.2" stdDeviation="0.9" flood-color="#000" flood-opacity="0.7"/></filter>
<filter id="segGlow" x="-50%" y="-50%" width="200%" height="200%"><feGaussianBlur stdDeviation="1.6" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter>
<linearGradient id="whiteKey" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#d4d3ce"/><stop offset="0.05" stop-color="#f6f5f1"/><stop offset="0.94" stop-color="#fdfdfb"/><stop offset="0.975" stop-color="#e2e1dc"/><stop offset="1" stop-color="#b9b8b2"/></linearGradient>
<linearGradient id="blackKey" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#0c0c0c"/><stop offset="0.78" stop-color="#262628"/><stop offset="0.86" stop-color="#505053"/><stop offset="1" stop-color="#121213"/></linearGradient>
<linearGradient id="blackKeySide" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#000" stop-opacity="0.9"/><stop offset="0.16" stop-color="#000" stop-opacity="0"/><stop offset="0.84" stop-color="#000" stop-opacity="0"/><stop offset="1" stop-color="#000" stop-opacity="0.9"/></linearGradient>
<linearGradient id="lipShadow" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#000" stop-opacity="0.6"/><stop offset="1" stop-color="#000" stop-opacity="0"/></linearGradient>
<linearGradient id="wheelG" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#050505"/><stop offset="0.5" stop-color="#2e2e30"/><stop offset="1" stop-color="#050505"/></linearGradient>
<linearGradient id="wheelV" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#000" stop-opacity="0.75"/><stop offset="0.3" stop-color="#000" stop-opacity="0"/><stop offset="0.7" stop-color="#000" stop-opacity="0"/><stop offset="1" stop-color="#000" stop-opacity="0.75"/></linearGradient>
<linearGradient id="plateG" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#fbfbfa"/><stop offset="0.45" stop-color="#e9e9e6"/><stop offset="0.55" stop-color="#dcdcd8"/><stop offset="1" stop-color="#f2f2ef"/></linearGradient>
<linearGradient id="logoG" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#b9bcc0"/><stop offset="0.4" stop-color="#7d8187"/><stop offset="0.52" stop-color="#5d6167"/><stop offset="0.75" stop-color="#9ea2a7"/><stop offset="1" stop-color="#c8cbcf"/></linearGradient>
</defs>'''

# Default settings drawn in the design picture: (id -> value) for knobs, set of lit LEDs.
DESIGN_KNOBS = {
    "pmFiltEnv": 0.42, "pmOscB": 0.30, "lfoAmount": 0.0, "lfoFreq": 0.55, "wmMix": 0.22,
    "oscAFreq": 0.5, "oscAPw": 0.5, "oscBFreq": 0.5, "oscBFine": 0.5, "oscBPw": 0.5,
    "mixA": 0.62, "mixB": 0.55, "mixNoise": 0.0, "vintage": 0.25,
    "cutoff": 0.62, "resonance": 0.28, "filtEnv": 0.42, "fA": 0.0, "fD": 0.45, "fS": 0.35, "fR": 0.4,
    "aA": 0.0, "aD": 0.5, "aS": 0.8, "aR": 0.38, "glide": 0.05, "masterTune": 0.5, "volume": 0.72,
}
DESIGN_LEDS = {"lfoTri", "wmFreqA", "wmPwB", "oscASaw", "oscBSaw", "oscBSq", "oscBKbd", "filterRev.0",
               "filterKbd.1", "preset", "factory", "prog3"}


def ff(name, path):
    return f"@font-face{{font-family:{name};src:url(data:font/ttf;base64,{base64.b64encode(open(path,'rb').read()).decode()})}}"


FONTS = "<style>" + ff("BSC", os.path.join(HERE, "BarlowSemiCondensed-Bold.ttf")) + \
        ff("Logo", os.path.join(HERE, "EagleLake-Regular.ttf")) + "body{margin:0;background:transparent}</style>"


class Panel:
    def __init__(self, mode):
        self.mode = mode          # "design" or "static"
        self.o = []
        self.g = {"size": [W, H], "knobs": {}, "buttons": {}, "leds": {}, "lowestNote": 36}

    def a(self, s):
        self.o.append(s)

    def text(self, x, y, s, size=7.6, fill=LBL, anchor="middle", ls=0.35, font="BSC", weight=700):
        self.a(f'<text x="{x:.1f}" y="{y:.1f}" font-family="{font}" font-size="{size}" fill="{fill}" text-anchor="{anchor}" '
               f'letter-spacing="{ls}" font-weight="{weight}">{s}</text>')

    def box(self, x0, y0, x1, y1, title=None):
        self.a(f'<rect x="{x0}" y="{y0}" width="{x1-x0}" height="{y1-y0}" rx="7" fill="none" stroke="{WHITE}" stroke-width="1.5"/>')
        if title:
            tw = len(title) * 6.2 + 12
            cx = (x0 + x1) / 2
            self.a(f'<rect x="{cx-tw/2}" y="{y0-5}" width="{tw}" height="10" fill="#222224"/>')
            self.text(cx, y0 + 3.2, title, size=8.6, ls=0.6)

    def knob(self, kid, cx, cy, label=None, label2=None, r=13.5, silver=False, nums=None, lab_dy=-3):
        val = DESIGN_KNOBS.get(kid, 0.5)
        self.g["knobs"][kid] = [cx, cy, r, 1 if silver else 0]
        nums = nums or [str(i) for i in range(11)]
        n = len(nums)
        for i, s in enumerate(nums):
            ang = math.radians(-150 + 300 * i / (n - 1))
            rx, ry = cx + math.sin(ang) * (r + 12.5), cy - math.cos(ang) * (r + 12.5)
            if s:
                self.text(rx, ry + 2.4, s, size=6.4, weight=600, ls=0)
            dx, dy = cx + math.sin(ang) * (r + 5.5), cy - math.cos(ang) * (r + 5.5)
            self.a(f'<circle cx="{dx:.1f}" cy="{dy:.1f}" r="0.9" fill="{LBL}"/>')
        if silver:
            self.a(f'<g filter="url(#sh)"><circle cx="{cx}" cy="{cy}" r="{r+1}" fill="#0a0a0a"/>'
                   f'<circle cx="{cx}" cy="{cy}" r="{r-1}" fill="url(#silverTop)"/></g>')
            if self.mode == "design":
                self.silver_pointer(cx, cy, r, val)
        else:
            self.a(f'<g filter="url(#sh)"><circle cx="{cx}" cy="{cy}" r="{r+1.5}" fill="url(#knobSkirt)"/></g>')
            if self.mode == "design":
                self.a(knob_top(cx, cy, r, val))
                self.a(f'<circle cx="{cx}" cy="{cy}" r="{r+1.3}" fill="url(#knobShine)"/>')
        if label:
            self.text(cx, cy + r + 27 + lab_dy, label)
        if label2:
            self.text(cx, cy + r + 36 + lab_dy, label2)

    def silver_pointer(self, cx, cy, r, val):
        ang = math.radians(-150 + 300 * val)
        self.a(f'<line x1="{cx+math.sin(ang)*r*0.3:.1f}" y1="{cy-math.cos(ang)*r*0.3:.1f}" x2="{cx+math.sin(ang)*(r-2):.1f}" '
               f'y2="{cy-math.cos(ang)*(r-2):.1f}" stroke="#333" stroke-width="2"/>')

    def led(self, lid, x, y, col="R", r=2.8):
        self.g["leds"][lid] = [x, y, r, 0 if col == "R" else 1]
        if self.mode == "design" and lid in DESIGN_LEDS:
            self.a(f'<circle cx="{x}" cy="{y}" r="{r*3.2}" fill="url(#glow{col})"/>')
            self.a(f'<circle cx="{x}" cy="{y}" r="{r}" fill="url(#led{col})"/>')
        else:
            off = "#3a0c08" if col == "R" else "#3a2a06"
            self.a(f'<circle cx="{x}" cy="{y}" r="{r}" fill="{off}" stroke="#120303" stroke-width="0.6"/>')

    def button(self, bid, cx, cy, label=None, kind="Black", s=22, leds=1, label2=None, ledcols=None):
        x, y = cx - s / 2, cy - s / 2
        self.g["buttons"][bid] = [x, y, s, s]
        self.a(f'<rect x="{x-2}" y="{y-2}" width="{s+4}" height="{s+4}" rx="2" fill="#050505"/>')
        self.a(f'<g filter="url(#shS)"><rect x="{x}" y="{y}" width="{s}" height="{s}" rx="1.8" fill="url(#btn{kind})"/></g>')
        self.a(f'<rect x="{x+1.5}" y="{y+1}" width="{s-3}" height="1.2" rx="0.6" fill="#fff" opacity="{0.35 if kind!="Black" else 0.18}"/>')
        if leds == 1:
            self.led(bid, cx, cy - s * 0.18)
        elif leds == 2:
            cols = ledcols or ["R", "Y"]
            for i in range(2):
                self.led(f"{bid}.{i}", cx - 4 + i * 8, cy - s * 0.18, cols[i], r=2.4)
        if label:
            self.text(cx, cy + s / 2 + 12, label)
        if label2:
            self.text(cx, cy + s / 2 + 21, label2)

    def wave(self, cx, cy, kind):
        w, h = 12, 9
        x0, y0 = cx - w / 2, cy + h / 2
        if kind == "saw":
            d = f"M{x0},{y0} L{x0+w*0.85},{y0-h} V{y0}"
        elif kind == "tri":
            d = f"M{x0},{y0} L{cx},{y0-h} L{x0+w},{y0}"
        else:
            d = f"M{x0},{y0} V{y0-h} H{cx} V{y0} H{x0+w} V{y0-h}"
        self.a(f'<path d="{d}" fill="none" stroke="{LBL}" stroke-width="1.5" stroke-linejoin="miter"/>')

    def bar_label(self, x0, x1, y, s):
        cx = (x0 + x1) / 2
        tw = len(s) * 5.2 + 10
        self.a(f'<rect x="{x0}" y="{y-0.6}" width="{(x1-x0)/2 - tw/2}" height="1.2" fill="{LBL}"/>')
        self.a(f'<rect x="{cx+tw/2}" y="{y-0.6}" width="{(x1-x0)/2 - tw/2}" height="1.2" fill="{LBL}"/>')
        self.text(cx, y + 2.7, s)

    def build(self):
        a, text = self.a, self.text
        WOOD = base64.b64encode(open(os.path.join(OUT, "woodtex.jpg"), "rb").read()).decode()
        a(f'<image href="data:image/jpeg;base64,{WOOD}" x="0" y="0" width="{W}" height="{H}" preserveAspectRatio="none"/>')
        for x0 in (0, W - 40):
            a(f'<rect x="{x0}" y="0" width="40" height="{H}" fill="url(#sideShade)"/>')
        a(f'<rect x="0" y="0" width="{W}" height="{H}" fill="url(#woodShade)"/>')
        PX0, PX1, PY0, PY1 = 40, 1960, 58, 412
        a(f'<rect x="{PX0-2}" y="{PY0-2}" width="{PX1-PX0+4}" height="{PY1-PY0+5}" fill="#000" opacity="0.55"/>')
        a(f'<rect x="{PX0}" y="{PY0}" width="{PX1-PX0}" height="{PY1-PY0}" fill="url(#panelG)"/>')
        a(f'<rect x="{PX0}" y="{PY0}" width="{PX1-PX0}" height="{PY1-PY0}" fill="#fff" filter="url(#noise)"/>')
        a(f'<rect x="{PX0}" y="{PY0}" width="{PX1-PX0}" height="1" fill="#58585c"/>')
        a(f'<rect x="{PX0}" y="{PY1}" width="{PX1-PX0}" height="10" fill="#000" opacity="0.35"/>')

        R1, R2, R3 = 133, 236, 340
        # ---- POLY-MOD / LFO / WHEEL-MOD
        self.box(55, 92, 410, 186, "POLY-MOD")
        self.knob("pmFiltEnv", 75, R1); self.knob("pmOscB", 175, R1)
        text(108, 169, "FILT ENV"); text(150, 169, "OSC B")
        self.bar_label(70, 190, 178, "SOURCE AMOUNT")
        self.button("pmFreqA", 277, R1 - 2, "FREQ A"); self.button("pmPwA", 330, R1 - 2, "PW A"); self.button("pmFilter", 383, R1 - 2, "FILTER")

        self.box(55, 195, 410, 289, "LFO")
        self.knob("lfoAmount", 88, R2, "INITIAL AMOUNT"); self.knob("lfoFreq", 178, R2, "FREQUENCY")
        for x, k, bid in ((277, "saw", "lfoSaw"), (330, "tri", "lfoTri"), (383, "sq", "lfoSq")):
            self.wave(x, 210, k); self.button(bid, x, R2 - 2)
        self.bar_label(262, 398, 271, "SHAPE")

        self.box(55, 298, 410, 391, "WHEEL-MOD")
        self.knob("wmMix", 75, R3, nums=["", "", "", "", "", "", "", "", "", "", ""])
        text(62, 383, "LFO", anchor="start"); text(118, 383, "NOISE", anchor="end"); text(90, 373, "SOURCE MIX", size=7)
        for x, s, bid in ((170, "FREQ A", "wmFreqA"), (223, "FREQ B", "wmFreqB"), (277, "PW A", "wmPwA"), (330, "PW B", "wmPwB"), (383, "FILTER", "wmFilter")):
            text(x, 315, s); self.button(bid, x, R3 - 3)
        self.bar_label(160, 398, 373, "DESTINATION")
        a(f'<rect x="427" y="92" width="1.5" height="298" fill="{LBL}" opacity="0.9"/>')

        # ---- oscillators
        self.box(444, 92, 805, 186, "OSCILLATOR A")
        self.knob("oscAFreq", 470, R1, "FREQUENCY")
        for x, k, bid in ((568, "saw", "oscASaw"), (621, "sq", "oscASq")):
            self.wave(x, 108, k); self.button(bid, x, R1 - 2)
        self.bar_label(552, 638, 165, "SHAPE")
        self.knob("oscAPw", 700, R1, "PULSE WIDTH")
        self.button("sync", 778, R1 - 2, "SYNC")

        self.box(444, 195, 1000, 289, "OSCILLATOR B")
        self.knob("oscBFreq", 470, R2, "FREQUENCY"); self.knob("oscBFine", 567, R2, "FINE")
        for x, k, bid in ((661, "saw", "oscBSaw"), (714, "tri", "oscBTri"), (767, "sq", "oscBSq")):
            self.wave(x, 210, k); self.button(bid, x, R2 - 2)
        self.bar_label(646, 783, 271, "SHAPE")
        self.knob("oscBPw", 838, R2, "PULSE WIDTH")
        self.button("oscBLo", 922, R2 - 2, "LO FREQ"); self.button("oscBKbd", 975, R2 - 2, "KEYBOARD")

        # ---- mixer, vintage
        self.box(838, 92, 1110, 186, "MIXER")
        self.knob("mixA", 878, R1, "OSC A"); self.knob("mixB", 970, R1, "OSC B"); self.knob("mixNoise", 1063, R1, "NOISE")
        self.knob("vintage", 1071, R2, "VINTAGE", nums=["4", "", "", "", "", "", "", "", "", "", "1"])

        # ---- filter
        self.box(1146, 92, 1536, 289, "FILTER")
        self.button("filterRev", 1170, R1 - 2, "REV", leds=2)
        text(1163, 113, "1/2", size=6.6); text(1180, 113, "3", size=6.6)
        self.knob("cutoff", 1250, R1, "CUTOFF"); self.knob("resonance", 1342, R1, "RESONANCE"); self.knob("filtEnv", 1435, R1, "ENVELOPE AMOUNT")
        text(1503, 113, "HALF", size=6.6); text(1520, 113, "FULL", size=6.6)
        self.button("filterKbd", 1510, R1 - 2, "KEYBOARD", leds=2)
        for x, s, kid in ((1203, "ATTACK", "fA"), (1295, "DECAY", "fD"), (1388, "SUSTAIN", "fS"), (1480, "RELEASE", "fR")):
            self.knob(kid, x, R2, s)

        # ---- right block
        self.knob("masterTune", 1631, 128, "MASTER TUNE", silver=True, nums=["5", "4", "3", "2", "1", "0", "1", "2", "3", "4", "5"])
        self.button("a440", 1708, R1 - 2, "A440")
        text(1793, 113, "FILT", size=6.6); text(1811, 113, "AMP", size=6.6)
        self.button("velocity", 1802, R1 - 2, "VELOCITY", leds=2)
        text(1887, 113, "FILT", size=6.6); text(1905, 113, "LFO", size=6.6)
        self.button("aftertouch", 1896, R1 - 2, "AFTERTOUCH", leds=2)
        self.box(1572, 194, 1942, 289, "AMPLIFIER")
        for x, s, kid in ((1616, "ATTACK", "aA"), (1710, "DECAY", "aD"), (1803, "SUSTAIN", "aS"), (1897, "RELEASE", "aR")):
            self.knob(kid, x, R2, s)

        # ---- bottom row
        self.knob("glide", 473, R3, "GLIDE RATE")
        self.button("unison", 578, R3 - 3, "UNISON")
        self.box(644, 298, 1536, 391, "PROGRAMMER")
        self.button("preset", 668, R3 - 3, "PRESET")
        self.button("record", 747, R3 - 3, "RECORD", kind="Red", s=24, leds=0)
        self.button("factory", 825, R3 - 3, "FACTORY", kind="Grey", s=24)
        for x, l1, top, bid in ((875, "GROUP", "Dec/−", "groupSel"), (924, "BANK", "Inc/+", "bankSel")):
            text(x, 318, top, size=6, weight=600, fill="#bdbcb7")
            self.button(bid, x, R3 - 3, l1, kind="Grey", s=24, leds=1, label2="SELECT")
        DX = 962
        self.g["display"] = [DX, R3 - 22, 80, 40]
        a(f'<rect x="{DX}" y="{R3-22}" width="80" height="40" rx="2" fill="#0a0a0a" stroke="#000" stroke-width="2"/>')
        a(f'<rect x="{DX+4}" y="{R3-18}" width="72" height="32" fill="#1e0303"/>')
        self.g["digits"] = []
        for i, ch in enumerate("144"):
            self.g["digits"].append([DX + 10 + i * 22, R3 - 15, 0.88])
            self.digit(DX + 10 + i * 22, R3 - 15, ch if self.mode == "design" else "", 0.88)
        text(DX + 40, R3 + 37, "GROUP|BANK|PRGM", size=7)
        for i in range(8):
            self.button(f"prog{i}", 1078 + i * 50.5, R3 - 3, str(i + 1), kind="Grey", s=24)
        self.bar_label(1060, 1450, 383, "PROGRAM SELECT")
        self.button("globals", 1510, R3 - 3, "GLOBALS", kind="Grey", s=24, leds=2)

        self.button("hold", 1616, R3 - 3, None)
        text(1604, R3 + 30, "RELEASE")
        a(f'<rect x="1621" y="{R3+23}" width="26" height="9" rx="4.5" fill="{LBL}"/>')
        text(1634, R3 + 30, "HOLD", fill="#1c1c1e", size=6.8)
        self.knob("volume", 1755, 333, "VOLUME", silver=True)
        self.button("tune", 1896, R3 - 3, "TUNE", kind="Grey", s=24, leds=0)

        # ---- name plate (logo C: Eagle Lake, silver on a light metal plate)
        PLX, PLY, PLW, PLH = 1636, 452, 238, 50
        a(f'<g filter="url(#sh)"><rect x="{PLX}" y="{PLY}" width="{PLW}" height="{PLH}" rx="6" fill="url(#plateG)"/></g>')
        a(f'<rect x="{PLX+1}" y="{PLY+0.8}" width="{PLW-2}" height="1" rx="0.5" fill="#fff"/>')
        a(f'<text x="{PLX+PLW/2}" y="{PLY+35}" font-family="Logo" font-size="31" fill="url(#logoG)" text-anchor="middle" '
          f'stroke="#55595e" stroke-width="0.25" textLength="{PLW-36}" lengthAdjust="spacingAndGlyphs">brophet-10</text>')

        # ---- keyboard area
        KY0, KY1 = 538, 818
        KX0, KX1 = 214, 1965
        a(f'<rect x="32" y="{KY0}" width="{KX0-32}" height="{KY1-KY0}" fill="#141415"/>')
        a(f'<rect x="32" y="{KY0}" width="{KX0-32}" height="{KY1-KY0}" fill="#fff" filter="url(#noise)"/>')
        self.g["wheels"] = {}
        for i, (wx, lab, wid) in enumerate(((100, "PITCH", "pitch"), (165, "MOD", "mod"))):
            a(f'<rect x="{wx-22}" y="610" width="44" height="122" rx="6" fill="#050505"/>')
            self.g["wheels"][wid] = [wx - 14, 616, 28, 110]
            if self.mode == "design":
                a(wheel_svg(wx - 14, 616, 28, 110, 0.5 if wid == "pitch" else 0.0))
            text(wx, 750, lab, size=7.4)
        nW = 36
        kw = (KX1 - KX0) / nW
        a(f'<rect x="{KX0-2}" y="{KY0}" width="{KX1-KX0+4}" height="{KY1-KY0+4}" fill="#060606"/>')
        self.g["whiteKeys"] = []
        for i in range(nW):
            x = KX0 + i * kw
            self.g["whiteKeys"].append([x + 0.8, KY0, kw - 1.6, KY1 - KY0])
            a(f'<rect x="{x+0.8:.1f}" y="{KY0}" width="{kw-1.6:.1f}" height="{KY1-KY0}" rx="2.5" fill="url(#whiteKey)"/>')
        BLK = {0: -0.08, 1: 0.08, 3: -0.1, 4: 0, 5: 0.1}
        bh = (KY1 - KY0) * 0.63
        bw = kw * 0.56
        self.g["blackKeys"] = []
        for i in range(nW - 1):
            n = i % 7
            if n in BLK:
                cx = KX0 + (i + 1) * kw + BLK[n] * kw
                x = cx - bw / 2
                self.g["blackKeys"].append([x, KY0, bw, bh - 2])
                a(f'<g filter="url(#sh)"><rect x="{x:.1f}" y="{KY0-2}" width="{bw:.1f}" height="{bh:.1f}" rx="2.2" fill="url(#blackKey)"/></g>')
                a(f'<rect x="{x:.1f}" y="{KY0-2}" width="{bw:.1f}" height="{bh:.1f}" rx="2.2" fill="url(#blackKeySide)"/>')
                a(f'<rect x="{x+3:.1f}" y="{KY0+8}" width="{bw-6:.1f}" height="{bh*0.7:.1f}" rx="1.5" fill="#fff" opacity="0.06"/>')
        a(f'<rect x="32" y="{KY0}" width="{KX1-32}" height="22" fill="url(#lipShadow)"/>')
        a(f'<rect x="32" y="{KY1+4}" width="{KX1-28}" height="2" fill="#000" opacity="0.5"/>')
        return self

    def digit(self, dx, dy, ch, s):
        on = SEG.get(ch, "")
        g = []
        for k, (sx, sy, sw, sh) in SEGS.items():
            col = "#ff2a1a" if k in on else "#3a0806"
            g.append(f'<rect x="{dx+sx*s - (sy*0.1):.1f}" y="{dy+sy*s:.1f}" width="{sw*s:.1f}" height="{sh*s:.1f}" rx="1" fill="{col}"/>')
        self.a('<g filter="url(#segGlow)">' + "".join(g) + '</g>')

    def svg(self, scale=1.0):
        return (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W*scale:.0f}" height="{H*scale:.0f}">'
                + DEFS + "".join(self.o) + '</svg>')


SEG = {"1": "bc", "4": "fgbc", "0": "abcdef", "2": "abged", "3": "abgcd", "5": "afgcd", "6": "afgedc",
       "7": "abc", "8": "abcdefg", "9": "abcfgd", "-": "g"}
SEGS = {"a": (3, 0, 12, 3), "b": (15, 3, 3, 11), "c": (15, 16, 3, 11), "d": (3, 27, 12, 3),
        "e": (0, 16, 3, 11), "f": (0, 3, 3, 11), "g": (3, 13.5, 12, 3)}


def knob_top(cx, cy, r, val):
    ang = math.radians(-150 + 300 * val)
    parts = []
    for k in range(36):
        t = math.radians(k * 10)
        parts.append(f'<line x1="{cx+math.sin(t)*(r-0.5):.2f}" y1="{cy-math.cos(t)*(r-0.5):.2f}" x2="{cx+math.sin(t)*(r+1.3):.2f}" '
                     f'y2="{cy-math.cos(t)*(r+1.3):.2f}" stroke="#3a3a3d" stroke-width="0.8"/>')
    parts.append(f'<circle cx="{cx}" cy="{cy}" r="{r-1.5}" fill="url(#knobTop)"/>')
    parts.append(f'<line x1="{cx+math.sin(ang)*r*0.15:.2f}" y1="{cy-math.cos(ang)*r*0.15:.2f}" x2="{cx+math.sin(ang)*(r+1):.2f}" '
                 f'y2="{cy-math.cos(ang)*(r+1):.2f}" stroke="#f4f3ee" stroke-width="2" stroke-linecap="round"/>')
    return "".join(parts)


def wheel_svg(x, y, w, h, val):
    # Ridges move with the wheel's turn.
    parts = [f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="10" fill="url(#wheelG)"/>']
    off = (val * 60) % 6
    yy = y + off
    while yy < y + h:
        parts.append(f'<rect x="{x+2}" y="{yy:.1f}" width="{w-4}" height="2.6" fill="#000" opacity="0.55"/>')
        yy += 6
    parts.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="10" fill="url(#wheelV)"/>')
    return f'<g filter="url(#sh)">' + "".join(parts) + '</g>'


def page(svg):
    return f"<html><head>{FONTS}</head><body>{svg}</body></html>"


if __name__ == "__main__":
    d = Panel("design").build()
    open(os.path.join(OUT, "design.html"), "w").write(page(d.svg()))
    s = Panel("static").build()
    open(os.path.join(OUT, "static.html"), "w").write(page(s.svg()))
    json.dump(s.g, open(os.path.join(OUT, "geometry.json"), "w"), indent=1)
    # Sprites: a black knob's top (knurl, cap, pointer at 12 o'clock) and its fixed shine,
    # both for r = 13.5 in a 32 x 32 box centred on (16, 16).
    def sprite(body, w=32, h=32):
        return page(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" width="{w}" height="{h}">{DEFS}{body}</svg>')
    open(os.path.join(OUT, "knobTop.html"), "w").write(sprite(knob_top(16, 16, 13.5, 0.5)))
    open(os.path.join(OUT, "knobShine.html"), "w").write(sprite('<circle cx="16" cy="16" r="14.8" fill="url(#knobShine)"/>'))
    print("panel.py: wrote", OUT)

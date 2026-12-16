"""App icon: the Brophet-10 name plate (logo C, Eagle Lake, silver on a light metal plate) on walnut.
python3 tools/ui/wood.py && python3 tools/icon/icon.py && node tools/icon/render.js  ->  Resources/Icon/brophet10-icon.png"""
import base64, os
HERE = os.path.dirname(os.path.abspath(__file__))
UI = os.path.join(HERE, "..", "ui")
font = base64.b64encode(open(os.path.join(UI, "EagleLake-Regular.ttf"), "rb").read()).decode()
wood = base64.b64encode(open(os.path.join(UI, "build-ui", "woodtex.jpg"), "rb").read()).decode()
S = 1024
svg = f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {S} {S}" width="{S}" height="{S}">
<defs>
<style>@font-face{{font-family:Logo;src:url(data:font/ttf;base64,{font})}}</style>
<clipPath id="round"><rect width="{S}" height="{S}" rx="200"/></clipPath>
<linearGradient id="plate" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#fbfbfa"/><stop offset="0.45" stop-color="#e9e9e6"/><stop offset="0.55" stop-color="#dcdcd8"/><stop offset="1" stop-color="#f2f2ef"/></linearGradient>
<linearGradient id="logo" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#b9bcc0"/><stop offset="0.4" stop-color="#7d8187"/><stop offset="0.52" stop-color="#5d6167"/><stop offset="0.75" stop-color="#9ea2a7"/><stop offset="1" stop-color="#c8cbcf"/></linearGradient>
<linearGradient id="shade" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#000" stop-opacity="0.25"/><stop offset="0.2" stop-color="#000" stop-opacity="0"/><stop offset="1" stop-color="#000" stop-opacity="0.3"/></linearGradient>
<filter id="sh" x="-20%" y="-20%" width="140%" height="160%"><feDropShadow dx="0" dy="14" stdDeviation="16" flood-color="#000" flood-opacity="0.6"/></filter>
</defs>
<g clip-path="url(#round)">
<image href="data:image/jpeg;base64,{wood}" x="-700" y="-150" width="3200" height="1400" preserveAspectRatio="none"/>
<rect width="{S}" height="{S}" fill="url(#shade)"/>
</g>
<g filter="url(#sh)"><rect x="92" y="262" width="840" height="500" rx="56" fill="url(#plate)"/></g>
<rect x="150" y="266" width="724" height="5" rx="2.5" fill="#fff"/>
<text x="512" y="478" font-family="Logo" font-size="172" textLength="700" lengthAdjust="spacingAndGlyphs" fill="url(#logo)" text-anchor="middle" stroke="#55595e" stroke-width="1.6">brophet</text>
<text x="512" y="672" font-family="Logo" font-size="172" fill="url(#logo)" text-anchor="middle" stroke="#55595e" stroke-width="1.6">-10</text>
</svg>'''
open(os.path.join(HERE, "icon.html"), "w").write(f'<html><body style="margin:0;background:transparent">{svg}</body></html>')

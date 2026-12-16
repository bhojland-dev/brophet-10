// Renders the panel made by panel.py: Resources/UI/panel.jpg (the static background, 1.6x the
// panel's 2000 x 875 coordinates), the knob sprites at 4x, a design picture (docs/), and
// Source/PanelGeometry.h. Run: python3 tools/ui/wood.py && python3 tools/ui/panel.py && node tools/ui/render-assets.js
const path = require('path');
const fs = require('fs');
const { chromium } = require('playwright');

(async () => {
  const here = __dirname;
  const root = path.resolve(here, '..', '..');
  const out = path.join(here, 'build-ui');
  const ui = path.join(root, 'Resources', 'UI');
  fs.mkdirSync(ui, { recursive: true });
  const browser = await chromium.launch();

  const shot = async (name, file, scale, opts) => {
    const page = await browser.newPage({ viewport: { width: 2000, height: 875 }, deviceScaleFactor: scale });
    await page.goto('file://' + path.join(out, name + '.html'));
    await page.evaluate(() => document.fonts.ready);
    await page.waitForTimeout(300);
    await (await page.$('svg')).screenshot({ path: file, ...opts });
    await page.close();
  };
  await shot('static', path.join(ui, 'panel.jpg'), 1.6, { type: 'jpeg', quality: 90 });
  await shot('design', path.join(out, 'design.png'), 1.6, {});
  for (const k of ['knobTop', 'knobShine'])
    await shot(k, path.join(ui, k + '.png'), 4, { omitBackground: true });
  await browser.close();

  const g = JSON.parse(fs.readFileSync(path.join(out, 'geometry.json'), 'utf8'));
  const f = (v) => (Math.round(v * 100) / 100).toFixed(2) + 'f';
  const r = (a) => `{ ${a.map(f).join(', ')} }`;
  const knobIds = Object.keys(g.knobs);
  const buttonIds = Object.keys(g.buttons);
  const ledIds = Object.keys(g.leds);
  const h = `// Made by tools/ui/render-assets.js from tools/ui/panel.py. Do not edit by hand.
// Coordinates are panel units (${g.size[0]} x ${g.size[1]}); panel.jpg is 1.6 times this size.
#pragma once
#include <array>

namespace brophet::geometry
{
    using R = std::array<float, 4>;
    struct Knob { const char* id; float x, y, r; bool silver; };   // centre and cap radius
    struct Named { const char* id; R r; };
    struct Led { const char* id; float x, y, r; bool yellow; };

    constexpr float width = ${f(g.size[0])}, height = ${f(g.size[1])};
    constexpr int lowestNote = ${g.lowestNote};

    constexpr std::array<Knob, ${knobIds.length}> knobs { {
${knobIds.map((id) => { const k = g.knobs[id]; return `        { "${id}", ${f(k[0])}, ${f(k[1])}, ${f(k[2])}, ${k[3] ? 'true' : 'false'} }`; }).join(',\n')}
    } };
    constexpr std::array<Named, ${buttonIds.length}> buttons { {
${buttonIds.map((id) => `        { "${id}", ${r(g.buttons[id])} }`).join(',\n')}
    } };
    constexpr std::array<Led, ${ledIds.length}> leds { {
${ledIds.map((id) => { const l = g.leds[id]; return `        { "${id}", ${f(l[0])}, ${f(l[1])}, ${f(l[2])}, ${l[3] ? 'true' : 'false'} }`; }).join(',\n')}
    } };
    constexpr R display = ${r(g.display)};
    // Each digit: x, y of its top left and its scale (segments as in panel.py).
    constexpr std::array<std::array<float, 3>, ${g.digits.length}> digits { { ${g.digits.map(r).join(', ')} } };
    constexpr R pitchWheel = ${r(g.wheels.pitch)}, modWheel = ${r(g.wheels.mod)};
    constexpr std::array<R, ${g.whiteKeys.length}> whiteKeys { {
${g.whiteKeys.map((a) => '        ' + r(a)).join(',\n')}
    } };
    constexpr std::array<R, ${g.blackKeys.length}> blackKeys { {
${g.blackKeys.map((a) => '        ' + r(a)).join(',\n')}
    } };
}
`;
  fs.writeFileSync(path.join(root, 'Source', 'PanelGeometry.h'), h);
  fs.mkdirSync(path.join(root, 'docs'), { recursive: true });
  // docs/brophet-10.jpg and download-page/docs/brophet-10.jpg are made from build-ui/design.png (1600 x 700).
  console.log('Wrote Resources/UI and Source/PanelGeometry.h');
})();

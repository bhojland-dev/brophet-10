#include "PluginEditor.h"
#include "PanelGeometry.h"
#include "BinaryData.h"

namespace g = brophet::geometry;

namespace
{
    juce::Rectangle<float> rect (const g::R& r) { return { r[0], r[1], r[2], r[3] }; }

    // The display's segments (as drawn in tools/ui/panel.py): x, y, width, height.
    struct Seg { char id; float x, y, w, h; };
    const Seg segments[] = { { 'a', 3, 0, 12, 3 }, { 'b', 15, 3, 3, 11 }, { 'c', 15, 16, 3, 11 }, { 'd', 3, 27, 12, 3 },
                             { 'e', 0, 16, 3, 11 }, { 'f', 0, 3, 3, 11 }, { 'g', 3, 13.5f, 12, 3 } };

    const char* segmentsFor (juce::juce_wchar c)
    {
        switch (c)
        {
            case '0': return "abcdef"; case '1': return "bc"; case '2': return "abged"; case '3': return "abgcd";
            case '4': return "fgbc"; case '5': return "afgcd"; case '6': return "afedcg"; case '7': return "abc";
            case '8': return "abcdefg"; case '9': return "abcdfg"; case '-': return "g";
            case 'b': return "cdefg"; case 't': return "defg"; case 'u': return "cde"; case 'n': return "ceg";
            case 'r': return "eg"; case 'E': return "adefg"; case 'C': return "adef"; case 'A': return "abcefg";
            case 'F': return "aefg"; case 'U': return "bcdef"; case 'P': return "abefg";
            default: return "";
        }
    }

    bool blink() { return (juce::Time::getMillisecondCounter() / 300) % 2 == 0; }

    juce::Typeface::Ptr labelTypeface()
    {
        static auto t = juce::Typeface::createSystemTypefaceFor (BinaryData::BarlowSemiCondensedSemiBold_ttf,
                                                                 BinaryData::BarlowSemiCondensedSemiBold_ttfSize);
        return t;
    }

    // Buttons that switch a program's on/off parameter of the same name.
    const char* const toggles[] = { "pmFreqA", "pmPwA", "pmFilter", "lfoSaw", "lfoTri", "lfoSq", "wmFreqA", "wmFreqB",
                                    "wmPwA", "wmPwB", "wmFilter", "oscASaw", "oscASq", "sync", "oscBSaw", "oscBTri",
                                    "oscBSq", "oscBLo", "oscBKbd", "unison" };
    bool isToggle (const juce::String& id)
    {
        for (auto* t : toggles) if (id == t) return true;
        return false;
    }

    constexpr float knobTravel = 230.0f;   // screen pixels of drag for the whole range
}

BrophetEditor::BrophetEditor (BrophetProcessor& p)
    : AudioProcessorEditor (p), processor (p)
{
    panel = juce::ImageCache::getFromMemory (BinaryData::panel_jpg, BinaryData::panel_jpgSize);
    knobTop = juce::ImageCache::getFromMemory (BinaryData::knobTop_png, BinaryData::knobTop_pngSize);
    knobShine = juce::ImageCache::getFromMemory (BinaryData::knobShine_png, BinaryData::knobShine_pngSize);

    constrainer.setFixedAspectRatio (g::width / g::height);
    constrainer.setSizeLimits (900, (int) (900 * g::height / g::width), 3200, (int) (3200 * g::height / g::width));
    setConstrainer (&constrainer);
    setResizable (true, true);
    setSize (1300, (int) std::round (1300 * g::height / g::width));
    lastShownProgram = processor.currentProgram.load();
    lastShownFactory = processor.factory.load();
    startTimerHz (30);
}

BrophetEditor::~BrophetEditor() { stopTimer(); }

float BrophetEditor::scale() const { return (float) getWidth() / g::width; }
juce::Point<float> BrophetEditor::toPanel (juce::Point<float> p) const { return p / scale(); }
juce::Rectangle<float> BrophetEditor::toScreen (juce::Rectangle<float> r) const
{
    const float s = scale();
    return { r.getX() * s, r.getY() * s, r.getWidth() * s, r.getHeight() * s };
}

void BrophetEditor::timerCallback()
{
    // A program chosen from the host: show its name for a moment.
    const int cur = processor.currentProgram.load();
    const bool fac = processor.factory.load();
    if (cur != lastShownProgram || fac != lastShownFactory)
    {
        lastShownProgram = cur;
        lastShownFactory = fac;
        showText (juce::String (processor.programAt (fac, cur).name));
    }
    repaint();
}

float BrophetEditor::param (const char* id) const { return processor.state.getRawParameterValue (id)->load(); }

void BrophetEditor::setParam (const char* id, float plain)
{
    if (auto* p = processor.state.getParameter (id))
    {
        p->beginChangeGesture();
        p->setValueNotifyingHost (p->convertTo0to1 (plain));
        p->endChangeGesture();
    }
}

// ---------------------------------------------------------------------------- knobs and hits
float BrophetEditor::knobValue (int index) const
{
    if (auto* p = processor.state.getParameter (g::knobs[(size_t) index].id)) return p->getValue();
    return 0.0f;
}

void BrophetEditor::setKnobValue (int index, float value)
{
    value = juce::jlimit (0.0f, 1.0f, value);
    if (auto* p = processor.state.getParameter (g::knobs[(size_t) index].id))
        if (std::abs (p->getValue() - value) > 1.0e-5f) p->setValueNotifyingHost (value);
}

int BrophetEditor::knobAt (juce::Point<float> p) const
{
    for (int i = 0; i < (int) g::knobs.size(); ++i)
    {
        const auto& k = g::knobs[(size_t) i];
        if (p.getDistanceFrom ({ k.x, k.y }) <= k.r + 9.0f) return i;
    }
    return -1;
}

juce::String BrophetEditor::buttonAt (juce::Point<float> p) const
{
    for (const auto& b : g::buttons)
        if (rect (b.r).expanded (3.0f).contains (p)) return b.id;
    return {};
}

int BrophetEditor::keyAt (juce::Point<float> p) const
{
    static const int whiteSteps[] = { 0, 2, 4, 5, 7, 9, 11 };
    int b = 0;
    for (int i = 0; i < (int) g::whiteKeys.size() - 1; ++i)
    {
        const int n = i % 7;
        if (n == 2 || n == 6) continue;
        if (b < (int) g::blackKeys.size() && rect (g::blackKeys[(size_t) b]).contains (p))
            return g::lowestNote + 12 * (i / 7) + whiteSteps[n] + 1;
        ++b;
    }
    for (int i = 0; i < (int) g::whiteKeys.size(); ++i)
        if (rect (g::whiteKeys[(size_t) i]).contains (p))
            return g::lowestNote + 12 * (i / 7) + whiteSteps[i % 7];
    return -1;
}

// ---------------------------------------------------------------------------- buttons
void BrophetEditor::showText (const juce::String& text)
{
    message = text;
    messageUntil = juce::Time::getMillisecondCounter() + 2200;
}

void BrophetEditor::chooseProgram (int group, int bank, int number)
{
    const int index = brophet::programIndex (group, bank, number);
    if (recordArmed)
    {
        processor.recordProgram (index);
        recordArmed = false;
        showText ("Recorded to user " + BrophetProcessor::programLabel (index));
        lastShownProgram = index;
        lastShownFactory = false;
    }
    else
        processor.selectProgram (processor.factory.load(), index);
}

void BrophetEditor::pressButton (const juce::String& id)
{
    const int cur = processor.currentProgram.load();
    if (isToggle (id)) { setParam (id.toRawUTF8(), param (id.toRawUTF8()) > 0.5f ? 0.0f : 1.0f); return; }
    if (id == "filterRev") setParam ("filterRev", param ("filterRev") > 0.5f ? 0.0f : 1.0f);
    else if (id == "filterKbd") setParam ("filterKbd", (float) (((int) std::round (param ("filterKbd")) + 1) % 3));
    else if (id == "velocity") setParam ("velocity", (float) (((int) std::round (param ("velocity")) + 1) % 4));
    else if (id == "aftertouch") setParam ("aftertouch", (float) (((int) std::round (param ("aftertouch")) + 1) % 4));
    else if (id == "a440") processor.a440 = ! processor.a440.load();
    else if (id == "hold") processor.hold = ! processor.hold.load();
    else if (id == "tune") { displayOverride = "tun"; displayUntil = juce::Time::getMillisecondCounter() + 1500; }
    else if (id == "globals")
    {
        const int r = processor.bendRange.load();
        processor.bendRange = r == 2 ? 5 : (r == 5 ? 12 : 2);
        displayOverride = processor.bendRange.load() == 12 ? "b12" : "b " + juce::String (processor.bendRange.load());
        displayUntil = juce::Time::getMillisecondCounter() + 1800;
        showText ("Pitch wheel range " + juce::String (processor.bendRange.load()) + " semitones");
    }
    else if (id == "preset")
    {
        if (processor.manual.load()) processor.selectProgram (processor.factory.load(), cur);
        else processor.setManual (true);
        recordArmed = false; pending = Pending::none;
    }
    else if (id == "factory")
    {
        const bool f = ! processor.factory.load();
        if (processor.manual.load()) processor.factory = f;
        else processor.selectProgram (f, cur);
        showText (f ? "Factory programs" : "User programs");
    }
    else if (id == "record")
    {
        recordArmed = ! recordArmed;
        pending = Pending::none;
        if (recordArmed) showText ("Record: choose a program number");
    }
    else if (id == "groupSel") pending = pending == Pending::group ? Pending::none : Pending::group;
    else if (id == "bankSel") pending = pending == Pending::bank ? Pending::none : Pending::bank;
    else if (id.startsWith ("prog"))
    {
        const int n = id.getTrailingIntValue();
        int group = brophet::groupOf (cur), bank = brophet::bankOf (cur), number = brophet::numberOf (cur);
        if (pending == Pending::group || pending == Pending::bank)
        {
            if (n > 4) { showText ("Groups and banks are 1 to 5"); return; }
            (pending == Pending::group ? group : bank) = n;
            pending = Pending::none;
        }
        else number = n;
        chooseProgram (group, bank, number);
    }
}

bool BrophetEditor::ledOn (const juce::String& id) const
{
    const int cur = processor.currentProgram.load();
    const bool manual = processor.manual.load();
    auto ip = [this] (const char* p) { return (int) std::round (param (p)); };
    if (isToggle (id)) return param (id.toRawUTF8()) > 0.5f;
    if (id == "filterRev.0") return ip ("filterRev") == 0;
    if (id == "filterRev.1") return ip ("filterRev") == 1;
    if (id == "filterKbd.0") return ip ("filterKbd") == 1;
    if (id == "filterKbd.1") return ip ("filterKbd") == 2;
    if (id == "velocity.0") return (ip ("velocity") & 1) != 0;
    if (id == "velocity.1") return (ip ("velocity") & 2) != 0;
    if (id == "aftertouch.0") return (ip ("aftertouch") & 1) != 0;
    if (id == "aftertouch.1") return (ip ("aftertouch") & 2) != 0;
    if (id == "a440") return processor.a440.load();
    if (id == "hold") return processor.hold.load();
    if (id == "preset") return ! manual;
    if (id == "factory") return processor.factory.load();
    if (id == "groupSel") return pending == Pending::group && blink();
    if (id == "bankSel") return pending == Pending::bank && blink();
    if (id == "globals.0") return processor.bendRange.load() == 5;
    if (id == "globals.1") return processor.bendRange.load() == 12;
    if (id.startsWith ("prog"))
    {
        if (recordArmed) return blink();
        return ! manual && brophet::numberOf (cur) == id.getTrailingIntValue();
    }
    return false;
}

// ---------------------------------------------------------------------------- mouse
void BrophetEditor::mouseDown (const juce::MouseEvent& e)
{
    const auto p = toPanel (e.position);
    dragStart = e.position;

    const auto button = buttonAt (p);
    if (button.isNotEmpty())
    {
        pressedButton = button;
        pressButton (button);
        repaint();
        return;
    }
    const int k = knobAt (p);
    if (k >= 0)
    {
        drag = Drag::knob;
        dragKnob = k;
        dragStartValue = knobValue (k);
        if (auto* param = processor.state.getParameter (g::knobs[(size_t) k].id)) param->beginChangeGesture();
        return;
    }
    if (rect (g::pitchWheel).expanded (6.0f).contains (p)) { drag = Drag::pitch; dragStartValue = processor.pitchWheel.load(); return; }
    if (rect (g::modWheel).expanded (6.0f).contains (p)) { drag = Drag::mod; dragStartValue = processor.modWheel.load(); return; }
    const int key = keyAt (p);
    if (key >= 0)
    {
        drag = Drag::key;
        heldKey = key;
        const auto& wk = g::whiteKeys[0];
        const float vel = juce::jlimit (0.3f, 1.0f, 0.35f + 0.75f * (p.y - wk[1]) / wk[3]);   // nearer the front = louder
        processor.keyboardState.noteOn (1, key, vel);
    }
}

void BrophetEditor::mouseDrag (const juce::MouseEvent& e)
{
    const float dy = dragStart.y - e.position.y;
    const float fine = e.mods.isShiftDown() ? 0.2f : 1.0f;
    if (drag == Drag::knob && dragKnob >= 0)
        setKnobValue (dragKnob, dragStartValue + dy * fine / knobTravel);
    else if (drag == Drag::pitch)
        processor.pitchWheel = juce::jlimit (-1.0f, 1.0f, dragStartValue + dy / (g::pitchWheel[3] * 0.5f * scale()));
    else if (drag == Drag::mod)
        processor.modWheel = juce::jlimit (0.0f, 1.0f, dragStartValue + dy / (g::modWheel[3] * scale()));
    else if (drag == Drag::key)
    {
        const int key = keyAt (toPanel (e.position));
        if (key != heldKey)
        {
            if (heldKey >= 0) processor.keyboardState.noteOff (1, heldKey, 0.0f);
            heldKey = key;
            if (key >= 0) processor.keyboardState.noteOn (1, key, 0.8f);
        }
    }
}

void BrophetEditor::mouseUp (const juce::MouseEvent&)
{
    if (drag == Drag::knob && dragKnob >= 0)
        if (auto* param = processor.state.getParameter (g::knobs[(size_t) dragKnob].id)) param->endChangeGesture();
    if (drag == Drag::pitch) processor.pitchWheel = 0.0f;   // the pitch wheel springs back
    if (heldKey >= 0) processor.keyboardState.noteOff (1, heldKey, 0.0f);
    heldKey = -1;
    drag = Drag::none;
    dragKnob = -1;
    pressedButton.clear();
    repaint();
}

void BrophetEditor::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& w)
{
    const int k = knobAt (toPanel (e.position));
    if (k >= 0) setKnobValue (k, knobValue (k) + w.deltaY * 0.12f);
}

// ---------------------------------------------------------------------------- drawing
void BrophetEditor::drawLed (juce::Graphics& gr, float x, float y, float r, bool yellow)
{
    const float s = scale();
    const juce::Point<float> c (x * s, y * s);
    const auto glowCol = yellow ? juce::Colour (0x80ffb010) : juce::Colour (0x8cff2a10);
    juce::ColourGradient glow (glowCol, c, glowCol.withAlpha (0.0f), c.translated (r * 3.2f * s, 0), true);
    gr.setGradientFill (glow);
    gr.fillEllipse (c.x - r * 3.2f * s, c.y - r * 3.2f * s, r * 6.4f * s, r * 6.4f * s);
    juce::ColourGradient led (yellow ? juce::Colour (0xfffffbe0) : juce::Colour (0xfffff0e8), c,
                              yellow ? juce::Colour (0xff8a5a04) : juce::Colour (0xff8a0a04), c.translated (r * s, 0), true);
    led.addColour (0.38, yellow ? juce::Colour (0xffffc21a) : juce::Colour (0xffff2a1a));
    gr.setGradientFill (led);
    gr.fillEllipse (c.x - r * s, c.y - r * s, 2 * r * s, 2 * r * s);
}

void BrophetEditor::drawDisplay (juce::Graphics& gr)
{
    const int cur = processor.currentProgram.load();
    juce::String text = BrophetProcessor::programLabel (cur);
    const auto now = juce::Time::getMillisecondCounter();
    if (now < displayUntil) text = displayOverride;
    else if (processor.manual.load()) text = "---";
    else if (recordArmed) text = blink() ? text : "   ";
    else if (pending == Pending::group) text = (blink() ? text.substring (0, 1) : juce::String (" ")) + text.substring (1);
    else if (pending == Pending::bank) text = text.substring (0, 1) + (blink() ? text.substring (1, 2) : juce::String (" ")) + text.substring (2);

    const float s = scale();
    for (int d = 0; d < (int) g::digits.size(); ++d)
    {
        const auto& dg = g::digits[(size_t) d];
        const juce::String on (segmentsFor (text[d]));
        juce::Path lit;
        for (const auto& seg : segments)
            if (on.containsChar (seg.id))
            {
                const float x = dg[0] + seg.x * dg[2] - seg.y * 0.1f, y = dg[1] + seg.y * dg[2];
                lit.addRoundedRectangle (x * s, y * s, seg.w * dg[2] * s, seg.h * dg[2] * s, 1.0f * s);
            }
        gr.setColour (juce::Colour (0x50ff2a1a));
        gr.strokePath (lit, juce::PathStrokeType (2.4f * s));
        gr.setColour (juce::Colour (0xffff2a1a));
        gr.fillPath (lit);
    }

    // The program's name (and short notes) above the display for a moment.
    if (now < messageUntil && message.isNotEmpty())
    {
        const auto disp = rect (g::display);
        auto box = juce::Rectangle<float> (0, 0, 190, 17).withCentre ({ disp.getCentreX(), disp.getY() - 30.0f });
        box = toScreen (box);
        gr.setColour (juce::Colour (0xe80c0c0d));
        gr.fillRoundedRectangle (box, 3.0f * s);
        gr.setColour (juce::Colour (0xffff5040));
        gr.setFont (juce::FontOptions (labelTypeface()).withHeight (12.0f * s));
        gr.drawText (message.toUpperCase(), box, juce::Justification::centred);
    }
}

void BrophetEditor::drawWheel (juce::Graphics& gr, const std::array<float, 4>& r, float turn)
{
    const auto b = toScreen (rect (r));
    const float s = scale();
    gr.saveState();
    juce::Path clip;
    clip.addRoundedRectangle (b, 10.0f * s);
    gr.reduceClipRegion (clip);
    juce::ColourGradient body (juce::Colour (0xff050505), b.getX(), 0, juce::Colour (0xff050505), b.getRight(), 0, false);
    body.addColour (0.5, juce::Colour (0xff2e2e30));
    gr.setGradientFill (body);
    gr.fillRect (b);
    // Ridges move as the wheel turns.
    const float step = 6.0f * s;
    float y = b.getY() + std::fmod (turn * 60.0f * s, step);
    if (y > b.getY()) y -= step;
    gr.setColour (juce::Colours::black.withAlpha (0.55f));
    for (; y < b.getBottom(); y += step)
        gr.fillRect (b.getX() + 2.0f * s, y, b.getWidth() - 4.0f * s, 2.6f * s);
    juce::ColourGradient shade (juce::Colours::black.withAlpha (0.75f), 0, b.getY(), juce::Colours::black.withAlpha (0.75f), 0, b.getBottom(), false);
    shade.addColour (0.3, juce::Colours::transparentBlack);
    shade.addColour (0.7, juce::Colours::transparentBlack);
    gr.setGradientFill (shade);
    gr.fillRect (b);
    gr.restoreState();
}

void BrophetEditor::paint (juce::Graphics& gr)
{
    const float s = scale();
    gr.fillAll (juce::Colour (0xff1b1b1d));
    gr.drawImage (panel, getLocalBounds().toFloat(), juce::RectanglePlacement::stretchToFit);

    // A pressed button dips a little darker.
    for (const auto& b : g::buttons)
        if (pressedButton == b.id)
        {
            gr.setColour (juce::Colours::black.withAlpha (0.3f));
            gr.fillRoundedRectangle (toScreen (rect (b.r)), 2.0f * s);
        }

    for (const auto& l : g::leds)
        if (ledOn (l.id)) drawLed (gr, l.x, l.y, l.r, l.yellow);

    drawDisplay (gr);

    // Knobs: a black cap turns (its shine stays put); the silver ones get a pointer line.
    for (int i = 0; i < (int) g::knobs.size(); ++i)
    {
        const auto& k = g::knobs[(size_t) i];
        const float angle = juce::degreesToRadians (-150.0f + 300.0f * knobValue (i));
        if (k.silver)
        {
            const juce::Point<float> c (k.x * s, k.y * s);
            const auto dir = juce::Point<float> (std::sin (angle), -std::cos (angle));
            gr.setColour (juce::Colour (0xff333333));
            gr.drawLine ({ c + dir * (k.r * 0.3f * s), c + dir * ((k.r - 2.0f) * s) }, 2.0f * s);
            continue;
        }
        const float size = 32.0f * (k.r / 13.5f) * s;   // the sprite's box
        const auto t = juce::AffineTransform::translation (-knobTop.getWidth() * 0.5f, -knobTop.getHeight() * 0.5f)
                           .scaled (size / (float) knobTop.getWidth())
                           .rotated (angle)
                           .translated (k.x * s, k.y * s);
        gr.drawImageTransformed (knobTop, t);
        gr.drawImage (knobShine, { k.x * s - size * 0.5f, k.y * s - size * 0.5f, size, size }, juce::RectanglePlacement::stretchToFit);
    }

    drawWheel (gr, g::pitchWheel, 0.5f + 0.5f * processor.pitchWheel.load());
    drawWheel (gr, g::modWheel, processor.modWheel.load());

    // Pressed keys.
    static const int whiteSteps[] = { 0, 2, 4, 5, 7, 9, 11 };
    for (int i = 0; i < (int) g::whiteKeys.size(); ++i)
        if (processor.keyboardState.isNoteOnForChannels (0xffff, g::lowestNote + 12 * (i / 7) + whiteSteps[i % 7]))
        {
            auto k = toScreen (rect (g::whiteKeys[(size_t) i]));
            juce::ColourGradient pg (juce::Colour (0x38000000), k.getX(), k.getY(), juce::Colour (0x10000000), k.getX(), k.getBottom(), false);
            gr.setGradientFill (pg);
            gr.fillRect (k);
        }
    int b = 0;
    for (int i = 0; i < (int) g::whiteKeys.size() - 1; ++i)
    {
        const int n = i % 7;
        if (n == 2 || n == 6) continue;
        if (b >= (int) g::blackKeys.size()) break;
        if (processor.keyboardState.isNoteOnForChannels (0xffff, g::lowestNote + 12 * (i / 7) + whiteSteps[n] + 1))
        {
            gr.setColour (juce::Colours::white.withAlpha (0.10f));
            gr.fillRect (toScreen (rect (g::blackKeys[(size_t) b])));
        }
        ++b;
    }
}

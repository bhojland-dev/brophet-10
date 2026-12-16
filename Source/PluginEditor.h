#pragma once
#include "PluginProcessor.h"

// The panel: the photo-style image (Resources/UI/panel.jpg) with the parts that move drawn on
// top: knob caps, lit LEDs, the program display, the wheels and pressed keys. It works like
// the original's panel:
//   a PROGRAM SELECT button (1-8) chooses a program in the current bank; GROUP SELECT or BANK
//   SELECT and then a button 1-5 chooses the group or bank. FACTORY switches between the factory
//   and the user programs; PRESET off plays the panel as it is (manual). RECORD and then a
//   program button stores the panel as a user program. GLOBALS sets the pitch wheel's range.
class BrophetEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit BrophetEditor (BrophetProcessor&);
    ~BrophetEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override {}
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    enum class Drag { none, knob, pitch, mod, key };
    enum class Pending { none, group, bank };

    void timerCallback() override;
    float scale() const;
    juce::Point<float> toPanel (juce::Point<float>) const;
    juce::Rectangle<float> toScreen (juce::Rectangle<float>) const;

    int knobAt (juce::Point<float>) const;
    juce::String buttonAt (juce::Point<float>) const;
    int keyAt (juce::Point<float>) const;
    float knobValue (int index) const;
    void setKnobValue (int index, float value);

    void pressButton (const juce::String& id);
    void chooseProgram (int group, int bank, int number);
    void showText (const juce::String& text);
    bool ledOn (const juce::String& id) const;
    float param (const char* id) const;
    void setParam (const char* id, float plain);

    void drawLed (juce::Graphics&, float x, float y, float r, bool yellow);
    void drawDisplay (juce::Graphics&);
    void drawWheel (juce::Graphics&, const std::array<float, 4>& r, float turn);

    BrophetProcessor& processor;
    juce::Image panel, knobTop, knobShine;
    juce::ComponentBoundsConstrainer constrainer;

    Drag drag = Drag::none;
    int dragKnob = -1;
    float dragStartValue = 0.0f;
    juce::Point<float> dragStart;
    int heldKey = -1;
    juce::String pressedButton;

    Pending pending = Pending::none;
    bool recordArmed = false;
    juce::String message, displayOverride;
    juce::uint32 messageUntil = 0, displayUntil = 0;
    int lastShownProgram = -1;
    bool lastShownFactory = true;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BrophetEditor)
};

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Presets.h"
#include "PatchFile.h"

namespace
{
    juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
    {
        using namespace juce;
        AudioProcessorValueTreeState::ParameterLayout layout;
        const brophet::Patch d = brophet::factoryPrograms()[0];
        for (const auto& f : brophet::floatFields())
            layout.add (std::make_unique<AudioParameterFloat> (ParameterID { f.id, 1 }, f.name, NormalisableRange<float> (0.0f, 1.0f), d.*(f.field)));
        for (const auto& f : brophet::boolFields())
            layout.add (std::make_unique<AudioParameterBool> (ParameterID { f.id, 1 }, f.name, d.*(f.field)));
        layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "filterRev", 1 }, "Filter Rev", StringArray { "Rev 1/2", "Rev 3" }, d.filterRev));
        layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "filterKbd", 1 }, "Filter Keyboard", StringArray { "Off", "Half", "Full" }, d.filterKbd));
        layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "velocity", 1 }, "Velocity", StringArray { "Off", "Filter", "Amp", "Filter+Amp" }, d.velocity));
        layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "aftertouch", 1 }, "Aftertouch", StringArray { "Off", "Filter", "LFO", "Filter+LFO" }, d.aftertouch));
        layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "masterTune", 1 }, "Master Tune", NormalisableRange<float> (0.0f, 1.0f), 0.5f));
        layout.add (std::make_unique<AudioParameterFloat> (ParameterID { "volume", 1 }, "Volume", NormalisableRange<float> (0.0f, 1.0f), 0.72f));
        return layout;
    }
}

BrophetProcessor::BrophetProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      state (*this, nullptr, "Brophet10State", createLayout())
{
    user = brophet::factoryPrograms();   // the user programs start as a copy of the factory ones
}

bool BrophetProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo();
}

void BrophetProcessor::prepareToPlay (double sampleRate, int)
{
    engine.prepare (sampleRate);
    keyboardState.reset();
}

brophet::Patch BrophetProcessor::panelPatch() const
{
    brophet::Patch p;
    auto v = [this] (const char* id) { return state.getRawParameterValue (id)->load(); };
    for (const auto& f : brophet::floatFields()) p.*(f.field) = v (f.id);
    for (const auto& f : brophet::boolFields()) p.*(f.field) = v (f.id) > 0.5f;
    for (const auto& f : brophet::intFields()) p.*(f.field) = juce::jlimit (0, f.maxValue, (int) std::round (v (f.id)));
    return p;
}

void BrophetProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    keyboardState.processNextMidiBuffer (midi, 0, buffer.getNumSamples(), true);

    juce::MidiBuffer playable;
    for (const auto m : midi)
    {
        const auto msg = m.getMessage();
        if (msg.isProgramChange())
        {
            pendingProgram = msg.getProgramChangeNumber();
            triggerAsyncUpdate();
            continue;
        }
        playable.addEvent (msg, m.samplePosition);
    }

    brophet::Controls c;
    c.pitchWheel = pitchWheel.load();
    c.modWheel = modWheel.load();
    c.masterTune = state.getRawParameterValue ("masterTune")->load();
    c.volume = state.getRawParameterValue ("volume")->load();
    c.hold = hold.load();
    c.a440 = a440.load();
    c.bendRange = bendRange.load();
    engine.setControls (c);
    engine.setPatch (panelPatch());
    engine.process (buffer, playable);
}

juce::AudioProcessorEditor* BrophetProcessor::createEditor() { return new BrophetEditor (*this); }

// ---------------------------------------------------------------------------- programs
juce::String BrophetProcessor::programLabel (int index)
{
    index = juce::jlimit (0, brophet::numPrograms - 1, index);
    return juce::String (brophet::groupOf (index) + 1) + juce::String (brophet::bankOf (index) + 1) + juce::String (brophet::numberOf (index) + 1);
}

brophet::Patch BrophetProcessor::programAt (bool fromFactory, int index) const
{
    index = juce::jlimit (0, brophet::numPrograms - 1, index);
    if (fromFactory) return brophet::factoryPrograms()[(size_t) index];
    const juce::SpinLock::ScopedLockType l (bankLock);
    return user[(size_t) index];
}

const juce::String BrophetProcessor::getProgramName (int index)
{
    if (! juce::isPositiveAndBelow (index, getNumPrograms())) return {};
    const bool f = index < brophet::numPrograms;
    const int i = index % brophet::numPrograms;
    return juce::String (f ? "F" : "U") + programLabel (i) + " " + juce::String (programAt (f, i).name);
}

void BrophetProcessor::setCurrentProgram (int index)
{
    if (! juce::isPositiveAndBelow (index, getNumPrograms())) return;
    selectProgram (index < brophet::numPrograms, index % brophet::numPrograms);
}

void BrophetProcessor::applyPatchToParameters (const brophet::Patch& p)
{
    auto set = [this] (const char* id, float plain)
    {
        if (auto* param = state.getParameter (id))
        {
            const float norm = param->convertTo0to1 (plain);
            if (std::abs (param->getValue() - norm) > 1.0e-6f) param->setValueNotifyingHost (norm);
        }
    };
    for (const auto& f : brophet::floatFields()) set (f.id, p.*(f.field));
    for (const auto& f : brophet::boolFields()) set (f.id, p.*(f.field) ? 1.0f : 0.0f);
    for (const auto& f : brophet::intFields()) set (f.id, (float) (p.*(f.field)));
}

void BrophetProcessor::selectProgram (bool fromFactory, int index)
{
    if (! juce::isPositiveAndBelow (index, brophet::numPrograms)) return;
    factory = fromFactory;
    currentProgram = index;
    manual = false;
    applyPatchToParameters (programAt (fromFactory, index));
    updateHostDisplay (ChangeDetails().withProgramChanged (true));
}

void BrophetProcessor::setManual (bool on) { manual = on; }

void BrophetProcessor::recordProgram (int index)
{
    if (! juce::isPositiveAndBelow (index, brophet::numPrograms)) return;
    auto p = panelPatch();
    p.name = programAt (factory.load(), currentProgram.load()).name;   // keeps the name it was made from
    {
        const juce::SpinLock::ScopedLockType l (bankLock);
        user[(size_t) index] = p;
    }
    factory = false;
    currentProgram = index;
    manual = false;
    updateHostDisplay (ChangeDetails().withProgramChanged (true));
}

void BrophetProcessor::handleAsyncUpdate()
{
    const int p = pendingProgram.exchange (-1);
    if (p >= 0) selectProgram (factory.load(), juce::jlimit (0, brophet::numPrograms - 1, p));
}

// ---------------------------------------------------------------------------- state
void BrophetProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto tree = state.copyState();
    tree.setProperty ("currentProgram", currentProgram.load(), nullptr);
    tree.setProperty ("factory", factory.load(), nullptr);
    tree.setProperty ("manual", manual.load(), nullptr);
    tree.setProperty ("hold", hold.load(), nullptr);
    tree.setProperty ("bendRange", bendRange.load(), nullptr);
    brophet::Bank copy;
    {
        const juce::SpinLock::ScopedLockType l (bankLock);
        copy = user;
    }
    tree.setProperty ("userPrograms", brophet::patchfile::toJson (copy), nullptr);
    if (auto xml = tree.createXml())
        copyXmlToBinary (*xml, destData);
}

void BrophetProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    const auto xml = getXmlFromBinary (data, sizeInBytes);
    if (xml == nullptr || ! xml->hasTagName (state.state.getType())) return;
    auto tree = juce::ValueTree::fromXml (*xml);
    brophet::Bank b;
    juce::String error;
    if (brophet::patchfile::fromJson (tree.getProperty ("userPrograms").toString(), b, error))
    {
        const juce::SpinLock::ScopedLockType l (bankLock);
        user = b;
    }
    currentProgram = juce::jlimit (0, brophet::numPrograms - 1, (int) tree.getProperty ("currentProgram", 0));
    factory = (bool) tree.getProperty ("factory", true);
    manual = (bool) tree.getProperty ("manual", false);
    hold = (bool) tree.getProperty ("hold", false);
    const int br = (int) tree.getProperty ("bendRange", 2);
    bendRange = (br == 5 || br == 12) ? br : 2;
    for (auto* key : { "currentProgram", "factory", "manual", "hold", "bendRange", "userPrograms" })
        tree.removeProperty (key, nullptr);
    state.replaceState (tree);   // the panel as it was saved, edits included
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new BrophetProcessor(); }

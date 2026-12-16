#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "ProphetEngine.h"

// Brophet-10. The panel's knobs and buttons are host parameters (automatable). The program
// memory works like the original's: 200 factory and 200 user programs in 5 groups of 5 banks of
// 8. Choosing a program sets the panel to it; RECORD stores the panel into a user program.
class BrophetProcessor : public juce::AudioProcessor, private juce::AsyncUpdater
{
public:
    BrophetProcessor();
    ~BrophetProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }

    // The host sees the 200 factory programs, then the 200 user programs.
    int getNumPrograms() override { return 2 * brophet::numPrograms; }
    int getCurrentProgram() override { return (factory.load() ? 0 : brophet::numPrograms) + currentProgram.load(); }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // ---- Program memory (message thread).
    void selectProgram (bool fromFactory, int index);   // sets the panel to the program
    void setManual (bool);                              // PRESET off: the sound is the panel
    void recordProgram (int index);                     // RECORD: panel -> user program
    brophet::Patch panelPatch() const;
    brophet::Patch programAt (bool fromFactory, int index) const;
    static juce::String programLabel (int index);       // "144"

    // ---- Panel state that is not part of a program.
    std::atomic<int> currentProgram { 0 };
    std::atomic<bool> factory { true };
    std::atomic<bool> manual { false };
    std::atomic<bool> hold { false };
    std::atomic<bool> a440 { false };
    std::atomic<int> bendRange { 2 };
    std::atomic<float> pitchWheel { 0.0f }, modWheel { 0.0f };

    juce::AudioProcessorValueTreeState state;
    juce::MidiKeyboardState keyboardState;     // the on-screen keys

private:
    void handleAsyncUpdate() override;
    void applyPatchToParameters (const brophet::Patch&);

    brophet::Engine engine;
    mutable juce::SpinLock bankLock;
    brophet::Bank user;
    std::atomic<int> pendingProgram { -1 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BrophetProcessor)
};

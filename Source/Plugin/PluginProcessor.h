#pragma once
#include "../Parameters/PluginParameters.h"
#include "../Presets/PresetManager.h"
#include "../SynthEngine/Engine.h"

class MonoPolyXProcessor : public juce::AudioProcessor, private juce::Timer
{
public:
    MonoPolyXProcessor();
    ~MonoPolyXProcessor() override { stopTimer(); }

    void prepareToPlay (double, int) override;
    void releaseResources() override {}
    void reset() override { resetRequest = true; }
    bool isBusesLayoutSupported (const BusesLayout& l) const override { return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo() && l.getMainInputChannelSet().isDisabled(); }
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using juce::AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "MONO-POLY X"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool supportsMPE() const override { return true; }
    double getTailLengthSeconds() const override { return 8.0; }
    int getNumPrograms() override { return 1; }                 // presets live in the browser, not in host programs
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return presets.currentName(); }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    // --- MIDI learn (message thread API, lock-free towards audio)
    void learn (int paramIndex) { learnTarget = paramIndex; }
    int learning() const { return learnTarget; }
    void forget (int paramIndex) { for (auto& m : ccMap) if (m == paramIndex) m = -1; }
    int ccFor (int paramIndex) const { for (int i = 0; i < 128; ++i) if (ccMap[(size_t) i] == paramIndex) return i; return -1; }

    // --- on-screen wheels, picked up by the next audio block
    void uiBend (float v) { bendUi = 8192 + juce::roundToInt (v * 8191.f); }
    void uiMod (float v)  { modUi = juce::roundToInt (v * 127.f); }

    juce::AudioProcessorValueTreeState state;
    mpx::PresetManager presets;
    juce::MidiKeyboardState keyboard;
    mpx::Engine engine;
    juce::Point<int> editorSize { 1200, 800 };
    std::atomic<float> cpu { 0 };

private:
    void timerCallback() override;
    std::atomic<int> bendUi { -1 }, modUi { -1 };
    std::array<std::atomic<float>*, (size_t) mpx::P::kCount> raw {};
    mpx::ParamBlock block {};
    mpx::FixedList<mpx::MidiEvent, 4096> events;
    std::array<std::atomic<int>, 128> ccMap; std::array<std::atomic<float>, 128> ccValue; std::array<std::atomic<bool>, 128> ccDirty;
    std::atomic<int> learnTarget { -1 }; std::atomic<bool> resetRequest { false };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MonoPolyXProcessor)
};

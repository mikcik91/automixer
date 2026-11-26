/*
  ==============================================================================

    PluginProcessor.h
    8-channel Automixer: automatic gain riding based on RMS + NOM limiting.

  ==============================================================================
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "AutomixerParams.h"

class AutomixerAudioProcessor : public juce::AudioProcessor
{
public:
    AutomixerAudioProcessor();
    ~AutomixerAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Shared state between DSP thread and editor (lock-free atomics)
    std::array<automixer::ChannelState, automixer::kNumChannels> channelStates;
    automixer::GlobalState globalState;

private:
    juce::AudioBuffer<float> mixBuffer; // stereo accumulation

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AutomixerAudioProcessor)
};

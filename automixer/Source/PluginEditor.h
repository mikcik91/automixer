/*
  ==============================================================================

    PluginEditor.h

  ==============================================================================
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "Components/InputChannelStrip.h"
#include "Components/ControlPanel.h"

class AutomixerAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit AutomixerAudioProcessorEditor(AutomixerAudioProcessor&);
    ~AutomixerAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    AutomixerAudioProcessor& processor;

    std::array<std::unique_ptr<InputChannelStrip>, automixer::kNumChannels> strips;
    std::unique_ptr<ControlPanel> controlPanel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AutomixerAudioProcessorEditor)
};

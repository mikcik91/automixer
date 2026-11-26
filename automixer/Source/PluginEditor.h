/*
  ==============================================================================

    PluginEditor.h
    Modern JUCE editor for the Automixer plugin.

  ==============================================================================
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "Components/OutputStereoChannel.h"

class AutomixerAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit AutomixerAudioProcessorEditor(AutomixerAudioProcessor&);
    ~AutomixerAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

    OutputStereoChannel& getOutputChannel() noexcept { return outputChannel; }

private:
    AutomixerAudioProcessor& processorRef;
    OutputStereoChannel outputChannel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AutomixerAudioProcessorEditor)
};

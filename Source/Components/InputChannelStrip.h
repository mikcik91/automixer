#pragma once

#include "../AutomixerParams.h"
#include "../PluginParameters.h"
#include "SimpleMeter.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

class InputChannelStrip : public juce::Component, public juce::Timer {
  public:
    InputChannelStrip(int channelIndex, juce::AudioProcessorValueTreeState& apvts,
                      automixer::ChannelState& state);
    ~InputChannelStrip() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

  private:
    void timerCallback() override;

    int                      channelIndex;
    automixer::ChannelState& state;

    juce::Label          channelLabel;
    juce::Label          inputGainLabel;
    SimpleMeter          meter;
    juce::Slider         inputGainKnob;
    juce::Slider         manualGainFader;
    juce::ToggleButton   soloButton{"S"};
    juce::ToggleButton   muteButton{"M"};
    juce::ToggleButton   autoButton{"AUTO"};
    juce::Label          priorityLabel;
    juce::Slider         priorityKnob;
    juce::Label          attenuationLabel;
    juce::Rectangle<int> grBarBounds; // drawn in paint() from attenuationDb

    juce::AudioProcessorValueTreeState::SliderAttachment inputGainAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment manualGainAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment priorityAttach;
    juce::AudioProcessorValueTreeState::ButtonAttachment soloAttach;
    juce::AudioProcessorValueTreeState::ButtonAttachment muteAttach;
    juce::ParameterAttachment                            modeAttach;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InputChannelStrip)
};

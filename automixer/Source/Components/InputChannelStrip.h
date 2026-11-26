/*
  ==============================================================================

    InputChannelStrip.h
    One vertical channel strip for the 8-channel Automixer:
    label, meter, gain knob, attenuation knob, M/S/A buttons.

  ==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_events/juce_events.h>
#include "SimpleMeter.h"
#include "../AutomixerParams.h"

class InputChannelStrip : public juce::Component,
                          public juce::Timer
{
public:
    explicit InputChannelStrip(int channelIndex, automixer::ChannelState& state);
    ~InputChannelStrip() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    automixer::ChannelState& getState() noexcept { return state; }

private:
    void timerCallback() override;

    int channelIndex;
    automixer::ChannelState& state;

    juce::Label   channelLabel;
    juce::Label   levelLabel;
    SimpleMeter   meter;
    juce::Slider  inputGainKnob;
    juce::Slider  attenuationKnob;
    juce::Label   inputGainLabel;
    juce::Label   attenuationLabel;
    juce::ToggleButton muteButton   { "M" };
    juce::ToggleButton soloButton   { "S" };
    juce::ToggleButton autoButton   { "A" };
    juce::ToggleButton manualButton { "MAN" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InputChannelStrip)
};

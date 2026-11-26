/*
  ==============================================================================

    ControlPanel.h
    Bottom control bar: threshold knob, max NOM, current NOM readout,
    master pre/post gain knobs and output meters.

  ==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_events/juce_events.h>
#include "SimpleMeter.h"
#include "../AutomixerParams.h"

class ControlPanel : public juce::Component,
                     public juce::Timer
{
public:
    explicit ControlPanel(automixer::GlobalState& state);
    ~ControlPanel() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    void timerCallback() override;

    automixer::GlobalState& state;

    juce::Label   thresholdLabel;
    juce::Slider  thresholdKnob;
    juce::Label   maxNOMLabel;
    juce::Slider  maxNOMSlider;
    juce::Label   currentNOMLabel;
    juce::Label   currentNOMValue;

    juce::Label   masterPreLabel;
    juce::Slider  masterPreKnob;
    juce::Label   masterPostLabel;
    juce::Slider  masterPostKnob;

    SimpleMeter   outMeterL;
    SimpleMeter   outMeterR;
    juce::Label   outLevelL;
    juce::Label   outLevelR;
    juce::Label   outLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ControlPanel)
};

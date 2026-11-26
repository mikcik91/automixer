/*
  ==============================================================================

    OutputStereoChannel.h
    Modern JUCE port of the legacy stereo output channel strip.

  ==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_events/juce_events.h>
#include "SimpleMeter.h"

class OutputStereoChannel : public juce::Component,
                            public juce::Timer
{
public:
    explicit OutputStereoChannel(int outChannelsNr);
    ~OutputStereoChannel() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void setCurrentRMS1(float newRMS);
    void setCurrentRMS2(float newRMS);

    void setMute(bool newMute);
    bool getMute() const noexcept { return mute; }

    juce::Slider* getPreFXGainKnob()  noexcept { return &preFxGain; }
    juce::Slider* getPostFXGainKnob() noexcept { return &postFxGain; }

private:
    void timerCallback() override;

    juce::Label levelLabel1, levelLabel2;
    juce::Label outputNr1, outputNr2;
    juce::Label preFxLabel, postFxLabel;
    juce::Slider preFxGain, postFxGain;

    std::array<SimpleMeter, 2> outMeterArray;
    juce::OwnedArray<juce::Label> meterLabels;

    float currentRMS1 = -60.0f;
    float currentRMS2 = -60.0f;
    bool mute = false;
    juce::Colour labelColour;
    int outChannelsNr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OutputStereoChannel)
};

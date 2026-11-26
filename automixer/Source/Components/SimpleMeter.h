/*
  ==============================================================================

    SimpleMeter.h
    Modern JUCE port of the legacy vertical level meter component.

  ==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class SimpleMeter : public juce::Component
{
public:
    SimpleMeter();
    ~SimpleMeter() override = default;

    void paint(juce::Graphics& g) override;

    float getMeterSize() const { return meterSize; }
    void setMeterSize(float newSize) { meterSize = newSize; }

    void setLevel(float newLevel);
    float getRatio() const { return ratio; }

    void setType(juce::String newType) { meterType = std::move(newType); }
    void setNumEl(int newNumEl);

private:
    void updateBlock();

    float level = 0.0f;
    float meterSize = 70.0f;
    float height = 200.0f;
    int numEl = 14;
    float deltaHigh = 0.0f;
    float space = 0.0f;
    float deltaWidth = 0.0f;
    float ratio = 0.0f;
    int block = 0;
    juce::String meterType { "MIC" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SimpleMeter)
};

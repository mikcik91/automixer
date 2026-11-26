/*
  ==============================================================================

    SimpleMeter.h
    Vertical LED-style level meter. Geometry is derived from the actual
    component height so it scales correctly when resized.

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

    void setLevel(float newLevel);
    float getLevel() const noexcept { return level; }

    void setNumElements(int newNumEl);
    int  getNumElements() const noexcept { return numElements; }

private:
    int levelToBlock() const noexcept;

    float level = -100.0f;
    int   numElements = 20;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SimpleMeter)
};

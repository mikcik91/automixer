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

    // dB range displayed by the meter: [-70, +10]
    float getMeterSize() const noexcept { return 80.0f; }

    // Vertical span of one scale segment, for label layout (14 segments).
    float getRatio() const noexcept { return static_cast<float>(getHeight() - 2) / 14.0f; }

private:
    int levelToBlock() const noexcept;

    float level = -100.0f;
    int   numElements = 20;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SimpleMeter)
};

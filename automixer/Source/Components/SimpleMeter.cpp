/*
  ==============================================================================

    SimpleMeter.cpp

  ==============================================================================
*/

#include "SimpleMeter.h"

SimpleMeter::SimpleMeter()
{
    setOpaque(false);
}

void SimpleMeter::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);

    const auto bounds = getLocalBounds().toFloat();
    const float gap   = juce::jmax(1.0f, bounds.getHeight() * 0.03f);
    const float barH  = (bounds.getHeight() - gap * (numElements - 1)) / numElements;
    const int   block = levelToBlock();

    // Draw from bottom (i=0) up; colour thresholds from green -> red
    for (int i = 0; i < numElements; ++i)
    {
        const float y = bounds.getBottom() - (i + 1) * barH - i * gap;

        if (i < block)
        {
            const float frac = static_cast<float>(i) / static_cast<float>(numElements - 1);
            if (frac < 0.6f)
                g.setColour(juce::Colours::green);
            else if (frac < 0.8f)
                g.setColour(juce::Colours::yellowgreen);
            else if (frac < 0.9f)
                g.setColour(juce::Colours::orange);
            else
                g.setColour(juce::Colours::red);
        }
        else
        {
            g.setColour(juce::Colour(0xff1a1a1a));
        }

        g.fillRect(bounds.getX() + 1.0f, y, bounds.getWidth() - 2.0f, barH);
    }
}

int SimpleMeter::levelToBlock() const noexcept
{
    // Map -70 dB .. +10 dB onto [0, numElements]
    constexpr float lo = -70.0f;
    constexpr float hi = 10.0f;
    const float t = juce::jlimit(0.0f, 1.0f, (level - lo) / (hi - lo));
    return juce::jlimit(0, numElements, static_cast<int>(t * numElements + 0.5f));
}

void SimpleMeter::setLevel(float newLevel)
{
    level = juce::jlimit(-100.0f, 10.0f, newLevel);
    repaint();
}

void SimpleMeter::setNumElements(int newNumEl)
{
    numElements = juce::jmax(1, newNumEl);
    repaint();
}

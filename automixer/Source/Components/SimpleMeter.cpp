/*
  ==============================================================================

    SimpleMeter.cpp
    Modern JUCE port of the legacy vertical level meter component.

  ==============================================================================
*/

#include "SimpleMeter.h"

SimpleMeter::SimpleMeter()
{
    height = 200.0f;
    numEl = 14;
    deltaHigh = height / 100.0f;
    space = height / 100.0f;
    deltaWidth = height / 50.0f;
    ratio = (height / numEl) - space / numEl;
    meterType = "MIC";
}

void SimpleMeter::paint(juce::Graphics& g)
{
    updateBlock();

    g.fillAll(juce::Colours::black);
    g.addTransform(juce::AffineTransform::verticalFlip(static_cast<float>(getHeight())));

    const bool isThreshold = (meterType == "THRESHOLD");

    for (int i = 0; i < block; ++i)
    {
        if (isThreshold)
        {
            g.setColour(juce::Colours::green);
        }
        else
        {
            if (i <= numEl / 4)
                g.setColour(juce::Colours::green);
            else if (i <= numEl / 2)
                g.setColour(juce::Colours::darkgreen);
            else if (i == static_cast<int>(numEl / 1.714f))
                g.setColour(juce::Colours::orange);
            else if (i == static_cast<int>(numEl / 1.5f))
                g.setColour(juce::Colours::darkorange);
            else if (i <= static_cast<int>(numEl / 1.333f))
                g.setColour(juce::Colours::orangered);
            else if (i <= static_cast<int>(numEl / 1.2f))
                g.setColour(juce::Colours::red);
            else if (i == static_cast<int>(numEl / 1.09f))
                g.setColour(juce::Colours::darkred);
        }

        g.fillRect(space,
                   static_cast<float>(i) * ratio + space,
                   static_cast<float>(getWidth()) - deltaWidth,
                   ratio - space);
    }
}

void SimpleMeter::updateBlock()
{
    if (level < -60.0f) block = 0;
    else if (level < -40.0f) block = 1;
    else if (level < -28.0f) block = 2;
    else if (level < -20.0f) block = 3;
    else if (level < -16.0f) block = 4;
    else if (level < -12.0f) block = 5;
    else if (level < -8.0f)  block = 6;
    else if (level < -4.0f)  block = 7;
    else if (level < -2.0f)  block = 8;
    else if (level < 0.0f)   block = 9;
    else if (level < 2.0f)   block = 10;
    else if (level < 4.0f)   block = 11;
    else if (level < 6.0f)   block = 12;
    else if (level < 8.0f)   block = 13;
    else                      block = 14;
}

void SimpleMeter::setLevel(float newLevel)
{
    level = juce::jlimit(-meterSize + 10.0f, 10.0f, newLevel);
    repaint();
}

void SimpleMeter::setNumEl(int newNumEl)
{
    numEl = newNumEl;
    ratio = (height / numEl) - space / numEl;
    repaint();
}

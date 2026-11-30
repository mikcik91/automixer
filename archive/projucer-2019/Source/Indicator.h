/*
  ==============================================================================

    Indicator.h
    Created: 16 Feb 2019 10:30:21am
    Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"

class Indicator : public Component
{
public:
	Indicator()
    {
       threshold = -60.0f;
	   initThreshold = -30.f;
    }
    ~Indicator(){}

    void paint(Graphics& g) override
    {
		if (threshold < initThreshold)
		{
			g.fillAll(Colours::black);
		}
		else
		{
			g.fillAll(Colours::red);
		}
    }

	void setThreshold(float newThreshold)
	{
		threshold = newThreshold;
		repaint();
	}

private:
	float initThreshold;
    float threshold;
};
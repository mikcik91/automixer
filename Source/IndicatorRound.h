/*
  ==============================================================================

    IndicatorRound.h
    Created: 10 Mar 2019 9:01:45pm
    Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"

class IndicatorRound : public Component,
						public Timer
{
public:
	IndicatorRound()
    {
		mute = true;
		startTimerHz(30);
    }
    ~IndicatorRound(){}

    void paint(Graphics& g) override
    {
		if (!mute)
		{
			g.setColour(Colours::green);
		}
		else
		{
			g.setColour(Colours::red);
		}		
		auto lineThickness = 3.0f;
		g.drawEllipse(lineThickness * 0.5f, lineThickness * 0.5f, getWidth() - lineThickness, getHeight() - lineThickness, lineThickness);
		g.fillEllipse(lineThickness * 0.5f, lineThickness * 0.5f, getWidth() - lineThickness, getHeight() - lineThickness);
    }

	void setMute(bool newMute)
	{
		mute = newMute;
	}

	void repaintWithNewMute()
	{
		repaint();
	}

	void timerCallback()
	{
		repaintWithNewMute();
	}

	void mouseDown(const MouseEvent& m)
	{
		getParentComponent()->mouseDown(m);
	}

private:
	bool mute;
};
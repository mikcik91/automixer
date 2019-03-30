/*
  ==============================================================================

	SmallMeter.h
	Created: 24 Mar 2019 12:33:55am
	Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"

//==============================================================================
/*
*/
class SmallMeter : public Component,
					public Timer
{
public:
	SmallMeter();

	~SmallMeter();

	void paint(Graphics& g) override;
	void resized() override;

	float getMeterSize();
	void setMeterSize(float newSize);
	void setLevel(float newLevel);
	float getRatio();

	void setType(String newType);
	void setNumEl(int newNumEl);
	void setCurrentRMS(float newRMS);

	void timerCallback() override;

	void mouseDown(const MouseEvent& m) override;

private:

	float level;
	Label levelLabel;
	float meterSize;
	float height;
	int numEl;
	float deltaHigh;
	float space;
	float deltaWidth;
	float ratio;
	float block;
	String meterType;
	float currentRMS;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SmallMeter)
};

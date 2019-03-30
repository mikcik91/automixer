/*
  ==============================================================================

	SmallMeter.cpp
	Created: 24 Mar 2019 9:20:11am
	Author:  mikol

  ==============================================================================
*/

#include "../JuceLibraryCode/JuceHeader.h"
#include "SmallMeter.h"

//==============================================================================
SmallMeter::SmallMeter()
{
	level = 0.0f;
	meterSize = 70.0f;

	startTimerHz(30);
}

SmallMeter::~SmallMeter()
{
}

void SmallMeter::paint(Graphics& g)
{
	height = (float)getHeight();
	numEl = 14; // height / 10.0f;
	deltaHigh = height / 100.0f;
	space = height / 100.0f;
	deltaWidth = height / 50.0f;
	ratio = ((height) / (numEl)) - space / numEl;

	g.fillAll(Colours::black);

	g.addTransform(AffineTransform::verticalFlip((float)getHeight()));

	//block = (numEl*(meterSize - meterSize/7.f - (-1)*(level)) / meterSize);
	//block = (log2(60 / ((-1)*level)))*numEl / 10;

	Colour	blockColor = juce::Colours::aliceblue;

	if (level < -60.0f) block = 0;
	if (level >= -60.0f && level < -40.0f) block = 1;
	if (level >= -40.0f && level < -28.0f) block = 2;
	if (level >= -28.0f && level < -20.0f) block = 3;
	if (level >= -20.0f && level < -16.0f) block = 4;
	if (level >= -16.0f && level < -12.0f) block = 5;
	if (level >= -12.0f && level < -8.0f) block = 6;
	if (level >= -8.0f && level < -4.0f) block = 7;
	if (level >= -4.0f && level < -2.0f) block = 8;
	if (level >= -2.0f && level < 0.0f) block = 9;
	if (level >= 0.0f && level < 2.0f) block = 10;
	if (level >= 2.0f && level < 4.0f) block = 11;
	if (level >= 4.0f && level < 6.0f) block = 12;
	if (level >= 6.0f && level < 8.0f) block = 13;
	if (level >= 8.0f) block = 14;

	for (int i = 0; i < block; i++)
	{
		if (i <= (int)(numEl / 4))
		{
			g.setColour(blockColor);
		}
		if (i > (int)(numEl / 4) && i <= (int)(numEl / 2))
		{
			g.setColour(blockColor);
		}
		if (i == (int)(numEl / 1.714))
		{
			g.setColour(blockColor);
		}
		if (i == (int)(numEl / 1.5))
		{
			g.setColour(blockColor);
		}
		if (i > (int)(numEl / 1.5) && i <= (int)(numEl / 1.333))
		{
			g.setColour(blockColor);
		}
		if (i > (int)(numEl / 1.333) && i <= (int)(numEl / 1.2))
		{
			g.setColour(blockColor);
		}
		if (i == (int)(numEl / 1.09))
		{
			g.setColour(blockColor);
		}
		g.fillRect(space, i*ratio + space, (float)getWidth() - deltaWidth, ratio - space);
	}
}

void SmallMeter::resized()
{

}


float SmallMeter::getMeterSize()
{
	return meterSize;
}

void SmallMeter::setMeterSize(float newSize)
{
	meterSize = newSize;
}

void SmallMeter::setLevel(float newLevel)
{
	level = jlimit((-1)*meterSize + 10.0f, 10.0f, newLevel);
	repaint();
}

float SmallMeter::getRatio()
{
	return ratio;
}

void SmallMeter::setType(String newType)
{
	meterType = newType;
}

void SmallMeter::setNumEl(int newNumEl)
{
	numEl = newNumEl;
	repaint();
}

void SmallMeter::setCurrentRMS(float newRMS)
{
	float newValue = jlimit((-1)*getMeterSize() + 10.0f, 10.0f, newRMS);
	//ramp(currentRMS, newValue, 0.01);
	currentRMS = newValue;
}

void SmallMeter::mouseDown(const MouseEvent& m)
{
	getParentComponent()->mouseDown(m);
}

void SmallMeter::timerCallback()
{
	setLevel(currentRMS);
	//simpleLinRampMeter(currentRMS, endRMS, 0.1f, smplMtr, levelLabel);
}
/*
  ==============================================================================

    SimpleMeter.h
    Created: 15 Feb 2019 9:58:12pm
    Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"

class SimpleMeter : public Component
	//public Timer
{
public:
    SimpleMeter()
    {
		setType("MIC");
       level = 0.0f;
	   meterSize = 70.0f;
	   height = 200;// (float)getHeight();
	   numEl = 14; // height / 10.0f;
	   deltaHigh = height / 100.0f;
	   space = height / 100.0f;
	   deltaWidth = height / 50.0f;
	   ratio = ((height) / (numEl)) - space / numEl;
    }
    ~SimpleMeter(){}

    void paint(Graphics& g) override
    {
		if (meterType == "MIC")
		{
			g.fillAll(Colours::black);

			g.addTransform(AffineTransform::verticalFlip((float)getHeight()));

			//block = (numEl*(meterSize - meterSize/7.f - (-1)*(level)) / meterSize);
			//block = (log2(60 / ((-1)*level)))*numEl / 10;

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
					g.setColour(Colours::green);
				}
				if (i > (int)(numEl / 4) && i <= (int)(numEl / 2))
				{
					g.setColour(Colours::darkgreen);
				}
				if (i == (int)(numEl / 1.714))
				{
					g.setColour(Colours::orange);
				}
				if (i == (int)(numEl / 1.5))
				{
					g.setColour(Colours::darkorange);
				}
				if (i > (int)(numEl / 1.5) && i <= (int)(numEl / 1.333))
				{
					g.setColour(Colours::orangered);
				}
				if (i > (int)(numEl / 1.333) && i <= (int)(numEl / 1.2))
				{
					g.setColour(Colours::red);
				}
				if (i == (int)(numEl / 1.09))
				{
					g.setColour(Colours::darkred);
				}
				g.fillRect(space, i*ratio + space, (float)getWidth() - deltaWidth, ratio - space);
			}
		}
		else if (meterType == "THRESHOLD")
		{
			g.fillAll(Colours::black);

			g.addTransform(AffineTransform::verticalFlip((float)getHeight()));

			//block = (numEl*(meterSize - meterSize/7.f - (-1)*(level)) / meterSize);
			//block = (log2(60 / ((-1)*level)))*numEl / 10;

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
					g.setColour(Colours::green);
				}
				if (i > (int)(numEl / 4) && i <= (int)(numEl / 2))
				{
					g.setColour(Colours::green);
				}
				if (i == (int)(numEl / 1.714))
				{
					g.setColour(Colours::green);
				}
				if (i == (int)(numEl / 1.5))
				{
					g.setColour(Colours::green);
				}
				if (i > (int)(numEl / 1.5) && i <= (int)(numEl / 1.333))
				{
					g.setColour(Colours::green);
				}
				if (i > (int)(numEl / 1.333) && i <= (int)(numEl / 1.2))
				{
					g.setColour(Colours::green);
				}
				if (i == (int)(numEl / 1.09))
				{
					g.setColour(Colours::green);
				}
				g.fillRect(space, i*ratio + space, (float)getWidth() - deltaWidth, ratio - space);
			}
		}

    }

	//void timerCallback() override
	//{
	//	repaint();
	//};

	float getMeterSize()
	{
		return meterSize;
	}

	void setMeterSize(float newSize)
	{
		meterSize = newSize;
	}

    void setLevel(float newLevel)
    {
		level = jlimit((-1)*meterSize + 10.0f, 10.0f, newLevel);
        repaint();
    }

	float getRatio()
	{
		return ratio;
	}

	void setType(String newType)
	{
		meterType = newType;
	}

	void setNumEl(int newNumEl)
	{
		numEl = newNumEl;
		repaint();
	}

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
};
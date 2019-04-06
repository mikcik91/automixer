/*
  ==============================================================================

    OutputStereoChannel.h
    Created: 1 Mar 2019 9:16:29pm
    Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "SimpleMeter.h"
#include "Indicator.h"
#include "Frame.h"

class OutputStereoChannel : public Component,
						public Timer
{
public:
	OutputStereoChannel(int outChannelsNr);

	~OutputStereoChannel();

	void paint(Graphics& g) override;

	void resized() override;

	void setCurrentRMS(float newRMS, int outChannelNr);

	void setCurrentRMS1(float newRMS);

	void setCurrentRMS2(float newRMS);
	
	void timerCallback();

	void setMute(bool newMute);

	bool getMute() { return mute; }

	void setOutputLabelText1();

	void setOutputLabelText2();

	Slider *getPreFXGainKnob()
	{
		return &preFxGain;
	}

	Slider *getPostFXGainKnob()
	{
		return &postFxGain;
	}

	
private:
	Label levelLabel1;
	Label levelLabel2;

	float currentRMS;
	float currentRMS1;
	float currentRMS2;

	//OwnedArray<SimpleMeter> outMeterArray;
	SimpleMeter outMeterArray[2];
	//SimpleMeter outMeter;

	SimpleMeter smplOutputMtr1;
	SimpleMeter smplOutputMtr2;
	//Indicator ind1;
	//Indicator ind2;
	Label outputNr1;
	Label outputNr2;
	bool mute;
	OwnedArray<Label> meterLabels;
	Label *meterLabel;

	float ratio2L;
	float ratio2R;
	Colour labelColour;

	Label preFxLabel;
	Slider preFxGain;
	Label postFxLabel;
	Slider postFxGain;

	Frame outputFrame;

	int outChannelsNr;
};
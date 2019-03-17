/*
  ==============================================================================

    MicInputChannel.h
    Created: 21 Feb 2019 8:49:28pm
    Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "SimpleMeter.h"
#include "Indicator.h"
#include "Frame.h"
#include "IndicatorRound.h"

class MicInputChannel : public Component,
						public MultiTimer//,
						//public ToggleButton
{
public:
	MicInputChannel();
	~MicInputChannel();

	void paint(Graphics& g) override;
	void resized() override;

	void setCurrentRMS(float newRMS);
	
	void timerCallback(int timerID);

	void setMute(bool newMute);
	bool getMute() { return mute; }

	void setSliderValue(float newValue);

	void setMicLabelText(String text);
	void setMicNameText(String text);

	void setActive(bool activeStatus);
	bool getActiveStatus();

private:
	//static int counter;
	Label micNr;
	TextEditor micName;

	Label levelLabel;
	float currentRMS;
	float endRMS;
	SimpleMeter smplMtr;
	Indicator ind;

	bool mute;
	OwnedArray<Label> meterLabels;
	Label *meterLabel;
	Label *sliderLabel;
	OwnedArray<Label> sliderLabels;
	Slider *attenuationSlider;
	Label muteLabel;
	
	float startSliderValue;
	float endSliderValue;

	float ratio2;
	bool active;

	IndicatorRound indMute;

	Colour labelColour;

	Frame channelFrame;
	ToggleButton muteButton;
	ToggleButton soloButton;
	ToggleButton autoButton;
	ToggleButton manualButton;

	Slider inputMicGainKnob;
};


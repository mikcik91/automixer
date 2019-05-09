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
	Slider *getAttenuationSlider();

	void simpleLinRamp(float &startVal, float &endVal, float step, Slider *slider);
	void simpleLinRampMeter(float &startVal, float &endVal, float step, SimpleMeter &smplMtr1, Label &levelLabel);

	void setMicLabelText(String text);
	void setMicNameText(String text);

	void setActive(bool activeStatus);
	bool getActiveStatus();

	Slider & getInputGainKnob();
	void setMutedCauseOutOfRange(bool newVal);
	bool isMutedCauseOutOfRange();
	float getRMS();

	bool isMuteButtonClicked();
	bool isSoloButtonClicked();
	ToggleButton *getMuteButton();
	ToggleButton *getSoloButton();

	ToggleButton *getAutoButton();
	ToggleButton *getManualButton();

	bool isAutoButtonClicked();
	bool isManualButtonClicked();
	
	void setNewSoloToggleState(bool newToggleState);
	void setNewMuteToggleState(bool newToggleState);

	float getAttenuationDb();
	void setAttenuationDb(float newAttenuation);

	void mouseDown(const MouseEvent&) override;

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
	bool muteCauseOfOutOfRange;

	bool soloToggleState;
	bool muteToggleState;

	float attenuationDb;

	//Slider *newSlider;
};


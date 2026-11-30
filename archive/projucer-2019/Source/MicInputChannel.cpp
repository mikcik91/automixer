/*
  ==============================================================================

	SourceCode.cpp
	Created: 21 Feb 2019 10:42:15pm
	Author:  mikol

  ==============================================================================
*/

#include "MicInputChannel.h"

MicInputChannel::MicInputChannel()
{
	labelColour = juce::Colours::lightgrey;

	addAndMakeVisible(channelFrame);
	addAndMakeVisible(micNr);
	addAndMakeVisible(micName);

	addAndMakeVisible(levelLabel);
	levelLabel.setJustificationType(Justification::centred);
	levelLabel.setColour(Label::textColourId, labelColour);
	addAndMakeVisible(smplMtr);
	addAndMakeVisible(ind);

	ratio2 = smplMtr.getRatio();

	currentRMS = -60.0f;
	endRMS = -60.0f;

	startTimer(0, 1);
	startTimer(1, 80);
	startTimer(2, 1);

	Font font;
	font.setHeight(12);

	for (int i = 0; i < 14; i++)
	{
		meterLabel = new Label;
		meterLabel->setJustificationType(Justification::centred);
		meterLabel->setFont(font);
		meterLabel->setColour(Label::textColourId, labelColour);
		meterLabels.add(meterLabel);

		addAndMakeVisible(meterLabels[i]);
	}

	meterLabels[13]->setText("-60", dontSendNotification);
	meterLabels[12]->setText("-40", dontSendNotification);
	meterLabels[11]->setText("-28", dontSendNotification);
	meterLabels[10]->setText("-20", dontSendNotification);
	meterLabels[9]->setText("-16", dontSendNotification);
	meterLabels[8]->setText("-12", dontSendNotification);
	meterLabels[7]->setText("-8", dontSendNotification);
	meterLabels[6]->setText("-4", dontSendNotification);
	meterLabels[5]->setText("-2", dontSendNotification);
	meterLabels[4]->setText(" 0", dontSendNotification);
	meterLabels[3]->setText(" 2", dontSendNotification);
	meterLabels[2]->setText(" 4", dontSendNotification);
	meterLabels[1]->setText(" 6", dontSendNotification);
	meterLabels[0]->setText(" 8", dontSendNotification);

	attenuationSlider = new Slider;
	attenuationSlider->setSliderStyle(Slider::LinearVertical);
	attenuationSlider->setRange(-18.0, 0.0);
	attenuationSlider->setTextBoxStyle(Slider::NoTextBox, false, 90, 0);
	attenuationSlider->setPopupDisplayEnabled(true, false, this);
	startSliderValue = 0.0f;
	endSliderValue = 0.0f;
	attenuationSlider->setValue(startSliderValue);

	addAndMakeVisible(attenuationSlider);

	////////////////////
	//newSlider = new Slider;
	//newSlider->setSliderStyle(Slider::LinearVertical);
	//newSlider->setRange(-18.0, 0.0);
	//newSlider->setTextBoxStyle(Slider::NoTextBox, false, 90, 0);
	//newSlider->setPopupDisplayEnabled(true, false, this);

	//newSlider->setValue(-4.0f);

	//addAndMakeVisible(newSlider);
	///////////////////////

	for (int i = 0; i < 7; i++)
	{	
		sliderLabel = new Label;
		sliderLabel->setJustificationType(Justification::centred);
		sliderLabel->setFont(font);
		sliderLabel->setColour(juce::Label::textColourId, labelColour);
		sliderLabels.add(sliderLabel);
		addAndMakeVisible(sliderLabels[i]);
		sliderLabels[i]->setText(String(((-1)*i * 3)), dontSendNotification);
	}

	muteLabel.setJustificationType(Justification::centred);
	muteLabel.setFont(font);
	muteLabel.setColour(juce::Label::textColourId, labelColour);
	muteLabel.setText("Mute", dontSendNotification);
	//addAndMakeVisible(muteLabel);

	//setSize(132, 280);

	addAndMakeVisible(indMute);

	//soloButton.onClick = [this] { processor.cabinetSimParam->operator= (cabinetSimButton.getToggleState()); };
	soloButton.setButtonText("S");
	soloButton.setToggleState(false, NotificationType::dontSendNotification);
	addAndMakeVisible(soloButton);
	soloButton.setAlwaysOnTop(true);

	//soloButton.onClick = [this] { processor.cabinetSimParam->operator= (cabinetSimButton.getToggleState()); };
	muteButton.setButtonText("M");
	muteButton.setToggleState(false, NotificationType::dontSendNotification);
	addAndMakeVisible(muteButton);
	muteButton.setAlwaysOnTop(true);

	addAndMakeVisible(inputMicGainKnob);
	//inputMicGainKnob.setLookAndFeel(&lf);
	inputMicGainKnob.setRange(-60.f, 18.f, 0.01f);
	inputMicGainKnob.setValue(0.f);
	inputMicGainKnob.setTextValueSuffix(" dB");
	inputMicGainKnob.setSliderStyle(Slider::Rotary);
	inputMicGainKnob.setTextBoxStyle(Slider::TextBoxAbove, false, 80, 20);
	inputMicGainKnob.setAlwaysOnTop(true);

	//soloButton.onClick = [this] { processor.cabinetSimParam->operator= (cabinetSimButton.getToggleState()); };
	autoButton.setButtonText("A");
	autoButton.setToggleState(true, NotificationType::dontSendNotification);
	addAndMakeVisible(autoButton);
	autoButton.setAlwaysOnTop(true);

	//soloButton.onClick = [this] { processor.cabinetSimParam->operator= (cabinetSimButton.getToggleState()); };
	manualButton.setButtonText("M");
	manualButton.setToggleState(false, NotificationType::dontSendNotification);
	addAndMakeVisible(manualButton);
	manualButton.setAlwaysOnTop(true);

	muteCauseOfOutOfRange = false;

	mute = false;
}

MicInputChannel::~MicInputChannel() 
{
	delete attenuationSlider;
}

void MicInputChannel::paint(Graphics& g)
{
	g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));

	//g.setColour(Colours::lightgrey);
	//g.drawRect((float)getLocalBounds().getX(), (float)getLocalBounds().getY(), (float)getLocalBounds().getWidth(), (float)getLocalBounds().getHeight(), 0.2f);
}

void MicInputChannel::resized()
{
	int x = 10;
	int y = 10;// 130;
	micNr.setBounds(x + 5, y, 100, 20);
	micName.setBounds(x + 5, y + 25, 100, 20);
	inputMicGainKnob.setBounds(x + 15, y + 55, 80, 80);

	soloButton.setBounds(x + 10, y + 135, 40, 20);
	muteButton.setBounds(x + 73, y + 135, 40, 20);

	//muteLabel.setBounds(x, y + 155, 40, 20);
	indMute.setBounds(x + 78, y + 165, 15, 15);

	levelLabel.setBounds(x, y + 165, 40, 20);
	smplMtr.setBounds(x, y + 190, 40, 200);
	smplMtr.setColour(Label::outlineColourId, labelColour);

	for (int i = 0; i < 14; i++) meterLabels[i]->setBounds(x + 38, smplMtr.getY() + i * smplMtr.getHeight() / 14, 30, smplMtr.getHeight() / 14);

	attenuationSlider->setBounds(x + 70, y + 190, 30, 200);

	////
	//newSlider->setBounds(x, y + 190, 40, 200);
	////

	//for (int i = 0; i < 7; i++) sliderLabels[i]->setBounds(x + 88, 192 + 28.57*i/*i*smplMtr.getMeterSize()/6*/, 25, ratio2);	
	for (int i = 0; i < 7; i++)
	{
		sliderLabels[i]->setBounds(x + 88, 
			attenuationSlider->getY() + i * attenuationSlider->getHeight()/7, 
			25, 
			attenuationSlider->getHeight() / 7);
	}

	autoButton.setBounds(x + 10, y + 400, 40, 20);
	manualButton.setBounds(x + 73, y + 400, 40, 20);

	channelFrame.setBounds(getLocalBounds());

	soloToggleState = true;
	muteToggleState = false;
}

void MicInputChannel::setCurrentRMS(float newRMS)
{
	float newValue = jlimit((-1)*smplMtr.getMeterSize() + 10.0f, 10.0f, newRMS);
	//ramp(currentRMS, newValue, 0.01);
	currentRMS = newValue;
}

void MicInputChannel::setSliderValue(float newValue)
{
	endSliderValue = newValue;
}

Slider *MicInputChannel::getAttenuationSlider()
{
	return attenuationSlider;
}

void MicInputChannel::timerCallback(int timerID)
{
	if (timerID == 0)
	{
		ind.setThreshold(currentRMS);
		indMute.setMute(mute);
		//soloButton.setToggleState(soloToggleState, dontSendNotification);
		//muteButton.setToggleState(muteToggleState, dontSendNotification);
		bool manualButtonChecked = manualButton.getToggleState();
		if (!manualButtonChecked)
		{
			attenuationSlider->setValue(endSliderValue);
			//simpleLinRamp(startSliderValue, endSliderValue, 0.1f, attenuationSlider);
		}
	}
	else if (timerID == 1)
	{
		simpleLinRampMeter(currentRMS, endRMS, 0.1f, smplMtr, levelLabel);
	}
	else if (timerID == 2)
	{


	}
}

void MicInputChannel::setMute(bool newMute)
{
	mute = newMute;
}

void MicInputChannel::setMutedCauseOutOfRange(bool newVal)
{
	muteCauseOfOutOfRange = newVal;
}

bool MicInputChannel::isMutedCauseOutOfRange()
{
	return muteCauseOfOutOfRange;
}

void MicInputChannel::setActive(bool activeStatus)
{
	active = activeStatus;
}

float MicInputChannel::getRMS()
{
	return currentRMS;
}

bool MicInputChannel::getActiveStatus()
{
	return active;
}

Slider & MicInputChannel::getInputGainKnob()
{
	return inputMicGainKnob;
}

void MicInputChannel::setMicLabelText(String text)
{
	micNr.setJustificationType(Justification::centred);
	micNr.setText("Channel " + text, dontSendNotification);
	micNr.setColour(Label::textColourId, labelColour);
	micNr.setColour(Label::outlineColourId, Colours::red);
}

void MicInputChannel::setMicNameText(String text)
{
	//micName.setJustificationType(Justification::centred);
	micName.setText("Microphone " + text, dontSendNotification);
	micName.setColour(Label::textColourId, labelColour);
}

bool MicInputChannel::isMuteButtonClicked()
{
	return muteButton.getToggleState();
}

bool MicInputChannel::isSoloButtonClicked()
{
	return soloButton.getToggleState();
}

ToggleButton *MicInputChannel::getMuteButton()
{
	return &muteButton;
}

ToggleButton *MicInputChannel::getSoloButton()
{
	return &soloButton;
}

ToggleButton *MicInputChannel::getAutoButton()
{
	return &autoButton;
}

ToggleButton *MicInputChannel::getManualButton()
{
	return &manualButton;
}

bool MicInputChannel::isAutoButtonClicked()
{
	return autoButton.getToggleState();
}

bool MicInputChannel::isManualButtonClicked()
{
	return manualButton.getToggleState();
}

void MicInputChannel::setNewSoloToggleState(bool newToggleState)
{
	soloToggleState = newToggleState;
}

void MicInputChannel::setNewMuteToggleState(bool newToggleState)
{
	muteToggleState = newToggleState;
}

void MicInputChannel::setAttenuationDb(float newAttenuation)
{
	attenuationDb = newAttenuation;
}

float MicInputChannel::getAttenuationDb()
{
	return attenuationDb;
}

void MicInputChannel::mouseDown(const MouseEvent&)
{
	int yyy;
	//changeColour(juce::Colours::yellow);
}

void MicInputChannel::simpleLinRamp(float &startVal, float &endVal, float step, Slider *slider)
{
	if (endVal == startVal)
	{
		float tmp = endVal;
		startVal = tmp;
		slider->setValue(startVal);
		//attenuationSlider->repaint();
	}
	if (endVal > startVal)
	{
		startVal = startVal + step;
		slider->setValue(startVal);
		//attenuationSlider->repaint();
	}
	if (endVal < startVal)
	{
		startVal = startVal - step;
		slider->setValue(startVal);
		//attenuationSlider->repaint();
	}
}

void MicInputChannel::simpleLinRampMeter(float &startVal, float &endVal, float step, SimpleMeter &smplMtr1, Label &levelLabel)
{
	if (endVal == startVal)
	{
		float tmp = endVal;
		startVal = tmp;
		smplMtr.setLevel(startVal);
		float currRMS = roundf(startVal * 100) / 100;
		if (currRMS == -60.0f) levelLabel.setText(String(currRMS) + ".00", dontSendNotification);
		else levelLabel.setText(String(currRMS), dontSendNotification);
	}
	if (endVal > startVal)
	{
		startVal = startVal + step;
		smplMtr1.setLevel(currentRMS);
		float currRMS = roundf(currentRMS * 100) / 100;
		if (currRMS == -60.0f) levelLabel.setText(String(currRMS) + ".00", dontSendNotification);
		else levelLabel.setText(String(currRMS), dontSendNotification);
	}
	if (endVal < startVal)
	{
		startVal = startVal - step;
		smplMtr1.setLevel(currentRMS);
		float currRMS = roundf(currentRMS * 100) / 100;
		if (currRMS == -60.0f) levelLabel.setText(String(currRMS) + ".00", dontSendNotification);
		else levelLabel.setText(String(currRMS), dontSendNotification);
	}
}
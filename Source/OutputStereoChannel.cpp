/*
  ==============================================================================

    OutputStereoChannel.cpp
    Created: 1 Mar 2019 9:16:29pm
    Author:  mikol

  ==============================================================================
*/

#include "OutputStereoChannel.h"

OutputStereoChannel::OutputStereoChannel()
{
	labelColour = juce::Colours::lightgrey;

	Font font, font2;
	font.setHeight(12);
	font2.setHeight(13);

	addAndMakeVisible(levelLabel1);
	levelLabel1.setJustificationType(Justification::centred);
	levelLabel1.setColour(Label::textColourId, labelColour);

	addAndMakeVisible(levelLabel2);
	levelLabel2.setJustificationType(Justification::centred);
	levelLabel2.setColour(Label::textColourId, labelColour);

	addAndMakeVisible(outputNr1);
	outputNr1.setJustificationType(Justification::centred);
	outputNr1.setFont(font2);
	outputNr1.setColour(Label::outlineColourId, Colours::red);
	outputNr1.setColour(juce::Label::textColourId, labelColour);
	outputNr1.setText("Channel L", dontSendNotification);

	addAndMakeVisible(outputNr2);
	outputNr2.setJustificationType(Justification::centred);
	outputNr2.setFont(font2);
	outputNr2.setColour(Label::outlineColourId, Colours::red);
	outputNr2.setColour(juce::Label::textColourId, labelColour);
	outputNr2.setText("Channel R", dontSendNotification);

	addAndMakeVisible(preFxLabel);
	preFxLabel.setJustificationType(Justification::centred);
	preFxLabel.setFont(font);
	//preFxLabel.setColour(Label::outlineColourId, Colours::red);
	preFxLabel.setColour(juce::Label::textColourId, labelColour);
	preFxLabel.setText("PreFX Gain", dontSendNotification);

	addAndMakeVisible(postFxLabel);
	postFxLabel.setJustificationType(Justification::centred);
	postFxLabel.setFont(font);
	//postFxLabel.setColour(Label::outlineColourId, Colours::red);
	postFxLabel.setColour(juce::Label::textColourId, labelColour);
	postFxLabel.setText("PostFX Gain", dontSendNotification);

	addAndMakeVisible(preFxGain);
	preFxGain.setRange(-60.f, 18.f, 0.01f);
	preFxGain.setValue(0.f);
	preFxGain.setTextValueSuffix(" dB");
	preFxGain.setSliderStyle(Slider::Rotary);
	preFxGain.setTextBoxStyle(Slider::TextBoxAbove, false, 60, 15);
	preFxGain.setAlwaysOnTop(true);

	addAndMakeVisible(postFxGain);
	postFxGain.setRange(-60.f, 18.f, 0.01f);
	postFxGain.setValue(0.f);
	postFxGain.setTextValueSuffix(" dB");
	postFxGain.setSliderStyle(Slider::Rotary);
	postFxGain.setTextBoxStyle(Slider::TextBoxAbove, false, 60, 15);
	postFxGain.setAlwaysOnTop(true);

	addAndMakeVisible(smplOutputMtr1);
	addAndMakeVisible(smplOutputMtr2);

	ratio2L = smplOutputMtr1.getRatio();
	ratio2R = smplOutputMtr1.getRatio();

	currentRMS1 = -60.0f;
	currentRMS2 = -60.0f;

	startTimerHz(30);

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

	for (int i = 0; i < 14; ++i)
	{
		meterLabels[i]->setJustificationType(Justification::centred);
	}

	meterLabels[0]->setText("-60", dontSendNotification);
	meterLabels[1]->setText("-40", dontSendNotification);
	meterLabels[2]->setText("-28", dontSendNotification);
	meterLabels[3]->setText("-20", dontSendNotification);
	meterLabels[4]->setText("-16", dontSendNotification);
	meterLabels[5]->setText("-12", dontSendNotification);
	meterLabels[6]->setText("-8", dontSendNotification);
	meterLabels[7]->setText("-4", dontSendNotification);
	meterLabels[8]->setText("-2", dontSendNotification);
	meterLabels[9]->setText(" 0", dontSendNotification);
	meterLabels[10]->setText(" 2", dontSendNotification);
	meterLabels[11]->setText(" 4", dontSendNotification);
	meterLabels[12]->setText(" 6", dontSendNotification);
	meterLabels[13]->setText(" 8", dontSendNotification);
	   
	setSize(170, 280);

	setMute(false);
	//setOutputLabelText1();
	//setOutputLabelText2();

	outputFrame.setOffset(10);
	addAndMakeVisible(outputFrame);
}

OutputStereoChannel::~OutputStereoChannel()
{
}

void OutputStereoChannel::paint(Graphics& g)
{
	g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));

	g.setColour(Colours::lightgrey);
	g.drawRect((float)getLocalBounds().getX(), (float)getLocalBounds().getY(), (float)getLocalBounds().getWidth(), (float)getLocalBounds().getHeight(), 0.2f);
}

void OutputStereoChannel::resized()
{
	int x = 20;
	int y = 50;
	int compWidth = 47;

	outputNr1.setBounds(15, y-35, 70, 20);
	preFxLabel.setBounds(15, y - 10, 60, 20);
	preFxGain.setBounds(10, y+10, 70, 70);
	levelLabel1.setBounds(x, y + 70, compWidth, 20);
	smplOutputMtr1.setBounds(x+2.5, y + 90, compWidth, 200);

	outputNr2.setBounds(x + 70, y-35, 70, 20);
	postFxLabel.setBounds(x + 80, y - 10, 60, 20);
	postFxGain.setBounds(x + 75, y+10, 70, 70);
	levelLabel2.setBounds(x + 85, y + 70, compWidth, 20);
	smplOutputMtr2.setBounds(x + 87, y + 90, compWidth, 200);

	for (int i = 0; i < 14; i++) meterLabels[i]->setBounds(x + 38, (y + 275/*245*/)-i*ratio2L, 60, ratio2L);

	outputFrame.setBounds(getLocalBounds());
}

void OutputStereoChannel::setCurrentRMS1(float newRMS)
{
	currentRMS1 = jlimit((-1)*smplOutputMtr1.getMeterSize() + 10.0f, 10.0f, newRMS);
	/*
	float newValue = jlimit((-1)*smplOutputMtr1.getMeterSize() + 10.0f, 10.0f, newRMS);
	if (currentRMS1 == newValue)
	{
		currentRMS1 = newValue;
	}
	else
	{
		while (currentRMS1 > newValue)
		{
			currentRMS1 -= 0.001;
		}
		while (currentRMS1 < newValue)
		{
			currentRMS1 += 0.001;
		}
	}
	*/
}

void OutputStereoChannel::setCurrentRMS2(float newRMS)
{
	currentRMS2 = jlimit((-1)*smplOutputMtr2.getMeterSize() + 10.0f, 10.0f, newRMS);
	/*
	float newValue = jlimit((-1)*smplOutputMtr2.getMeterSize() + 10.0f, 10.0f, newRMS);
	if (currentRMS2 == newValue)
	{
		currentRMS2 = newValue;
	}
	else
	{
		while (currentRMS2 > newValue)
		{
			currentRMS2 -= 0.001;
		}
		while (currentRMS2 < newValue)
		{
			currentRMS2 += 0.001;
		}
	}
	*/
}

void OutputStereoChannel::timerCallback()
{
	smplOutputMtr1.setLevel(currentRMS1);
	smplOutputMtr2.setLevel(currentRMS2);
	float currRMS1 = roundf(currentRMS1 * 100) / 100;
	float currRMS2 = roundf(currentRMS2 * 100) / 100;
	if (currRMS1 == -60.0f) levelLabel1.setText(String(currRMS1)+".00", dontSendNotification);
	else levelLabel1.setText(String(currRMS1), dontSendNotification);
	//ind1.setThreshold(currentRMS1);
	if (currRMS2 == -60.0f) levelLabel2.setText(String(currRMS2) + ".00", dontSendNotification);
	else levelLabel2.setText(String(currRMS2), dontSendNotification);
	//ind2.setThreshold(currentRMS2);
}

void OutputStereoChannel::setMute(bool newMute)
{
	mute = newMute;
}

void OutputStereoChannel::setOutputLabelText1()
{
	//outputNr1.setJustificationType(Justification::centred);
	//outputNr1.setText("Output L", dontSendNotification);
	//outputNr1.setColour(Label::textColourId, labelColour);
}

void OutputStereoChannel::setOutputLabelText2()
{
	//outputNr2.setJustificationType(Justification::centred);
	//outputNr2.setText("Output R", dontSendNotification);
	//outputNr2.setColour(Label::textColourId, labelColour);
}

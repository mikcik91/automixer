/*
  ==============================================================================

    ThresholdComponent.cpp
    Created: 10 Mar 2019 9:59:39pm
    Author:  mikol

  ==============================================================================
*/

#include "../JuceLibraryCode/JuceHeader.h"
#include "ThresholdComponent.h"

//==============================================================================
ThresholdComponent::ThresholdComponent()
{
	Font font;
	font.setHeight(14);
	labelColour = juce::Colours::lightgrey;

	thresholdMeter.setType("THRESHOLD");
	addAndMakeVisible(thresholdMeter);
	
	//setCurrentThreshold(-30.00);
	addAndMakeVisible(thresholdValuesLabel);
	thresholdValuesLabel.setText("-30.00 dB", dontSendNotification);
	thresholdValuesLabel.setJustificationType(Justification::centred);
	thresholdValuesLabel.setFont(font);
	thresholdValuesLabel.setColour(Label::textColourId, labelColour);
	//thresholdValuesLabel.setColour(Label::outlineColourId, labelColour);

	addAndMakeVisible(thresholdKnob);
	//thresholdKnob.setLookAndFeel(&lf);
	thresholdKnob.setRange(-60.f, 10.f, 0.01f);
	thresholdKnob.setValue(-30.f);
	thresholdKnob.setTextValueSuffix(" dB");
	thresholdKnob.setSliderStyle(Slider::Rotary);
	thresholdKnob.setTextBoxStyle(Slider::TextBoxAbove, false, 80, 20);
	thresholdKnob.setAlwaysOnTop(true);

	thresholdFrame.setOffset(10);
	addAndMakeVisible(thresholdFrame);

	addAndMakeVisible(thresholdLabel);
	String thresholdLabelText;
	thresholdLabelText << "Threshold\n";
	thresholdLabelText << "Level";
	thresholdLabel.setText(thresholdLabelText, dontSendNotification);
	thresholdLabel.setJustificationType(Justification::centred);
	thresholdLabel.setFont(font);
	thresholdLabel.setColour(Label::outlineColourId, Colours::red);
	thresholdLabel.setColour(Label::textColourId, labelColour);

	addAndMakeVisible(gateKnobLabel);
	String gateLabelText;
	gateLabelText << "Gate\n";
	gateLabelText << "Level";
	gateKnobLabel.setText(gateLabelText, dontSendNotification);
	gateKnobLabel.setJustificationType(Justification::centred);
	gateKnobLabel.setFont(font);
	gateKnobLabel.setColour(Label::textColourId, labelColour);
	gateKnobLabel.setColour(Label::outlineColourId, Colours::red);

	addAndMakeVisible(currentNOMLabel);
	currentNOMLabel.setText("Current NOM", dontSendNotification);
	currentNOMLabel.setJustificationType(Justification::centred);
	currentNOMLabel.setFont(font);
	currentNOMLabel.setColour(Label::textColourId, labelColour);
	//currentNOMLabel.setColour(Label::outlineColourId, labelColour);

	addAndMakeVisible(currentNomText);
	currentNomText.setText("0", dontSendNotification);
	currentNomText.setJustificationType(Justification::centred);
	currentNomText.setFont(font);
	currentNomText.setColour(Label::textColourId, labelColour);
	currentNomText.setColour(Label::outlineColourId, labelColour);

	addAndMakeVisible(maxNOMLabel);
	maxNOMLabel.setText("Max NOM", dontSendNotification);
	maxNOMLabel.setJustificationType(Justification::centred);
	maxNOMLabel.setFont(font);
	maxNOMLabel.setColour(Label::textColourId, labelColour);
	//maxNOMLabel.setColour(Label::outlineColourId, labelColour);

	addAndMakeVisible(currentMaxNomText);
	currentMaxNomText.setText("0", dontSendNotification);
	//currentMaxNomText.setJustificationType(Justification::centred);
	currentMaxNomText.setFont(font);
	currentMaxNomText.setColour(Label::textColourId, labelColour);
	//currentMaxNomText.setColour(Label::outlineColourId, labelColour);

	Font font2;
	font2.setHeight(12);

	for (int i = 0; i < 14; i++)
	{
		meterLabel = new Label;
		meterLabel->setJustificationType(Justification::centred);
		meterLabel->setFont(font2);
		meterLabel->setColour(Label::textColourId, labelColour);
		meterLabels.add(meterLabel);

		addAndMakeVisible(meterLabels[i]);
	}
	/*
	meterLabels[6]->setText("-40", dontSendNotification);
	meterLabels[5]->setText("-20", dontSendNotification);
	meterLabels[4]->setText("-12", dontSendNotification);
	meterLabels[3]->setText("-4", dontSendNotification);
	meterLabels[2]->setText(" 0", dontSendNotification);
	meterLabels[1]->setText(" 4", dontSendNotification);
	meterLabels[0]->setText(" 8", dontSendNotification);
	*/
	meterLabels[13]->setText(" .", dontSendNotification);
	meterLabels[12]->setText("-40", dontSendNotification);
	meterLabels[11]->setText(" .", dontSendNotification);
	meterLabels[10]->setText("-20", dontSendNotification);
	meterLabels[9]->setText(" .", dontSendNotification);
	meterLabels[8]->setText("-12", dontSendNotification);
	meterLabels[7]->setText(" .", dontSendNotification);
	meterLabels[6]->setText("-4", dontSendNotification);
	meterLabels[5]->setText(" .", dontSendNotification);
	meterLabels[4]->setText(" 0", dontSendNotification);
	meterLabels[3]->setText(" .", dontSendNotification);
	meterLabels[2]->setText(" 4", dontSendNotification);
	meterLabels[1]->setText(" .", dontSendNotification);
	meterLabels[0]->setText(" 8", dontSendNotification);

	setCurrentThreshold(-30.00);
	startTimer(50);
	//setSize(300, 400);
	String sss = currentMaxNomText.getText();
	int yyy;
}

ThresholdComponent::~ThresholdComponent()
{
}

void ThresholdComponent::paint (Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (ResizableWindow::backgroundColourId));

	g.setColour(Colours::lightgrey);
	g.drawRect((float)getLocalBounds().getX(), (float)getLocalBounds().getY(), (float)getLocalBounds().getWidth(), (float)getLocalBounds().getHeight(), 0.2f);
}

void ThresholdComponent::resized()
{
	int posXR = 100;
	int posXL = 20;
	
	gateKnobLabel.setBounds(posXL, 15, 70, 35);
	thresholdKnob.setBounds(posXL, 60, 70, 80);
	
	maxNOMLabel.setBounds(posXL, 140, 70, 20);
	currentMaxNomText.setBounds(posXL, 165, 70, 20);

	currentNOMLabel.setBounds(posXL, 195, 70, 20);
	currentNomText.setBounds(posXL, 220, 70, 20);
	
	thresholdLabel.setBounds(posXR, 15, 75, 35);
	thresholdValuesLabel.setBounds(posXR, 60, 75, 20);
	thresholdMeter.setBounds(posXR+10, 80, 40, 200);

	for (int i = 0; i < 14; i++) meterLabels[i]->setBounds(posXR + 50, thresholdMeter.getY() + i * thresholdMeter.getHeight()/14, 30, thresholdMeter.getHeight() / 14);
	
	thresholdFrame.setBounds(getLocalBounds().getX(), getLocalBounds().getY(), getLocalBounds().getWidth(), getLocalBounds().getHeight());
}

Slider & ThresholdComponent::getThresholdSlider()
{
	return thresholdKnob;
}

SimpleMeter &  ThresholdComponent::getThresholdMeter()
{
	return thresholdMeter;
}

void ThresholdComponent::setCurrentThreshold(float newThreshold)
{
	currentThreshold = jlimit((-1)*thresholdMeter.getMeterSize() + 10.0f, 10.0f, newThreshold);
}

void ThresholdComponent::setCurrentNOMLabel(int newNOM)
{
	currNOM = newNOM;
}

TextEditor &ThresholdComponent::getCurrentMaxNOMText()
{
	return currentMaxNomText;
}

void ThresholdComponent::timerCallback()
{
	thresholdMeter.setLevel(currentThreshold);
	float currThrsh = roundf(currentThreshold * 100) / 100;
	if (currentThreshold == -30.f)
	{
		thresholdValuesLabel.setText("-30.00", dontSendNotification);
	}
	else thresholdValuesLabel.setText(String(currThrsh), dontSendNotification);
	currentNomText.setText(String(currNOM), dontSendNotification);
}

/*
  ==============================================================================

    MetersComponent.cpp
    Created: 3 Mar 2019 6:47:15pm
    Author:  mikol

  ==============================================================================
*/

#include "CompressorComponent.h"

//==============================================================================
CompressorComponent::CompressorComponent()
{
	labelColour = juce::Colours::lightgrey;

	Font font;
	font.setHeight(12);
	Font font2;
	font2.setHeight(14);

	compressorFrame.setOffset(10);
	addAndMakeVisible(compressorFrame);
	lineFrame.setOffset(0);
	addAndMakeVisible(lineFrame);

	addAndMakeVisible(fxLabel);
	fxLabel.setJustificationType(Justification::centred);
	fxLabel.setFont(font2);
	fxLabel.setColour(Label::outlineColourId, labelColour);
	fxLabel.setColour(juce::Label::textColourId, labelColour);
	fxLabel.setText("FX", dontSendNotification);

	addAndMakeVisible(comprLabel);
	comprLabel.setJustificationType(Justification::centred);
	comprLabel.setFont(font);
	comprLabel.setColour(Label::outlineColourId, Colours::red);
	comprLabel.setColour(juce::Label::textColourId, labelColour);
	comprLabel.setText("Compressor", dontSendNotification);

	//soloButton.onClick = [this] { processor.cabinetSimParam->operator= (cabinetSimButton.getToggleState()); };
	comprOnOff.setButtonText("O");
	comprOnOff.setToggleState(false, NotificationType::dontSendNotification);
	addAndMakeVisible(comprOnOff);
	comprOnOff.setAlwaysOnTop(true);

	addAndMakeVisible(thresholdLabel);
	thresholdLabel.setJustificationType(Justification::centred);
	thresholdLabel.setFont(font);
	thresholdLabel.setColour(juce::Label::textColourId, labelColour);
	thresholdLabel.setText("Threshold", dontSendNotification);

	addAndMakeVisible(thresholdKnob);
	thresholdKnob.setRange(-60.f, 18.f, 0.01f);
	thresholdKnob.setValue(-30.f);
	thresholdKnob.setTextValueSuffix(" dB");
	thresholdKnob.setSliderStyle(Slider::Rotary);
	thresholdKnob.setTextBoxStyle(Slider::TextBoxAbove, false, 60, 15);
	thresholdKnob.setAlwaysOnTop(true);

	addAndMakeVisible(ratioLabel);
	ratioLabel.setJustificationType(Justification::centred);
	ratioLabel.setFont(font);
	ratioLabel.setColour(juce::Label::textColourId, labelColour);
	ratioLabel.setText("Ratio", dontSendNotification);

	addAndMakeVisible(ratioKnob);
	ratioKnob.setRange(0.f, 1.f, 0.01f);
	ratioKnob.setValue(0.5f);
	ratioKnob.setSliderStyle(Slider::Rotary);
	ratioKnob.setTextBoxStyle(Slider::TextBoxAbove, false, 60, 15);
	ratioKnob.setAlwaysOnTop(true);

	addAndMakeVisible(attackLabel);
	attackLabel.setJustificationType(Justification::centred);
	attackLabel.setFont(font);
	attackLabel.setColour(juce::Label::textColourId, labelColour);
	attackLabel.setText("Attack", dontSendNotification);

	addAndMakeVisible(attackKnob);
	attackKnob.setRange(0.f, 300.f, 1.f);
	attackKnob.setValue(10.f);
	attackKnob.setTextValueSuffix(" ms");
	attackKnob.setSliderStyle(Slider::Rotary);
	attackKnob.setTextBoxStyle(Slider::TextBoxAbove, false, 60, 15);
	attackKnob.setAlwaysOnTop(true);

	addAndMakeVisible(eqLabel);
	eqLabel.setJustificationType(Justification::centred);
	eqLabel.setFont(font);
	eqLabel.setColour(Label::outlineColourId, Colours::red);
	eqLabel.setColour(juce::Label::textColourId, labelColour);
	eqLabel.setText("EQ", dontSendNotification);

	//soloButton.onClick = [this] { processor.cabinetSimParam->operator= (cabinetSimButton.getToggleState()); };
	eqOnOff.setButtonText("O");
	eqOnOff.setToggleState(false, NotificationType::dontSendNotification);
	addAndMakeVisible(eqOnOff);
	eqOnOff.setAlwaysOnTop(true);

	addAndMakeVisible(highFrLabel);
	highFrLabel.setJustificationType(Justification::centred);
	highFrLabel.setFont(font);
	highFrLabel.setColour(juce::Label::textColourId, labelColour);
	highFrLabel.setText("High", dontSendNotification);

	addAndMakeVisible(highFrKnob);
	highFrKnob.setRange(-60.f, 18.f, 0.01f);
	highFrKnob.setValue(0.f);
	highFrKnob.setTextValueSuffix(" dB");
	highFrKnob.setSliderStyle(Slider::Rotary);
	highFrKnob.setTextBoxStyle(Slider::TextBoxAbove, false, 60, 15);
	highFrKnob.setAlwaysOnTop(true);

	addAndMakeVisible(midFrLabel);
	midFrLabel.setJustificationType(Justification::centred);
	midFrLabel.setFont(font);
	midFrLabel.setColour(juce::Label::textColourId, labelColour);
	midFrLabel.setText("Mid", dontSendNotification);

	addAndMakeVisible(midFrKnob);
	midFrKnob.setRange(-60.f, 18.f, 0.01f);
	midFrKnob.setValue(0.f);
	midFrKnob.setTextValueSuffix(" dB");
	midFrKnob.setSliderStyle(Slider::Rotary);
	midFrKnob.setTextBoxStyle(Slider::TextBoxAbove, false, 60, 15);
	midFrKnob.setAlwaysOnTop(true);

	addAndMakeVisible(lowFrLabel);
	lowFrLabel.setJustificationType(Justification::centred);
	lowFrLabel.setFont(font);
	lowFrLabel.setColour(juce::Label::textColourId, labelColour);
	lowFrLabel.setText("Low", dontSendNotification);

	addAndMakeVisible(lowFrKnob);
	lowFrKnob.setRange(-60.f, 18.f, 0.01f);
	lowFrKnob.setValue(0.f);
	lowFrKnob.setTextValueSuffix(" dB");
	lowFrKnob.setSliderStyle(Slider::Rotary);
	lowFrKnob.setTextBoxStyle(Slider::TextBoxAbove, false, 60, 15);
	lowFrKnob.setAlwaysOnTop(true);
}

CompressorComponent::~CompressorComponent()
{
}

//==============================================================================
void CompressorComponent::paint(Graphics& g)
{
	g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));
	g.setColour(Colours::lightgrey);
	g.drawRect((float)getLocalBounds().getX(), (float)getLocalBounds().getY(), (float)getLocalBounds().getWidth(), (float)getLocalBounds().getHeight(), 0.2f);
	//g.setColour(Colours::lightgrey);
	//g.setFont(14.0f);
	//g.drawText("CompressorComponent", getLocalBounds(),	Justification::centred, true);
	g.drawLine(88, 85, 88, 355, 0.2f);
}

void CompressorComponent::resized()
{
	int width = getWidth();
	int heigth = getHeight();
	compressorFrame.setBounds(getLocalBounds().getX(), getLocalBounds().getY(), getLocalBounds().getWidth(), getLocalBounds().getHeight());

	fxLabel.setBounds(15, 15, 145, 20);

	comprLabel.setBounds(90, 45, 70, 20);
	comprOnOff.setBounds(115, 77.5, 70, 20);
	thresholdLabel.setBounds(90, 105, 70, 20);
	thresholdKnob.setBounds(90, 125, 70, 70);
	ratioLabel.setBounds(90, 200, 70, 20);
	ratioKnob.setBounds(90, 220, 70, 70);
	attackLabel.setBounds(90, 290, 70, 20);
	attackKnob.setBounds(90, 310, 70, 70);

	eqLabel.setBounds(15, 45, 70, 20);
	eqOnOff.setBounds(40, 77.5, 70, 20);
	highFrLabel.setBounds(15, 105, 70, 20);
	highFrKnob.setBounds(15, 125, 70, 70);
	midFrLabel.setBounds(15, 200, 70, 20);
	midFrKnob.setBounds(15, 220, 70, 70);
	lowFrLabel.setBounds(15, 290, 70, 20);
	lowFrKnob.setBounds(15, 310, 70, 70);
}


/*
  ==============================================================================

	This file was auto-generated!

	It contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "Frame.h"
//#include "MicInputChannel.h"

class CompressorComponent : public Component
{
public:
	CompressorComponent();
	~CompressorComponent();

	void paint(Graphics&) override;
	void resized() override;

private:

	Colour labelColour;

	Frame compressorFrame;

	Label fxLabel;
	Label comprLabel;
	ToggleButton comprOnOff;
	Label thresholdLabel;
	Slider thresholdKnob;
	Label ratioLabel;
	Slider ratioKnob;
	Label attackLabel;
	Slider attackKnob;

	Frame lineFrame;

	Label eqLabel;
	ToggleButton eqOnOff;
	Label highFrLabel;
	Slider highFrKnob;
	Label midFrLabel;
	Slider midFrKnob;
	Label lowFrLabel;
	Slider lowFrKnob;

	//JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AutomixerPluginAudioProcessorEditor)
};

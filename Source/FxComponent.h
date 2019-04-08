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

class FxComponent : public Component
{
public:
	FxComponent();
	~FxComponent();

	void paint(Graphics&) override;
	void resized() override;

	Slider * getThresholdKnob() { return &thresholdKnob; }
	Slider * getRatioKnob() { return &ratioKnob; }
	Slider * getAttackKnob() { return &attackKnob; }

	Slider * getHighFrKnob() { return &highFrKnob; }
	Slider * getMidFrKnob() { return &midFrKnob; }
	Slider * getLowFrKnob() { return &lowFrKnob; }

	ToggleButton * getComprOnOff() { return &comprOnOff;  }
	ToggleButton * getEqOnOff() { return &eqOnOff; }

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

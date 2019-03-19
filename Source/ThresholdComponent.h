/*
  ==============================================================================

    ThresholdComponent.h
    Created: 10 Mar 2019 9:59:39pm
    Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "SimpleMeter.h"
#include "ThresholdKnob.h"
#include "Frame.h"

//==============================================================================
/*
*/
class ThresholdComponent    : public Component,
							public Timer
{
public:
    ThresholdComponent();
    ~ThresholdComponent();

    void paint (Graphics&) override;
    void resized() override;
	Slider & getThresholdSlider();
	SimpleMeter & getThresholdMeter();
	void setCurrentThreshold(float newThreshold);
	void setCurrentNOMLabel(int newNOM);
	TextEditor &getCurrentMaxNOMText();
	void timerCallback();

private:
	SimpleMeter thresholdMeter;
	Slider thresholdKnob;
	ThresholdKnob lf;
	Frame thresholdFrame;
	float currentThreshold;
	//-----------------------
	Label thresholdLabel;
	Label thresholdValuesLabel;
	Label gateKnobLabel;
	Label currentNOMLabel;
	Label currentNomText;
	Label maxNOMLabel;
	TextEditor currentMaxNomText;

	Colour labelColour;

	OwnedArray<Label> meterLabels;
	Label *meterLabel;

	int currNOM;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ThresholdComponent)
};

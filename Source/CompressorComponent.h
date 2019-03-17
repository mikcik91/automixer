/*
  ==============================================================================

	This file was auto-generated!

	It contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "Frame.h"
#include "MicInputChannel.h"

class CompressorComponent : public Component
{
public:
	CompressorComponent();
	~CompressorComponent();

	void paint(Graphics&) override;
	void resized() override;

private:

	Frame compressorFrame;
	//JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AutomixerPluginAudioProcessorEditor)
};

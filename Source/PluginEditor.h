/*
  ==============================================================================

    This file was auto-generated!

    It contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "PluginProcessor.h"
#include "Frame.h"
#include "ThresholdComponent.h"
#include "CompressorComponent.h"
#include "MicGroupsComponent.h"
#include "MicInChannelsComp.h"

class AutomixerPluginAudioProcessorEditor  : public AudioProcessorEditor,
                                             public Timer
{
public:
    AutomixerPluginAudioProcessorEditor (AutomixerPluginAudioProcessor&);
    ~AutomixerPluginAudioProcessorEditor();

    void paint (Graphics&) override;
    void resized() override;
    
	void timerCallback() override;
	
	MicInChannelsComp &getMicInChannelsComp()
	{
		return micInChannelComp;
	}

	ThresholdComponent &getThresholdComponent()
	{
		return thresholdComponent;
	}

	OutputStereoChannel *getOutputEditorChannel()
	{
		return &outputChannel;
	}

private:

    AutomixerPluginAudioProcessor& processor;
	MicInChannelsComp micInChannelComp;
	ThresholdComponent thresholdComponent;
	Frame secondFrame;
	Frame micGroupsFrame;
	Frame mainFrame;
	Frame waveformFrame;
	OutputStereoChannel outputChannel;
	CompressorComponent compressor;
	MicGroupsComponent micGroupsComp;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AutomixerPluginAudioProcessorEditor)
};

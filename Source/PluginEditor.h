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
#include "FxComponent.h"
#include "MicGroupsComponent.h"
#include "MicInChannelsComp.h"
#include "EmptyComponent.h"

class AutomixerPluginAudioProcessorEditor  : public AudioProcessorEditor,
                                             public Timer//, public ChangeListener
{
public:
    AutomixerPluginAudioProcessorEditor (AutomixerPluginAudioProcessor&);
    ~AutomixerPluginAudioProcessorEditor();

    void paint (Graphics&) override;
    void resized() override;
    
	void timerCallback() override;
	
	OwnedArray<MicInChannelsComp> *getMicInChannelsCompArray()
	{
		return &micInChannelComponents;
	}

	ThresholdComponent &getThresholdComponent()
	{
		return thresholdComponent;
	}

	OutputStereoChannel *getOutputEditorChannel()
	{
		return &outputChannel;
	}

	MicGroupsComponent *getMicGroupsComponent()
	{
		return &micGroupsComp;
	}
	
	FxComponent *getFxComponent()
	{
		return &compressor;
	}

	void showMicInChannelsComp(int newActiveGroupNr);
	void mouseDown(const MouseEvent&);

private:

    AutomixerPluginAudioProcessor& processor;
	MicInChannelsComp *micInChannelComp;
	OwnedArray<MicInChannelsComp> micInChannelComponents;

	ThresholdComponent thresholdComponent;
	Frame secondFrame;
	Frame micGroupsFrame;
	Frame mainFrame;
	Frame waveformFrame;
	OutputStereoChannel outputChannel;
	FxComponent compressor;
	MicGroupsComponent micGroupsComp;

	EmptyComponent emptyComp;
	int groupsNr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AutomixerPluginAudioProcessorEditor)
};
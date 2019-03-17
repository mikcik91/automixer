/*
  ==============================================================================

    This file was auto-generated!

    It contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AutomixerPluginAudioProcessorEditor::AutomixerPluginAudioProcessorEditor (AutomixerPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), 
	processor (p),
	micInChannelComp(p.getNumInputChannels())
{
	setResizable(true, true);
	setSize(1280, 800);

	addAndMakeVisible(mainFrame);
	addAndMakeVisible(outputChannel);
	addAndMakeVisible(thresholdComponent);

	addAndMakeVisible(compressor);
	addAndMakeVisible(micGroupsComp);

	addAndMakeVisible(micInChannelComp);

	startTimer(80);
}

AutomixerPluginAudioProcessorEditor::~AutomixerPluginAudioProcessorEditor()
{

}

//==============================================================================
void AutomixerPluginAudioProcessorEditor::paint (Graphics& g)
{
	g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));
}

void AutomixerPluginAudioProcessorEditor::resized()
{
	mainFrame.setBounds(getLocalBounds());

	micInChannelComp.setBounds(getX()+15, getY()+320, getWidth()-205, getHeight()-340);

	int test = (micInChannelComp.getBounds().getBottomRight().getY()) - (micInChannelComp.getY() + 130);
	outputChannel.setBounds(
		micInChannelComp.getRight(),
		micInChannelComp.getY()+130,
		(getWidth()-15)- micInChannelComp.getRight(),
		test/*340*/);
	int tmp = 0;
	compressor.setBounds(
		outputChannel.getX() + tmp, 
		getY() + 25, 
		outputChannel.getWidth()- tmp,
		getHeight() - outputChannel.getHeight()-45 - tmp);
	thresholdComponent.setBounds(
		getWidth() - 385 + tmp,
		getY() + 25, 
		385 - outputChannel.getWidth()-15,
		getHeight() - micInChannelComp.getHeight() - 45 - tmp);
	micGroupsComp.setBounds(
		micInChannelComp.getX(),
		getY() + 25,
		getWidth() - thresholdComponent.getWidth() - compressor.getWidth()-30,
		thresholdComponent.getHeight());
}

void AutomixerPluginAudioProcessorEditor::timerCallback()
{
	thresholdComponent.setCurrentNOMLabel(processor.getNOM());
}

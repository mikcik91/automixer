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
	//micInChannelComp(p.getNumInputChannels()),
	micGroupsComp(p.getNumInputChannels()/8),
	outputChannel(p.getNumOutputChannels())
{	
	groupsNr = p.getNumInputChannels() / 8;

	addAndMakeVisible(mainFrame);
	addAndMakeVisible(outputChannel);
	addAndMakeVisible(thresholdComponent);

	addAndMakeVisible(compressor);
	addAndMakeVisible(micGroupsComp);

	for (int i = 0; i < groupsNr; i++)
	{
		micInChannelComp = new MicInChannelsComp(groupsNr, i);
		micInChannelComponents.add(micInChannelComp);
		addChildComponent(micInChannelComponents[i]);
		//addAndMakeVisible(micInChannelComponents[i]);
	}

	addChildComponent(emptyComp);
	setResizable(true, true);
	setSize(1280, 800);
	startTimer(80);
}

AutomixerPluginAudioProcessorEditor::~AutomixerPluginAudioProcessorEditor()
{

}

//==============================================================================
void AutomixerPluginAudioProcessorEditor::paint (Graphics& g)
{
	g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));
	//g.fillAll(Colours::black);
}

void AutomixerPluginAudioProcessorEditor::resized()
{
	mainFrame.setBounds(getLocalBounds());

	emptyComp.setBounds(getX() + 15, getY() + 320, getWidth() - 205, getHeight() - 340);
	for (int i = 0; i < groupsNr; i++)
	{
		micInChannelComponents[i]->setBounds(getX() + 15, getY() + 320, getWidth() - 205, getHeight() - 340);
	}

	int test = 360; // (micInChannelComponents[0]->getBounds().getBottomRight().getY()) - (micInChannelComponents[0]->getY() + 130 /*130*/);

	outputChannel.setBounds(
		micInChannelComponents[0]->getRight(),
		micInChannelComponents[0]->getY()+100/*130*/,
		(getWidth()-15)- micInChannelComponents[0]->getRight(),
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
		getHeight() - micInChannelComponents[0]->getHeight() - 45 - tmp);
	micGroupsComp.setBounds(
		micInChannelComp->getX(),
		getY() + 25,
		getWidth() - thresholdComponent.getWidth() - compressor.getWidth()-30,
		thresholdComponent.getHeight());
}

void AutomixerPluginAudioProcessorEditor::timerCallback()
{
	thresholdComponent.setCurrentNOMLabel(processor.getNOM());
	//***********************************
	showMicInChannelsComp(micGroupsComp.getActiveGroup());
	//***********************************
}

void AutomixerPluginAudioProcessorEditor::mouseDown(const MouseEvent&)
{

}

void AutomixerPluginAudioProcessorEditor::showMicInChannelsComp(int newActiveGroupNr)
{
	static int lastActiveGroup = 0;
	if (newActiveGroupNr == -1)
	{
		micInChannelComponents[lastActiveGroup]->setVisible(false);
		emptyComp.setVisible(true);
	}
	else
	{
		if (newActiveGroupNr != lastActiveGroup)
		{
			micInChannelComponents[lastActiveGroup]->setVisible(false);
			lastActiveGroup = newActiveGroupNr;
		}
		micInChannelComponents[newActiveGroupNr]->setLabelText(String(newActiveGroupNr));
		micInChannelComponents[newActiveGroupNr]->setVisible(true);
		emptyComp.setVisible(false);
	}
}
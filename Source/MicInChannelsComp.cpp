/*
  ==============================================================================

    MicInChannelsComp.cpp
    Created: 17 Mar 2019 9:54:41am
    Author:  mikol

  ==============================================================================
*/

#include "../JuceLibraryCode/JuceHeader.h"
#include "MicInChannelsComp.h"

//==============================================================================
MicInChannelsComp::MicInChannelsComp(int newMicNr)
{
	micNr = newMicNr;
	for (int i = 0; i < micNr; i++)
	{
		micChannelElement = new MicInputChannel;
		micEditorArray.add(micChannelElement);
		addAndMakeVisible(micEditorArray[i]);
		micEditorArray[i]->setMicLabelText(String(i+1));
		micEditorArray[i]->setMicNameText(String(i + 1));
	}
}

MicInChannelsComp::~MicInChannelsComp()
{
}

void MicInChannelsComp::paint (Graphics& g)
{
	g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));
	g.setColour(Colours::lightgrey);
	g.drawRect((float)getLocalBounds().getX(), (float)getLocalBounds().getY(), (float)getLocalBounds().getWidth(), (float)getLocalBounds().getHeight(), 0.2f);
}

void MicInChannelsComp::resized()
{
	for (int i = 0; i < micNr; i++)
	{
		micEditorArray[i]->setBounds(10 + i*132, 10, 130, getLocalBounds().getHeight()-20);
	}
}

void MicInChannelsComp::setMicNr(int newMicNr)
{
	micNr = newMicNr;
}
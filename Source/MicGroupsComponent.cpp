/*
  ==============================================================================

	MicGroupsComponent.cpp
	Created: 16 Mar 2019 12:38:38am
	Author:  mikol

  ==============================================================================
*/

#include "../JuceLibraryCode/JuceHeader.h"
#include "MicGroupsComponent.h"

//==============================================================================
MicGroupsComponent::MicGroupsComponent(int newGroupNr)
{
	groupNr = newGroupNr;
	int meterNumber = 8;
	for (int i = 0; i < groupNr; i++)
	{
		micGroup = new MicGroup(meterNumber);
		groupEditorArray.add(micGroup);
		addAndMakeVisible(groupEditorArray[i]);
		groupEditorArray[i]->setGroupNameText(String(i + 1));
		groupEditorArray[i]->setGroupNr(i);
		groupEditorArray[i]->addChangeListener(this);
	}

	groupBackgroundColour = getLookAndFeel().findColour(ResizableWindow::backgroundColourId);
	activeGroupNr = -1;
	startTimerHz(30);
}

MicGroupsComponent::~MicGroupsComponent()
{
}

void MicGroupsComponent::paint(Graphics& g)
{
	g.fillAll(groupBackgroundColour);

	g.setColour(Colours::lightgrey);
	g.drawRect((float)getLocalBounds().getX(), (float)getLocalBounds().getY(), (float)getLocalBounds().getWidth(), (float)getLocalBounds().getHeight(), 0.2f);
}

void MicGroupsComponent::resized()
{
	//micGroupsFrame.setBounds(getLocalBounds().getX(), getLocalBounds().getY(), getLocalBounds().getWidth(), getLocalBounds().getHeight());
	for (int i = 0; i < groupNr; i++)
	{
		if (i < 4)
		{
			groupEditorArray[i]->setBounds(10 + i * 216, 10, 211, 135);
		}
		else
		{
			groupEditorArray[i]->setBounds(10 + (i - 4) * 216, 150, 211, 135);
		}
	}
}

void MicGroupsComponent::mouseDown(const MouseEvent&)
{
	/*
	int lastCheckedComp;

	for (int i = 0; i < 8; i++)
	{
		lastCheckedComp = groupEditorArray[i]->getLastChecked();
		if (i != lastCheckedComp)
		{
			groupEditorArray[i]->setActiveGroup(false);
		}
	}
	*/
}

void MicGroupsComponent::timerCallback()
{
	/*/
	int lastCheckedComp;
	
	for (int i = 0; i < groupNr; i++)
	{
		lastCheckedComp = groupEditorArray[i]->getLastChecked();
		if (i != lastCheckedComp && lastCheckedComp != -1)
		{
			groupEditorArray[i]->setActiveGroup(false);
			groupEditorArray[i]->setClickCounter(0);
		}
	}
	activeGroupNr = lastCheckedComp;
	*/
}

int MicGroupsComponent::getActiveGroup()
{
	return activeGroupNr;
}

void MicGroupsComponent::changeListenerCallback(ChangeBroadcaster *source)
{
	int lastCheckedComp;

	for (int i = 0; i < groupNr; i++)
	{
		lastCheckedComp = groupEditorArray[i]->getLastChecked();
		if (i != lastCheckedComp && lastCheckedComp != -1)
		{
			groupEditorArray[i]->setActiveGroup(false);
			groupEditorArray[i]->setClickCounter(0);
		}
	}
	activeGroupNr = lastCheckedComp;
}
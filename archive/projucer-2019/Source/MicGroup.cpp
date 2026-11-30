/*
  ==============================================================================

	MicGroup.cpp
	Created: 23 Mar 2019 9:37:50pm
	Author:  mikol

  ==============================================================================
*/

#include "../JuceLibraryCode/JuceHeader.h"
#include "MicGroup.h"

int MicGroup::lastChecked = -1;

//==============================================================================
MicGroup::MicGroup(int newMeterNr)
{
	labelColour = juce::Colours::lightgrey;
	addAndMakeVisible(groupName);
	addAndMakeVisible(micGroupFrame);
	Font font;
	font.setHeight(12);
	micGroupFrame.setInterceptsMouseClicks(false, false);
	//addMouseListener(&micGroupFrame, false);

	meterNr = newMeterNr;
	for (int i = 0; i < meterNr; i++)
	{
		smallMeter = new SmallMeter;
		smallMeterEditorArray.add(smallMeter);
		addAndMakeVisible(smallMeterEditorArray[i]);
		smallMeterEditorArray[i]->setInterceptsMouseClicks(false, false);
		//addMouseListener(smallMeterEditorArray[i], false);

		smallInd = new IndicatorRound;
		smallIndArray.add(smallInd);
		addAndMakeVisible(smallIndArray[i]);
		smallIndArray[i]->setInterceptsMouseClicks(false, false);
		//addMouseListener(smallIndArray[i], false);

		micLabel = new Label;
		micLabel->setJustificationType(Justification::centred);
		micLabel->setFont(font);
		micLabel->setColour(juce::Label::textColourId, labelColour);
		micLabels.add(micLabel);
		micLabels[i]->setText(String(i +/*getGroupNr()*/2 * 8), dontSendNotification);
		addAndMakeVisible(micLabels[i]);
		micLabels[i]->setInterceptsMouseClicks(false, false);
	}
	clickCounter = 0;
	groupBackgroundColour = getLookAndFeel().findColour(ResizableWindow::backgroundColourId);

	activeGroup = false;
	lastChecked = -1;
	counter = 0;
}

MicGroup::~MicGroup()
{
}

void MicGroup::paint(Graphics& g)
{
	//g.fillAll (groupBackgroundColour);
	g.setColour(groupBackgroundColour);
	g.fillRoundedRectangle(micGroupFrame.getRoundedRectangleFrame(), micGroupFrame.getRoundedRectangleCornerSize());
	Font font;
	font.setHeight(12);
	for (int i = 0; i < meterNr; i++)
	{
		micLabels[i]->setText(String(i + 1 + getGroupNr() * 8), dontSendNotification);
	}
}

void MicGroup::resized()
{
	groupName.setBounds(10, 5, getWidth() - 20, 20);
	for (int i = 0; i < meterNr; i++)
	{
		smallIndArray[i]->setBounds(17 + i * 24, 30, 10, 10);
		smallMeterEditorArray[i]->setBounds(10 + i * 24, 43, 23, 72/*87*/);
		micLabels[i]->setBounds(11 + i * 24, 113, 20, 20);
	}
	micGroupFrame.setBounds(getLocalBounds());
}

void MicGroup::setGroupNameText(String text)
{
	groupName.setText("Group " + text, dontSendNotification);
	groupName.setColour(Label::textColourId, labelColour);
}

void MicGroup::setGroupNr(int newGroupNr)
{
	groupNr = newGroupNr;
}

int MicGroup::getGroupNr()
{
	return groupNr;
}

void MicGroup::setLastChecked(int newLastChecked)
{
	lastChecked = newLastChecked;
}

int MicGroup::getLastChecked()
{
	return lastChecked;
}

void MicGroup::setClickCounter(int newClickCounter)
{
	clickCounter = newClickCounter;
}

void MicGroup::setActiveGroup(bool newActiveGroup)
{
	activeGroup = newActiveGroup;
	if (!activeGroup)
	{
		changeColour(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));
		//setLastChecked(-1);
	}
	else
	{
		changeColour(juce::Colours::darkkhaki);
		setLastChecked(getGroupNr());
	}
}

bool MicGroup::isActiveGroup()
{
	return activeGroup;
}

void MicGroup::changeColour(Colour newGroupBackgroundColour)
{
	groupBackgroundColour = newGroupBackgroundColour;
	repaint();
}

void MicGroup::mouseDown(const MouseEvent&)
{
	sendChangeMessage();
	
	clickCounter++;
	if (clickCounter == 1)
	{
		setActiveGroup(true);
	}
	if (clickCounter == 2)
	{
		setActiveGroup(false);
		setLastChecked(-1);
		clickCounter = 0;
	}
	
}

void MicGroup::setInternalChange(bool newInternalChange)
{
	internalChange = newInternalChange;
}
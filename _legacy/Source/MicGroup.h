/*
  ==============================================================================

	MicGroup.h
	Created: 23 Mar 2019 9:37:50pm
	Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "SimpleMeter.h"
#include "SmallMeter.h"
#include "Frame.h"
#include "IndicatorRound.h"

//==============================================================================
/*
*/
class MicGroup : public Component, public ChangeBroadcaster
{
public:
	MicGroup(int newMeterNr);
	~MicGroup();

	void paint(Graphics&) override;
	void resized() override;

	void setGroupNameText(String text);
	void setGroupNr(int groupNr);
	int getGroupNr();

	OwnedArray<SmallMeter> *getSmallMeterEditorArray()
	{
		return &smallMeterEditorArray;
	}

	OwnedArray<IndicatorRound> *getSmallIndArray()
	{
		return &smallIndArray;
	}

	void setActiveGroup(bool newActiveGroup);
	bool isActiveGroup();

	void changeColour(Colour newGroupBackgroundColour);
	void mouseDown(const MouseEvent&) override;

	void setLastChecked(int newLastChecked);
	int getLastChecked();
	void setClickCounter(int newClickCounter);

	void setInternalChange(bool newInternalChange);

private:

	TextEditor groupName;
	Colour labelColour;
	SmallMeter *smallMeter;
	OwnedArray<SmallMeter> smallMeterEditorArray;
	IndicatorRound *smallInd;
	OwnedArray<IndicatorRound> smallIndArray;
	Label *micLabel;
	OwnedArray<Label> micLabels;
	int meterNr;
	int groupNr;
	Colour groupBackgroundColour;
	Frame micGroupFrame;
	int clickCounter;
	bool activeGroup;

	static int lastChecked;
	int counter;
	bool internalChange;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MicGroup)
};
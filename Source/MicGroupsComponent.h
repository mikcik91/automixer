/*
  ==============================================================================

	MicGroupsComponent.h
	Created: 16 Mar 2019 12:38:38am
	Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "Frame.h"
#include "MicGroup.h"

//==============================================================================
/*
*/
class MicGroupsComponent : public Component,
	public Timer,
	public ChangeListener
{
public:
	MicGroupsComponent(int groupNr);
	~MicGroupsComponent();

	void paint(Graphics&) override;
	void resized() override;



	OwnedArray<MicGroup> *getGroupEditorChannel()
	{
		return &groupEditorArray;
	}

	void mouseDown(const MouseEvent&) override;

	void timerCallback() override;

	int getActiveGroup();

	void MicGroupsComponent::changeListenerCallback(ChangeBroadcaster *source);

private:
	Frame micGroupsFrame;
	MicGroup *micGroup;
	OwnedArray<MicGroup> groupEditorArray;
	int groupNr;
	Colour groupBackgroundColour;

	int groupsCounter;

	int activeGroupNr;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MicGroupsComponent)
};
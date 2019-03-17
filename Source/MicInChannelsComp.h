/*
  ==============================================================================

    MicInChannelsComp.h
    Created: 17 Mar 2019 9:54:41am
    Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "MicInputChannel.h"

//==============================================================================
/*
*/
class MicInChannelsComp    : public Component
{
public:
    MicInChannelsComp(int newMicNr);
    ~MicInChannelsComp();

    void paint (Graphics&) override;
    void resized() override;

	OwnedArray<MicInputChannel> *getMicEditorChannel()
	{
		return &micEditorArray;
	}

	void setMicNr(int newMicNr);

private:

	int micNr;

	OwnedArray<MicInputChannel> micEditorArray;
	MicInputChannel *micChannelElement;

    //JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MicInChannelsComp)
};

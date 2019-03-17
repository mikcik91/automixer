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

//==============================================================================
/*
*/
class MicGroupsComponent    : public Component
{
public:
    MicGroupsComponent();
    ~MicGroupsComponent();

    void paint (Graphics&) override;
    void resized() override;

private:
	Frame micGroupsFrame;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MicGroupsComponent)
};

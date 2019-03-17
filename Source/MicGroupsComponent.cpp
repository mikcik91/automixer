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
MicGroupsComponent::MicGroupsComponent()
{
    // In your constructor, you should add any child components, and
    // initialise any special settings that your component needs.
	micGroupsFrame.setOffset(10);
	addAndMakeVisible(micGroupsFrame);
}

MicGroupsComponent::~MicGroupsComponent()
{
}

void MicGroupsComponent::paint (Graphics& g)
{
    /* This demo code just fills the component's background and
       draws some placeholder text to get you started.

       You should replace everything in this method with your own
       drawing code..
    */

    g.fillAll (getLookAndFeel().findColour (ResizableWindow::backgroundColourId));   // clear the background

    g.setColour (Colours::lightgrey);
	g.drawRect((float)getLocalBounds().getX(), (float)getLocalBounds().getY(), (float)getLocalBounds().getWidth(), (float)getLocalBounds().getHeight(), 0.2f);

    g.setColour (Colours::lightgrey);
    g.setFont (14.0f);
    g.drawText ("MicGroupsComponent", getLocalBounds(),
              Justification::centred, true);   // draw some placeholder text
}

void MicGroupsComponent::resized()
{
    // This method is where you should set the bounds of any child
    // components that your component contains..
	micGroupsFrame.setBounds(getLocalBounds().getX(), getLocalBounds().getY(), getLocalBounds().getWidth(), getLocalBounds().getHeight());
}

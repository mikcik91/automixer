/*
  ==============================================================================

    MetersComponent.cpp
    Created: 3 Mar 2019 6:47:15pm
    Author:  mikol

  ==============================================================================
*/

#include "CompressorComponent.h"

//==============================================================================
CompressorComponent::CompressorComponent()
{
	compressorFrame.setOffset(10);
	addAndMakeVisible(compressorFrame);
}

CompressorComponent::~CompressorComponent()
{
}

//==============================================================================
void CompressorComponent::paint(Graphics& g)
{
	g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));
	g.setColour(Colours::lightgrey);
	g.drawRect((float)getLocalBounds().getX(), (float)getLocalBounds().getY(), (float)getLocalBounds().getWidth(), (float)getLocalBounds().getHeight(), 0.2f);
	g.setColour(Colours::lightgrey);
	g.setFont(14.0f);
	g.drawText("CompressorComponent", getLocalBounds(),	Justification::centred, true);
}

void CompressorComponent::resized()
{
	compressorFrame.setBounds(getLocalBounds().getX(), getLocalBounds().getY(), getLocalBounds().getWidth(), getLocalBounds().getHeight());
}


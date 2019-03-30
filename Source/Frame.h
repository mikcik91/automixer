/*
  ==============================================================================

    Frame.h
    Created: 3 Mar 2019 7:32:22pm
    Author:  mikol

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"

class Frame : public Component
{
public:
	Frame()
	{
		offset = 0;
		cornerSize = 10;
	}
	~Frame(){}

	void paint(Graphics& g) override
	{
		x = getX() + offset;// +5;
		y = getY() + offset;// +5;
		w = getWidth() - 2*offset;// -10;
		h = getHeight() -2*offset;// -10;

		rec.setBounds(x, y, w, h);

		float lineThickness = 0.2f;
		g.setColour(Colours::lightgrey);
		
		g.drawRoundedRectangle(rec, cornerSize, lineThickness);
	}

	void mouseDown(const MouseEvent& m) override
	{
		getParentComponent()->mouseDown(m);
	}

	void setOffset(int newOffset)
	{
		offset = newOffset;
	}

	Rectangle<float> getRoundedRectangleFrame()
	{
		return rec;
	}

	float getRoundedRectangleCornerSize()
	{
		return cornerSize;
	}
	/*
	void resized() override
	{

	}
	*/
private:
	Label *frameLabel;
	Rectangle<float> rec;
	int x, y, w, h;
	int offset;
	float cornerSize;
};
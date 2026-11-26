/*
  ==============================================================================

    IIRFilter.h
    Created: 6 Apr 2019 9:59:21pm
    Author:  mikol

  ==============================================================================
*/

#pragma once

//#include "../Assets/DemoUtilities.h"
//#include "../Assets/DSPDemos_Common.h"
#include "../JuceLibraryCode/JuceHeader.h"

using namespace dsp;

//==============================================================================
class IIRFilterEQ
{
public:
	IIRFilterEQ(float newSampleRate, float newCutOff, float newQParam, int newTypeParam)
	{
		sampleRate = newSampleRate;
		cutoffParam = newCutOff;
		qParam = newQParam;
		typeParam = newTypeParam;
		
		switch (typeParam)
		{
		case 1:     *iir.state = *IIR::Coefficients<float>::makeLowPass(sampleRate, cutoffParam, qParam); break;
		case 2:     *iir.state = *IIR::Coefficients<float>::makeHighPass(sampleRate, cutoffParam, qParam); break;
		case 3:     *iir.state = *IIR::Coefficients<float>::makeBandPass(sampleRate, cutoffParam, qParam); break;
		default:    break;
		}

		//iir.state = IIR::Coefficients<float>::makeLowPass(sampleRate, 440.0);
	}

	~IIRFilterEQ(){}

	void process(const ProcessContextReplacing<float>& context)
	{
		iir.process(context);
	}

	void reset()
	{
		iir.reset();
	}

	void updateParameters()
	{
		if (sampleRate != 0.0)
		{
			auto cutoff = cutoffParam;
			auto qVal = qParam;

			switch (typeParam)
			{
			case 1:     *iir.state = *IIR::Coefficients<float>::makeLowPass(sampleRate, cutoff, qVal); break;
			case 2:     *iir.state = *IIR::Coefficients<float>::makeHighPass(sampleRate, cutoff, qVal); break;
			case 3:     *iir.state = *IIR::Coefficients<float>::makeBandPass(sampleRate, cutoff, qVal); break;
			default:    break;
			}
		}
	}

	//==============================================================================
	ProcessorDuplicator<IIR::Filter<float>, IIR::Coefficients<float>> iir;

	//ChoiceParameter typeParam{ { "Low-pass", "High-pass", "Band-pass" }, 1, "Type" };
	//SliderParameter cutoffParam{ { 20.0, 20000.0 }, 0.5, 440.0f, "Cutoff", "Hz" };
	//SliderParameter qParam{ { 0.3, 20.0 }, 0.5, 1.0 / std::sqrt(2.0), "Q" };

	//std::vector<DSPDemoParameterBase*> parameters{ &typeParam, &cutoffParam, &qParam };

private:
	double sampleRate;
	float cutoffParam;
	float qParam;
	int typeParam;
};
//
//struct IIRFilterDemo : public Component
//{
//	IIRFilterDemo()
//	{
//		addAndMakeVisible(fileReaderComponent);
//		setSize(750, 500);
//	}
//
//	void resized() override
//	{
//		fileReaderComponent.setBounds(getLocalBounds());
//	}
//
//	AudioFileReaderComponent<IIRFilterDemoDSP> fileReaderComponent;
//};
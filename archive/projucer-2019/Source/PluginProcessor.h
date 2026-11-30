/*
  ==============================================================================

    This file was auto-generated!

    It contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "MicInputChannel.h"
#include "OutputStereoChannel.h"
#include "SmallMeter.h"

//==============================================================================
/**
*/
class AutomixerPluginAudioProcessor  : public AudioProcessor
{
public:
    //==============================================================================
	AutomixerPluginAudioProcessor();

    ~AutomixerPluginAudioProcessor();

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   //#ifndef JucePlugin_PreferredChannelConfigurations
   // bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   //#endif

    void processBlock (AudioBuffer<float>&, MidiBuffer&) override;

    //==============================================================================
    AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const String getProgramName (int index) override;
    void changeProgramName (int index, const String& newName) override;

    //==============================================================================
    void getStateInformation (MemoryBlock& destData) override;
	void setStateInformation(const void* data, int sizeInBytes) override;
	int getNOM();

	int indexOfMinElOfArray(float *rmsArr, int newSize)
	{
		std::cout << "size: " << newSize << "\n";
		float min = rmsArr[0];
		int minIndex = 0;
		for (int index = 0; index < newSize; index++)
		{
			if (rmsArr[index] != -100.f)
			{
				if (rmsArr[index] < min)
				{
					min = rmsArr[index];
					minIndex = index;
				}
			}
		}
		return minIndex;
	}

	void dynamicProcess(AudioBuffer<float> *buffer, int buffsize, int channelOut);
	void eqProcess(AudioBuffer<float> *buffer, int buffsize, int channelOut);

private:
    //==============================================================================
	AudioIODevice * device;
	AudioDeviceManager deviceManager;

	float outputGain;
	float highestRMS;
	float rmsValueDbMic;
	float rmsValueDbOut;
	int NOM;
	float *prevIterRms;

	int sampleRate;

	OwnedArray<float> currRmsValues;

	int inputMicChannelsNumber;
	int outputMicChannelsNumber;

	AudioBuffer<float> inBuffer;
	AudioBuffer<float> outBuffer;

	IIRFilter *lowPassFilter;
	IIRFilter *bandPassFilter;
	IIRFilter *highPassFilter;

	int bufferSize;
	
	static BusesProperties getBusesProperties()
	{
		BusesProperties buses;
		buses.addBus(false, "Output", AudioChannelSet::stereo());

		for (int i = 0; i < 64; ++i)
			buses.addBus(true, "Input #" + String(i + 1), AudioChannelSet::mono());

		return buses;
	}
	
	bool isBusesLayoutSupported(const BusesLayout& layouts) const override
	{
		return (layouts.getMainInputChannels() == 64  && layouts.getMainOutputChannels() == 2);
	}
	
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AutomixerPluginAudioProcessor)
};
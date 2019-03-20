/*
  ==============================================================================

	This file was auto-generated!

	It contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AutomixerPluginAudioProcessor::AutomixerPluginAudioProcessor() :
	AudioProcessor(getBusesProperties())
{
	inputMicChannelsNumber = 8;
	outputMicChannelsNumber = 2;

	deviceManager.initialise(inputMicChannelsNumber, outputMicChannelsNumber, 0, true, String::empty, 0);

	device = deviceManager.getCurrentAudioDevice();
	activeInputChannels = device->getActiveInputChannels();
	activeOutputChannels = device->getActiveOutputChannels();

	maxInputChannels = activeInputChannels.getHighestBit() + 1;
	maxOutputChannels = activeOutputChannels.getHighestBit() + 1;

	highestRMS = -60.0f;
	outputGain = 0.0f;
	rmsValueDbMic = 0.0f;
	rmsValueDbOut = 0.0f;

	bufferSize = 1024;

	inBuffer.setSize(inputMicChannelsNumber, bufferSize);
	outBuffer.setSize(outputMicChannelsNumber, bufferSize);
}

AutomixerPluginAudioProcessor::~AutomixerPluginAudioProcessor()
{
}

//==============================================================================
const String AutomixerPluginAudioProcessor::getName() const
{
	return JucePlugin_Name;
}

bool AutomixerPluginAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
	return true;
#else
	return false;
#endif
}

bool AutomixerPluginAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
	return true;
#else
	return false;
#endif
}

bool AutomixerPluginAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
	return true;
#else
	return false;
#endif
}

double AutomixerPluginAudioProcessor::getTailLengthSeconds() const
{
	return 0.0;
}

int AutomixerPluginAudioProcessor::getNumPrograms()
{
	return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
				// so this should be at least 1, even if you're not really implementing programs.
}

int AutomixerPluginAudioProcessor::getCurrentProgram()
{
	return 0;
}

void AutomixerPluginAudioProcessor::setCurrentProgram(int index)
{
}

const String AutomixerPluginAudioProcessor::getProgramName(int index)
{
	return {};
}

void AutomixerPluginAudioProcessor::changeProgramName(int index, const String& newName)
{
}

//==============================================================================
void AutomixerPluginAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
	// Use this method as the place to do any pre-playback
	// initialisation that you need..
}

void AutomixerPluginAudioProcessor::releaseResources()
{
	// When playback stops, you can use this as an opportunity to free up any
	// spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool AutomixerPluginAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
#if JucePlugin_IsMidiEffect
	ignoreUnused(layouts);
	return true;
#else
	// This is the place where you check if the layout is supported.
	// In this template code we only support mono or stereo.
	if (layouts.getMainOutputChannelSet() != AudioChannelSet::mono()
		&& layouts.getMainOutputChannelSet() != AudioChannelSet::stereo())
		return false;

	// This checks if the input layout matches the output layout
#if ! JucePlugin_IsSynth
	if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
		return false;
#endif

	return true;
#endif
}
#endif

void AutomixerPluginAudioProcessor::processBlock(AudioBuffer<float>& buffer, MidiBuffer& midiMessages)
{
	auto *editor = dynamic_cast<AutomixerPluginAudioProcessorEditor*>(getActiveEditor());
	NOM = inputMicChannelsNumber;
	int trueNOM = 0;
	int counter = 0;
	float tempValueDbMic = 0.f;
	float rmsArr[8];
	int minRMSIndex = 100;
	float currRMS = 0;
	float prevRMS = 0;
	float min;

	if (editor != nullptr)
	{
		String maxNOM_text = (editor->getThresholdComponent().getCurrentMaxNOMText().getText());
		int maxNOM = maxNOM_text.getIntValue();

		float currentThreshold = editor->getThresholdComponent().getThresholdSlider().getValue();

		for (auto channelIn = 0; channelIn < inputMicChannelsNumber; ++channelIn)
		{
			//****************************************
			float inputGainDb = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getInputGainKnob().getValue();
			float inputGain = Decibels::decibelsToGain(inputGainDb);
			//****************************************
			inBuffer.copyFrom(channelIn, 0, buffer.getReadPointer(channelIn), buffer.getNumSamples(), inputGain); // only gain param added, in the future change for applyGainRamp
			//*************************************** 

			tempValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));

				if (tempValueDbMic < currentThreshold)
				{
					inBuffer.applyGain(channelIn, 0, buffer.getNumSamples(), 0.f);
					editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setMute(true);
					NOM--;
				}
				else
				{
					editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setMute(false);
				}

			rmsValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));

			if (rmsValueDbMic < -90.f)
			{
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setActive(false);
			}
			else
			{
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setActive(true);
			}

			bool channelMutePre = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getMute();
			//--------------------------------
			currRMS = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getRMS();

			rmsArr[channelIn] = currRMS;

			if (channelMutePre)
			{
				rmsArr[channelIn] = 1000.f;
			}
			//--------------------------------
			if (!channelMutePre)
			{
				counter++;
			}

			if (counter > maxNOM)
			{
				inBuffer.applyGain(channelIn, 0, buffer.getNumSamples(), 0.f);
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setMute(true);
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setSliderValue(0.0f);
				//editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(minRMSIndex)->setMutedCauseOutOfRange(true);
			}

			//-----------------------------------
			rmsValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));
			editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setCurrentRMS(rmsValueDbMic);
			//--------------------------------------

			bool channelMutePost = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getMute();

			if (!channelMutePost)
			{
				trueNOM++;
			}

			NOM = trueNOM;

			//******************************************
			bool thresholdPreMute = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getMute();
			if (rmsValueDbMic > currentThreshold)
			{
				if (!thresholdPreMute)
				{
					currentThreshold = rmsValueDbMic;
					editor->getThresholdComponent().setCurrentThreshold(currentThreshold);
				}
			}
			//-------------------------------------------------
		}

		float outputDb = -10 * log10(trueNOM);

		float outputGainEnd = Decibels::decibelsToGain(outputDb);

		for (auto channelOut = 0; channelOut < outputMicChannelsNumber; ++channelOut)
		{
			for (auto channelIn = 0; channelIn < inputMicChannelsNumber; ++channelIn)
			{
				bool test = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getActiveStatus();
				bool test2 = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getMute();
				if (test && !test2)
				{
					editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setSliderValue(outputDb);
				}
				else
				{
					editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setSliderValue(0.0f);
				}

				bool channelMute = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getMute();

				if (!channelMute)
				{
					//inBuffer.applyGainRamp(channelOut, outBuffer.getNumSamples(), outputGainStart, outputGainEnd);

					inBuffer.applyGain(channelIn, 0, buffer.getNumSamples(), outputGainEnd);

					outBuffer.addFrom(channelOut, 0, inBuffer.getWritePointer(channelIn), inBuffer.getNumSamples());

					float outputGainStart = Decibels::decibelsToGain(outBuffer.getRMSLevel(channelOut, 0, outBuffer.getNumSamples()));

					rmsValueDbOut = Decibels::gainToDecibels(outBuffer.getRMSLevel(channelOut, 0, outBuffer.getNumSamples()));

					editor->getOutputEditorChannel()->setCurrentRMS1(rmsValueDbOut);
					editor->getOutputEditorChannel()->setCurrentRMS2(rmsValueDbOut);
				}
			}
			outBuffer.clear();
		}
	}
}

//==============================================================================
bool AutomixerPluginAudioProcessor::hasEditor() const
{
	return true; // (change this to false if you choose to not supply an editor)
}

AudioProcessorEditor* AutomixerPluginAudioProcessor::createEditor()
{
	return new AutomixerPluginAudioProcessorEditor(*this);
}

//==============================================================================
void AutomixerPluginAudioProcessor::getStateInformation(MemoryBlock& destData)
{
	// You should use this method to store your parameters in the memory block.
	// You could do that either as raw data, or use the XML or ValueTree classes
	// as intermediaries to make it easy to save and load complex data.
}

void AutomixerPluginAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
	// You should use this method to restore your parameters from this memory block,
	// whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
	return new AutomixerPluginAudioProcessor();
}

int AutomixerPluginAudioProcessor::getNOM()
{
	return NOM;
}
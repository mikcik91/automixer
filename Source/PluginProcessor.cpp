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

	tmpRMS = 200;
	float prevIterRms[8];
	bool muteTab[8];
	for (int i = 0; i < 8; i++)
	{
		prevIterRms[i] = 0;
		muteTab[i] = 0;
	}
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
	NOM = 0;//inputMicChannelsNumber;
	float tempValueDbMic = 0.f;
	int minRMSIndex = 100;
	static int tmpSoloNr;

	if (editor != nullptr)
	{
		String maxNOM_text = (editor->getThresholdComponent().getCurrentMaxNOMText().getText());
		int maxNOM = maxNOM_text.getIntValue();
		//max NOM = 0
		//max NOM = 2
		//max NOM = 1
		float currentThreshold = editor->getThresholdComponent().getThresholdSlider().getValue();
		//-----------------------------------
		//-----------------------------------
		for (auto channelIn = 0; channelIn < inputMicChannelsNumber; ++channelIn)
		{
			float inputGainDb = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getInputGainKnob().getValue();
			float inputGain = Decibels::decibelsToGain(inputGainDb);
			//****************************************
			
			bool soloChannel = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->isSoloButtonClicked();
			if (soloChannel)
			{
				for (int i = 0; i < 8; i++)
				{
					if (!editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(i)->isSoloButtonClicked())
					{ 
						editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(i)->/*setNewMuteToggleState(true);*/getMuteButton()->setToggleState(true, dontSendNotification);
					}
					else
					{
						editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(i)->/*setNewMuteToggleState(false); */getMuteButton()->setToggleState(false, dontSendNotification);
					}
				}
			}
			
			//bool muteChannel = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->isMuteButtonClicked();
			int soloNr;
			//if (channelIn == 7)
			//{
				soloNr = 0;
				for (int i = 0; i < 8; i++)
				{
					if (editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(i)->isSoloButtonClicked())
					{
						soloNr++;
					}
				}
			//}

			bool test = (tmpSoloNr == 1 && soloNr == 0);

			if (test)
			{
				//if (channelIn == 7)
				//{
					bool flag = false;
					for (int i = 0; i < 8; i++)
					{
						if (editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(i)->isSoloButtonClicked())
						{
							flag = true;
							break;
						}
					}

					if (!flag)
					{
						for (int j = 0; j < 8; j++)
						{
							editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(j)->/*setNewMuteToggleState(false); */getMuteButton()->setToggleState(false, dontSendNotification);
						}
					}
				//}
			}

			tmpSoloNr = soloNr;
			
			if (!editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->isMuteButtonClicked())
			{
				inBuffer.copyFrom(channelIn, 0, buffer.getReadPointer(channelIn), buffer.getNumSamples(), inputGain);
			}
			else
			{
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setMute(true);
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setSliderValue(0.0f);
			}

			if (editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->isManualButtonClicked())
			{
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getAutoButton()->setToggleState(false, dontSendNotification);
			}
			if (editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->isAutoButtonClicked())
			{
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getManualButton()->setToggleState(false, dontSendNotification);
			}

			// example input [0, -66, -14, -5, 2, -100, -9, -100]
			rmsValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));

			if (rmsValueDbMic < -90.f)
			{
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setActive(false);
				prevIterRms[channelIn] = abs(rmsValueDbMic) + channelIn;
			}
			else
			{
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setActive(true);
				prevIterRms[channelIn] = rmsValueDbMic;
				NOM++;
			}
		}
		//expected values
		// [0, -66, -14, -5, 2, 105, -9, 107]
		// NOM = 6;
		// [0, -66, -14, -5, 2, 105, -9, 107]
		// NOM = 6;
		// [0, -66, -14, -5, 2, 105, -9, 107]
		// NOM = 6;
		int nrOfMics = NOM - maxNOM; //6
									 //4
									 //5
		for (auto channelIn = 0; channelIn < nrOfMics; ++channelIn)
		{
			minRMSIndex = indexOfMinElOfArray(prevIterRms, 8);
			inBuffer.applyGain(minRMSIndex, 0, buffer.getNumSamples(), 0.f);
			editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(minRMSIndex)->setMute(true);
			editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(minRMSIndex)->setSliderValue(0.0f);
			prevIterRms[minRMSIndex] = 100 + minRMSIndex;
			NOM--;
		}
		//expected values
		// [100, 101, 102, 103, 104, 105, 106, 107]
		// NOM = 0;
		// [0, 102, 103, 104, 2, 105, 106, 107]
		// NOM = 2;		
		// [100, 102, 103, 104, 2, 105, 106, 107]
		// NOM = 1;	

		for (auto channelIn = 0; channelIn < inputMicChannelsNumber; ++channelIn)
		{
			//*************************************************************
			tempValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));
			// tempValueDbMic = -100 -100 -100 -100 -100 -100 -100 -100
			// tempValueDbMic = 0 -100 -100 -100 2 -100 -100 -100

			if (tempValueDbMic < currentThreshold) // currentThreshold = -30.f
			{
				inBuffer.applyGain(channelIn, 0, buffer.getNumSamples(), 0.f);
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setMute(true);
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setSliderValue(0.0f);
				if (tempValueDbMic != -100)	NOM--;
			}
			else
			{
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setMute(false);
			}
			//--------------------------------------
			rmsValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));
			//editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setCurrentRMS(rmsValueDbMic);
			//--------------------------------------

			bool channelMutePost = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getMute();
			//NOM = 0
			//NOM = 2
			//NOM = 1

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
		}

		//***********************************************

		float tempAtt = (-10 * log10(NOM));

		for (int k = 0; k < 8; k++)
		{
			if (editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(k)->isManualButtonClicked())
			{
				//float sliderManValue = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(k)->getAttenuationSlider()->getValue();
				//editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(k)->setAttenuationDb(sliderManValue);
			}
			else
			{
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(k)->setAttenuationDb(tempAtt);
			}
		}

		//***********************************************
		float outputDb; // = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(k)->getAttenuationDb(); // = -10 * log10(NOM);

		//float outputGainEnd = Decibels::decibelsToGain(outputDb);

		for (auto channelOut = 0; channelOut < outputMicChannelsNumber; ++channelOut)
		{
			for (auto channelIn = 0; channelIn < inputMicChannelsNumber; ++channelIn)
			{
				bool test = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getActiveStatus();
				bool test2 = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getMute();

				if (!editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->isManualButtonClicked())
				{
					outputDb = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getAttenuationDb();

					if (test && !test2)
					{
						editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setSliderValue(outputDb);
					}
					else
					{
						editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setSliderValue(0.0f);
					}
				}
				else
				{
					outputDb = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getAttenuationSlider()->getValue();
					editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setAttenuationDb(outputDb);
				}

				bool channelMute = editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->getMute();
				float outputGainEnd = Decibels::decibelsToGain(outputDb);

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
				//--------------------------------------
				rmsValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));
				editor->getMicInChannelsComp().getMicEditorChannel()->getUnchecked(channelIn)->setCurrentRMS(rmsValueDbMic);
				//--------------------------------------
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
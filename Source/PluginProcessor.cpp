/*
  ==============================================================================

	This file was auto-generated!

	It contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AutomixerPluginAudioProcessor::AutomixerPluginAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (getBusesProperties())
#endif
{
	inputMicChannelsNumber = getTotalNumInputChannels();
	outputMicChannelsNumber = getTotalNumOutputChannels();

	deviceManager.initialise(inputMicChannelsNumber, outputMicChannelsNumber, 0, true, String::empty, 0);
	device = deviceManager.getCurrentAudioDevice();

	highestRMS = -60.0f;
	outputGain = 0.0f;
	rmsValueDbMic = 0.0f;
	rmsValueDbOut = 0.0f;

	bufferSize = 1024;

	inBuffer.setSize(inputMicChannelsNumber, bufferSize);
	outBuffer.setSize(outputMicChannelsNumber, bufferSize);

	prevIterRms = new float[inputMicChannelsNumber];

	for (int i = 0; i < inputMicChannelsNumber; i++)
	{
		prevIterRms[i] = 0;
	}
}

AutomixerPluginAudioProcessor::~AutomixerPluginAudioProcessor()
{
	delete prevIterRms;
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
/*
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
*/
void AutomixerPluginAudioProcessor::processBlock(AudioBuffer<float>& buffer, MidiBuffer& midiMessages)
{
	auto *editor = dynamic_cast<AutomixerPluginAudioProcessorEditor*>(getActiveEditor());
	NOM = 0;
	float tempValueDbMic = 0.f;
	int minRMSIndex = 100;
	static int tmpSoloNr;
	int groupNr = 0;
	int micChannel = 0;
	int groupNr2 = 0;
	int micChannel2 = 0;
	inputMicChannelsNumber;
	if (editor != nullptr)
	{
		String maxNOM_text = (editor->getThresholdComponent().getCurrentMaxNOMText().getText());
		int maxNOM = maxNOM_text.getIntValue();

		float currentThreshold = editor->getThresholdComponent().getThresholdSlider().getValue();

		for (auto channelIn = 0; channelIn < inputMicChannelsNumber; ++channelIn)
		{
			//****************************************
			groupNr = channelIn / 8;
			micChannel = channelIn % 8;
			//****************************************
			float inputGainDb = editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->getInputGainKnob().getValue();
			float inputGain = Decibels::decibelsToGain(inputGainDb);

			bool soloChannel = editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->isSoloButtonClicked();
			if (soloChannel)
			{
				for (int i = 0; i < inputMicChannelsNumber; i++)
				{
					//****************************************
					groupNr2 = i / 8;
					micChannel2 = i % 8;
					//****************************************
					if (!editor->getMicInChannelsCompArray()->getUnchecked(groupNr2)->getMicEditorChannel()->getUnchecked(micChannel2)->isSoloButtonClicked())
					{
						editor->getMicInChannelsCompArray()->getUnchecked(groupNr2)->getMicEditorChannel()->getUnchecked(micChannel2)
							->getMuteButton()->setToggleState(true, dontSendNotification);
					}
					else
					{
						editor->getMicInChannelsCompArray()->getUnchecked(groupNr2)->getMicEditorChannel()->getUnchecked(micChannel2)
							->getMuteButton()->setToggleState(false, dontSendNotification);
					}
				}
			}

			int soloNr;
			soloNr = 0;
			for (int i = 0; i < inputMicChannelsNumber; i++)
			{
				groupNr2 = i / 8;
				micChannel2 = i % 8;
				if (editor->getMicInChannelsCompArray()->getUnchecked(groupNr2)->getMicEditorChannel()->getUnchecked(micChannel2)->isSoloButtonClicked())
				{
					soloNr++;
				}
			}

			bool test = (tmpSoloNr == 1 && soloNr == 0);

			if (test)
			{
				bool flag = false;
				for (int i = 0; i < inputMicChannelsNumber; i++)
				{
					groupNr2 = i / 8;
					micChannel2 = i % 8;
					if (editor->getMicInChannelsCompArray()->getUnchecked(groupNr2)->getMicEditorChannel()->getUnchecked(micChannel2)->isSoloButtonClicked())
					{
						flag = true;
						break;
					}
				}

				if (!flag)
				{
					for (int j = 0; j < inputMicChannelsNumber; j++)
					{
						groupNr2 = j / 8;
						micChannel2 = j % 8;
						editor->getMicInChannelsCompArray()->getUnchecked(groupNr2)->getMicEditorChannel()->getUnchecked(micChannel2)
							->getMuteButton()->setToggleState(false, dontSendNotification);
					}
				}
			}

			tmpSoloNr = soloNr;
			
			if (!editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->isMuteButtonClicked())
			{
				inBuffer.copyFrom(channelIn, 0, buffer.getReadPointer(channelIn), buffer.getNumSamples(), inputGain);
			}
			else
			{
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setMute(true);
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setSliderValue(0.0f);
				editor->getMicGroupsComponent()->getGroupEditorChannel()
					->getUnchecked(groupNr)->getSmallIndArray()
					->getUnchecked(micChannel)->setMute(true);
			}

			if (editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->isManualButtonClicked())
			{
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->getAutoButton()->setToggleState(false, dontSendNotification);
			}
			if (editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->isAutoButtonClicked())
			{
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->getManualButton()->setToggleState(false, dontSendNotification);
			}

			rmsValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));

			if (rmsValueDbMic < -90.f)
			{
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setActive(false);
				prevIterRms[channelIn] = abs(rmsValueDbMic) + channelIn;
			}
			else
			{
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setActive(true);
				prevIterRms[channelIn] = rmsValueDbMic;
				NOM++;
			}
		}

		int nrOfMics = NOM - maxNOM;

		for (auto channelIn = 0; channelIn < nrOfMics; ++channelIn)
		{
			minRMSIndex = indexOfMinElOfArray(prevIterRms, inputMicChannelsNumber);
			groupNr = minRMSIndex / 8;
			micChannel = minRMSIndex % 8;
			inBuffer.applyGain(minRMSIndex, 0, buffer.getNumSamples(), 0.f);
			editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setMute(true);
			editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setSliderValue(0.0f);

			editor->getMicGroupsComponent()->getGroupEditorChannel()
				->getUnchecked(groupNr)->getSmallIndArray()
				->getUnchecked(micChannel)->setMute(true);

			prevIterRms[minRMSIndex] = 100 + minRMSIndex;
			NOM--;
		}


		for (auto channelIn = 0; channelIn < inputMicChannelsNumber; ++channelIn)
		{

			//****************************************
			groupNr = channelIn / 8;
			micChannel = channelIn % 8;
			//*************************************************************
			float rmsValueDbMic55 = Decibels::gainToDecibels(inBuffer.getRMSLevel(0, 0, buffer.getNumSamples()));
			tempValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));

			if (tempValueDbMic < currentThreshold)
			{
				inBuffer.applyGain(channelIn, 0, buffer.getNumSamples(), 0.f);
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setMute(true);
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setSliderValue(0.0f);
				editor->getMicGroupsComponent()->getGroupEditorChannel()
					->getUnchecked(groupNr)->getSmallIndArray()
					->getUnchecked(micChannel)->setMute(true);
				if (tempValueDbMic != -100)
				{
					NOM--;
				}
			}
			else
			{
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setMute(false);
				editor->getMicGroupsComponent()->getGroupEditorChannel()->getUnchecked(groupNr)->getSmallIndArray()->getUnchecked(micChannel)->setMute(false);
			}
			float rmsValueDbMic44 = Decibels::gainToDecibels(inBuffer.getRMSLevel(0, 0, buffer.getNumSamples()));
			rmsValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));

			bool channelMutePost = editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->getMute();

			bool thresholdPreMute = editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->getMute();
			if (rmsValueDbMic > currentThreshold)
			{
				if (!thresholdPreMute)
				{
					currentThreshold = rmsValueDbMic;
					editor->getThresholdComponent().setCurrentThreshold(currentThreshold);
				}
			}

			float rmsValueDbMic33 = Decibels::gainToDecibels(inBuffer.getRMSLevel(0, 0, buffer.getNumSamples()));
		}

		//---------------------------
		float rmsValueDbMic66 = Decibels::gainToDecibels(inBuffer.getRMSLevel(21, 0, buffer.getNumSamples()));
		//------------------------------------------------
		float tempAtt = (-10 * log10(NOM));

		for (int k = 0; k < inputMicChannelsNumber; k++)
		{

			groupNr = k / 8;
			micChannel = k % 8;
			if (editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->isManualButtonClicked())
			{
				//do nothing
			}
			else
			{
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setAttenuationDb(tempAtt);
			}
		}

		float outputDb;

		//Mixing input channels to Output

		for (auto channelOut = 0; channelOut < outputMicChannelsNumber; ++channelOut)
		{
			for (auto channelIn = 0; channelIn < inputMicChannelsNumber; ++channelIn)
			{
				//****************************************
				groupNr = channelIn / 8;
				micChannel = channelIn % 8;
				//*************************************************************
				bool test = editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->getActiveStatus();
				bool test2 = editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->getMute();

				if (!editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->isManualButtonClicked())
				{
					outputDb = editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->getAttenuationDb();

					if (test && !test2)
					{
						editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setSliderValue(outputDb);
					}
					else
					{
						editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setSliderValue(0.0f);
					}
				}
				else
				{
					outputDb = editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->getAttenuationSlider()->getValue();
					editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setAttenuationDb(outputDb);
				}

				bool channelMute = editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->getMute();
				float outputGainEnd = Decibels::decibelsToGain(outputDb);

				if (!channelMute)
				{
					inBuffer.applyGain(channelIn, 0, buffer.getNumSamples(), outputGainEnd);

					outBuffer.addFrom(channelOut, 0, inBuffer.getWritePointer(channelIn), inBuffer.getNumSamples());

					float outputGainStart = Decibels::decibelsToGain(outBuffer.getRMSLevel(channelOut, 0, outBuffer.getNumSamples()));

					rmsValueDbOut = Decibels::gainToDecibels(outBuffer.getRMSLevel(channelOut, 0, outBuffer.getNumSamples()));

					editor->getOutputEditorChannel()->setCurrentRMS1(rmsValueDbOut);
					editor->getOutputEditorChannel()->setCurrentRMS2(rmsValueDbOut);
				}

				rmsValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setCurrentRMS(rmsValueDbMic);

				editor->getMicGroupsComponent()->getGroupEditorChannel()->getUnchecked(groupNr)->getSmallMeterEditorArray()->getUnchecked(micChannel)->setCurrentRMS(rmsValueDbMic);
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
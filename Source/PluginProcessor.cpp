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

	bufferSize = device->getDefaultBufferSize();// 1024;
	sampleRate = device->getCurrentSampleRate();

	inBuffer.setSize(inputMicChannelsNumber, bufferSize);
	outBuffer.setSize(outputMicChannelsNumber, bufferSize);

	prevIterRms = new float[inputMicChannelsNumber];

	for (int i = 0; i < inputMicChannelsNumber; i++)
	{
		prevIterRms[i] = 0;
	}

	lowPassFilter = new IIRFilter;
	highPassFilter = new IIRFilter;
	bandPassFilter = new IIRFilter;
	
}

AutomixerPluginAudioProcessor::~AutomixerPluginAudioProcessor()
{
	delete prevIterRms;
	delete lowPassFilter;
	delete bandPassFilter;
	delete highPassFilter;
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
	lowPassFilter->setCoefficients(IIRCoefficients::makeLowShelf(sampleRate, 200, 1.f, 1.f));
	highPassFilter->setCoefficients(IIRCoefficients::makeHighShelf(sampleRate, 16000, 1.f, 1.f));
	bandPassFilter->setCoefficients(IIRCoefficients::makePeakFilter(sampleRate, 4000, 880, 1.f));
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

	int ter = buffer.getNumChannels();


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
			//AAA
			buffer.applyGain(minRMSIndex, 0, buffer.getNumSamples(), 0.f);
			//AAA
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
				//AAA
				buffer.applyGain(channelIn, 0, buffer.getNumSamples(), 0.f);
				//AAA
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
			//outBuffer.getWritePointer(channelOut);
			//BBB
			//auto *out = buffer.getWritePointer(channelOut);
			//BBB
			for (auto channelIn = 0; channelIn < inputMicChannelsNumber; ++channelIn)
			{

				//---------------------------
				float rmsValueDbMic66 = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));
				//------------------------------------------------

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
					//AAA
					buffer.applyGain(channelIn, 0, buffer.getNumSamples(), outputGainEnd);
					//AAA
					//outBuffer.addFrom(channelOut, 0, inBuffer./*getWritePointer*/getReadPointer(channelIn), inBuffer.getNumSamples());
					outBuffer.addFrom(channelOut, 0, buffer.getWritePointer/*getReadPointer*/(channelIn), buffer.getNumSamples());
					//AAA
				}
				rmsValueDbMic = Decibels::gainToDecibels(inBuffer.getRMSLevel(channelIn, 0, buffer.getNumSamples()));
				editor->getMicInChannelsCompArray()->getUnchecked(groupNr)->getMicEditorChannel()->getUnchecked(micChannel)->setCurrentRMS(rmsValueDbMic);
				editor->getMicGroupsComponent()->getGroupEditorChannel()->getUnchecked(groupNr)->getSmallMeterEditorArray()->getUnchecked(micChannel)->setCurrentRMS(rmsValueDbMic);
			}

			float outputGainPreFX = Decibels::decibelsToGain(editor->getOutputEditorChannel()->getPreFXGainKnob()->getValue());
			float outputGainPostFX = Decibels::decibelsToGain(editor->getOutputEditorChannel()->getPostFXGainKnob()->getValue());

			outBuffer.applyGain(channelOut, 0, buffer.getNumSamples(), outputGainPreFX);
			//BBB
			buffer.applyGain(channelOut, 0, buffer.getNumSamples(), outputGainPreFX);
			//BBB
			
			float rmsValueDbOutPre = Decibels::gainToDecibels(outBuffer.getRMSLevel(channelOut, 0, buffer.getNumSamples()));
			editor->getOutputEditorChannel()->setCurrentRMS1(rmsValueDbOutPre);

			//Dynamic processing
			if (editor->getFxComponent()->getComprOnOff()->getToggleState())
			{
				dynamicProcess(&outBuffer, buffer.getNumSamples(), channelOut);
				//BBB
				dynamicProcess(&buffer, buffer.getNumSamples(), channelOut);
				//BBB
			}

			//Frequency filters
			if (editor->getFxComponent()->getEqOnOff()->getToggleState())
			{
				eqProcess(&outBuffer, buffer.getNumSamples(), channelOut);
				//BBB
				eqProcess(&buffer, buffer.getNumSamples(), channelOut);
				//BBB
			}

			//

			outBuffer.applyGain(channelOut, 0, buffer.getNumSamples(), outputGainPostFX);
			//BBB
			buffer.applyGain(channelOut, 0, buffer.getNumSamples(), outputGainPostFX);
			//BBB
			float rmsValueDbOutPost = Decibels::gainToDecibels(outBuffer.getRMSLevel(channelOut, 0, buffer.getNumSamples()));
			editor->getOutputEditorChannel()->setCurrentRMS2(rmsValueDbOutPost);
	
			//buffer.clear();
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

void AutomixerPluginAudioProcessor::dynamicProcess(AudioBuffer<float> *dynBuffer, int buffsize, int channelOut)
{
	auto *editor = dynamic_cast<AutomixerPluginAudioProcessorEditor*>(getActiveEditor());
	float threshold = editor->getFxComponent()->getThresholdKnob()->getValue();
	float ratio  = editor->getFxComponent()->getRatioKnob()->getValue();
	float attack = editor->getFxComponent()->getAttackKnob()->getValue();

	static int lastAttackSamples = attack * getSampleRate() / 100;

	float input = Decibels::gainToDecibels(dynBuffer->getRMSLevel(channelOut, 0, buffsize));
	float inputGain = Decibels::decibelsToGain(input);
	float currGain = inputGain;
	float output;
	float outputGain;
	float diff;
	float range;

	int numberOfBlocks = (attack * getSampleRate() / 100) / bufferSize;

	if (input > threshold)
	{
		diff = input + abs(threshold);
		output = threshold + diff / ratio;
		outputGain = Decibels::decibelsToGain(output);

		range = inputGain - outputGain;

		if (range > 0.00001)
		{
			float diff2 = range / numberOfBlocks;

			lastAttackSamples -= buffsize;

			if (lastAttackSamples <= 0)
			{
				lastAttackSamples = attack * getSampleRate() / 100;
			}

			currGain -= diff2;

			dynBuffer->applyGain(channelOut, 0, buffsize, currGain);
		}
	}
}

void AutomixerPluginAudioProcessor::eqProcess(AudioBuffer<float> *eqBuffer, int buffsize, int channelOut)
{
	auto *editor = dynamic_cast<AutomixerPluginAudioProcessorEditor*>(getActiveEditor());

	float lowFrGain = Decibels::decibelsToGain(editor->getFxComponent()->getLowFrKnob()->getValue());
	float bandFrGain = Decibels::decibelsToGain(editor->getFxComponent()->getMidFrKnob()->getValue());
	float highFrGain = Decibels::decibelsToGain(editor->getFxComponent()->getHighFrKnob()->getValue());

	lowPassFilter->setCoefficients(IIRCoefficients::makeLowShelf(sampleRate, 200, 1.f, lowFrGain));
	bandPassFilter->setCoefficients(IIRCoefficients::makePeakFilter(sampleRate, 4000, 880, bandFrGain));
	highPassFilter->setCoefficients(IIRCoefficients::makeHighShelf(sampleRate, 16000, 1.f, highFrGain));

	lowPassFilter->processSamples(eqBuffer->getWritePointer(channelOut), eqBuffer->getNumSamples());
	bandPassFilter->processSamples(eqBuffer->getWritePointer(channelOut), eqBuffer->getNumSamples());
	highPassFilter->processSamples(eqBuffer->getWritePointer(channelOut), eqBuffer->getNumSamples());

}
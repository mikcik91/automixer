/*
  ==============================================================================

    PluginProcessor.cpp
    Modern JUCE audio processor for the Automixer plugin.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

AutomixerAudioProcessor::AutomixerAudioProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input",  juce::AudioChannelSet::canonicalChannelSet(64), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

AutomixerAudioProcessor::~AutomixerAudioProcessor() = default;

const juce::String AutomixerAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool AutomixerAudioProcessor::acceptsMidi() const { return false; }
bool AutomixerAudioProcessor::producesMidi() const { return false; }
bool AutomixerAudioProcessor::isMidiEffect() const { return false; }
double AutomixerAudioProcessor::getTailLengthSeconds() const { return 0.0; }

int AutomixerAudioProcessor::getNumPrograms() { return 1; }
int AutomixerAudioProcessor::getCurrentProgram() { return 0; }
void AutomixerAudioProcessor::setCurrentProgram(int) {}
const juce::String AutomixerAudioProcessor::getProgramName(int) { return {}; }
void AutomixerAudioProcessor::changeProgramName(int, const juce::String&) {}

void AutomixerAudioProcessor::prepareToPlay(double, int) {}
void AutomixerAudioProcessor::releaseResources() {}

bool AutomixerAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
#if JucePlugin_IsSynth
    return layouts.getMainOutputChannelSet().isDisabled();
#else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return layouts.getMainInputChannelSet().size() == 64;
#endif
}

void AutomixerAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                           juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const auto totalNumInputChannels  = getTotalNumInputChannels();
    const auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // TODO: implement automatic mixing logic (RMS detection, gain automation)
}

bool AutomixerAudioProcessor::hasEditor() const { return true; }

juce::AudioProcessorEditor* AutomixerAudioProcessor::createEditor()
{
    return new AutomixerAudioProcessorEditor(*this);
}

void AutomixerAudioProcessor::getStateInformation(juce::MemoryBlock&) {}
void AutomixerAudioProcessor::setStateInformation(const void*, int) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AutomixerAudioProcessor();
}

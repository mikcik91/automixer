/*
  ==============================================================================

    PluginProcessor.cpp
    8-in / stereo-out Automixer.

    Per block:
      1. Apply input gain per channel, measure RMS (dB).
      2. Count active channels (NOM) above the silence floor (-90 dB).
      3. If NOM > maxNOM, mute the quietest excess channels.
      4. Gate channels below the threshold.
      5. Auto attenuation = -10*log10(NOM) applied to non-manual channels.
      6. Sum all unmuted channels into a stereo mix bus.
      7. Apply master pre-FX gain, measure, post-FX gain, measure.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

AutomixerAudioProcessor::AutomixerAudioProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input",  juce::AudioChannelSet::canonicalChannelSet(automixer::kNumChannels), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

AutomixerAudioProcessor::~AutomixerAudioProcessor() = default;

const juce::String AutomixerAudioProcessor::getName() const { return JucePlugin_Name; }

bool AutomixerAudioProcessor::acceptsMidi() const { return false; }
bool AutomixerAudioProcessor::producesMidi() const { return false; }
bool AutomixerAudioProcessor::isMidiEffect() const { return false; }
double AutomixerAudioProcessor::getTailLengthSeconds() const { return 0.0; }

int AutomixerAudioProcessor::getNumPrograms() { return 1; }
int AutomixerAudioProcessor::getCurrentProgram() { return 0; }
void AutomixerAudioProcessor::setCurrentProgram(int) {}
const juce::String AutomixerAudioProcessor::getProgramName(int) { return {}; }
void AutomixerAudioProcessor::changeProgramName(int, const juce::String&) {}

void AutomixerAudioProcessor::prepareToPlay(double, int samplesPerBlock)
{
    mixBuffer.setSize(2, samplesPerBlock);
}

void AutomixerAudioProcessor::releaseResources()
{
    mixBuffer.setSize(0, 0);
}

bool AutomixerAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet().size() == automixer::kNumChannels;
}

void AutomixerAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                           juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numIn  = juce::jmin(buffer.getNumChannels(), automixer::kNumChannels);
    const int numOut = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    // Clear any output channels beyond stereo
    for (int i = 2; i < numOut; ++i)
        buffer.clear(i, 0, numSamples);

    mixBuffer.clear(0, numSamples);

    const float thresholdDb = globalState.thresholdDb.load();
    const int   maxNOM      = globalState.maxNOM.load();

    // --- Solo logic: if any channel is soloed, mute all non-soloed ---
    bool anySolo = false;
    for (int ch = 0; ch < numIn; ++ch)
        if (channelStates[ch].solo.load()) { anySolo = true; break; }

    // --- Step 1: input gain + RMS measurement ---
    float rmsDb[automixer::kNumChannels] = {};
    int nom = 0;

    for (int ch = 0; ch < numIn; ++ch)
    {
        auto& cs = channelStates[ch];

        const float inGain = juce::Decibels::decibelsToGain(cs.inputGainDb.load());
        buffer.applyGain(ch, 0, numSamples, inGain);

        const float rms = juce::Decibels::gainToDecibels(
            buffer.getRMSLevel(ch, 0, numSamples) + 1e-10f);
        rmsDb[ch] = rms;
        cs.rmsDb.store(rms);

        const bool aboveFloor = (rms > -90.0f);
        cs.active.store(aboveFloor);
        if (aboveFloor) ++nom;

        // Effective mute: user mute, solo-exclusion, or below threshold
        cs.muted.store(cs.muted.load() || (anySolo && !cs.solo.load()));
    }

    // --- Step 2: NOM limiting — mute the quietest channels beyond maxNOM ---
    if (nom > maxNOM)
    {
        // Simple selection: sort channel indices by RMS ascending, mute the first (nom - maxNOM)
        int excess = nom - maxNOM;
        juce::Array<int> order;
        for (int ch = 0; ch < numIn; ++ch)
            if (channelStates[ch].active.load())
                order.add(ch);

        order.sort([&](int a, int b) { return rmsDb[a] < rmsDb[b]; });

        for (int i = 0; i < excess && i < order.size(); ++i)
        {
            channelStates[order[i]].muted.store(true);
            channelStates[order[i]].active.store(false);
            --nom;
        }
    }

    globalState.currentNOM.store(nom);

    // --- Step 3: threshold gate + auto attenuation ---
    const float autoAttDb = (nom > 0) ? (-10.0f * std::log10(static_cast<float>(nom))) : 0.0f;

    for (int ch = 0; ch < numIn; ++ch)
    {
        auto& cs = channelStates[ch];

        // Gate below threshold
        if (rmsDb[ch] < thresholdDb)
            cs.muted.store(true);

        // Attenuation: manual mode uses knob value, auto uses -10*log10(NOM)
        float attDb;
        if (cs.manualMode.load())
            attDb = cs.attenuationDb.load();
        else
        {
            attDb = autoAttDb;
            cs.attenuationDb.store(attDb);
        }

        if (!cs.muted.load())
        {
            const float gain = juce::Decibels::decibelsToGain(attDb);
            buffer.applyGain(ch, 0, numSamples, gain);

            // Sum into stereo mix (same signal to L and R)
            mixBuffer.addFrom(0, 0, buffer, ch, 0, numSamples);
            mixBuffer.addFrom(1, 0, buffer, ch, 0, numSamples);
        }
        else
        {
            buffer.clear(ch, 0, numSamples);
        }
    }

    // --- Step 4: master pre-FX gain ---
    const float preGain = juce::Decibels::decibelsToGain(globalState.masterPreDb.load());
    mixBuffer.applyGain(0, 0, numSamples, preGain);
    mixBuffer.applyGain(1, 0, numSamples, preGain);

    globalState.outRmsPreDb.store(
        juce::Decibels::gainToDecibels(mixBuffer.getRMSLevel(0, 0, numSamples) + 1e-10f));

    // --- Step 5: master post-FX gain ---
    const float postGain = juce::Decibels::decibelsToGain(globalState.masterPostDb.load());
    mixBuffer.applyGain(0, 0, numSamples, postGain);
    mixBuffer.applyGain(1, 0, numSamples, postGain);

    globalState.outRmsPostDb.store(
        juce::Decibels::gainToDecibels(mixBuffer.getRMSLevel(0, 0, numSamples) + 1e-10f));

    // --- Step 6: write mix to output ---
    for (int outCh = 0; outCh < juce::jmin(2, numOut); ++outCh)
        buffer.copyFrom(outCh, 0, mixBuffer, outCh, 0, numSamples);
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

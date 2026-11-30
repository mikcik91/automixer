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

void AutomixerAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    engine.prepare(automixer::kNumChannels, (float) sampleRate);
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

// Map the UI-facing atomics onto the engine's lock-free controls.
void AutomixerAudioProcessor::pushControlsToEngine() noexcept
{
    for (int ch = 0; ch < automixer::kNumChannels; ++ch)
    {
        const auto& cs = channelStates[(size_t) ch];
        auto& ctl = engine.channelControls(ch);

        ctl.inputGainDb.store(cs.inputGainDb.load(std::memory_order_relaxed),
                              std::memory_order_relaxed);
        ctl.manualGainDb.store(cs.manualGainDb.load(std::memory_order_relaxed),
                               std::memory_order_relaxed);

        automixer::dsp::ChannelMode mode = automixer::dsp::ChannelMode::Auto;
        if (cs.muted.load(std::memory_order_relaxed))
            mode = automixer::dsp::ChannelMode::Mute;
        else if (cs.solo.load(std::memory_order_relaxed))
            mode = automixer::dsp::ChannelMode::Solo;
        else if (cs.manualMode.load(std::memory_order_relaxed))
            mode = automixer::dsp::ChannelMode::Manual;
        ctl.setMode(mode);
    }

    auto& gc = engine.globalControls();
    const float threshold = globalState.thresholdDb.load(std::memory_order_relaxed);
    gc.thresholdOpenDb.store(threshold, std::memory_order_relaxed);
    gc.thresholdCloseDb.store(threshold - 4.0f, std::memory_order_relaxed);
    gc.maxNOM.store(globalState.maxNOM.load(std::memory_order_relaxed), std::memory_order_relaxed);
    gc.masterPreDb.store(globalState.masterPreDb.load(std::memory_order_relaxed),
                         std::memory_order_relaxed);
    gc.masterPostDb.store(globalState.masterPostDb.load(std::memory_order_relaxed),
                          std::memory_order_relaxed);
}

// Engine meters -> state atomics for the editor timers.
void AutomixerAudioProcessor::publishMetersToState(int numSamples) noexcept
{
    for (int ch = 0; ch < automixer::kNumChannels; ++ch)
    {
        auto& cs = channelStates[(size_t) ch];
        cs.rmsDb.store(engine.rmsDb(ch), std::memory_order_relaxed);
        cs.attenuationDb.store(engine.gainDb(ch), std::memory_order_relaxed);
        cs.active.store(engine.gateOpen(ch), std::memory_order_relaxed);
    }

    globalState.currentNOM.store(engine.nom(0), std::memory_order_relaxed);

    const float postRms = juce::Decibels::gainToDecibels(
        mixBuffer.getRMSLevel(0, 0, numSamples) + 1e-10f);
    globalState.outRmsPostDb.store(postRms, std::memory_order_relaxed);
    globalState.outRmsPreDb.store(
        postRms - globalState.masterPostDb.load(std::memory_order_relaxed),
        std::memory_order_relaxed);
}

void AutomixerAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                           juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    const int numOut = buffer.getNumChannels();

    // Clear any output channels beyond stereo
    for (int i = 2; i < numOut; ++i)
        buffer.clear(i, 0, numSamples);

    pushControlsToEngine();

    // The first kNumChannels hold the input signals; the engine processes
    // them in place (trim -> gate -> Dugan gain -> masters).
    automixer::dsp::Sample* channels[automixer::dsp::kMaxChannels];
    for (int ch = 0; ch < automixer::kNumChannels; ++ch)
        channels[ch] = buffer.getWritePointer(ch);

    engine.process(channels, numSamples);

    // Sum all channels into the stereo mix.
    mixBuffer.clear(0, numSamples);
    for (int ch = 0; ch < automixer::kNumChannels; ++ch)
    {
        mixBuffer.addFrom(0, 0, buffer, ch, 0, numSamples);
        mixBuffer.addFrom(1, 0, buffer, ch, 0, numSamples);
    }

    publishMetersToState(numSamples);

    // Write mix to the stereo outputs (overwrites input channels 0-1, which
    // alias the outputs and were already consumed above).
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

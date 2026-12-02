#include "PluginProcessor.h"
#include "PluginEditor.h"

AutomixerAudioProcessor::AutomixerAudioProcessor()
    : AudioProcessor(
          BusesProperties()
              .withInput("Input",
                         juce::AudioChannelSet::canonicalChannelSet(automixer::kNumChannels), true)
              .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMS", param::createParameterLayout()) {
    for (int ch = 0; ch < automixer::kNumChannels; ++ch) {
        pInputGain[(size_t)ch]  = apvts.getRawParameterValue(param::Ids::channelInputGain(ch));
        pManualGain[(size_t)ch] = apvts.getRawParameterValue(param::Ids::channelManualGain(ch));
        pPriority[(size_t)ch]   = apvts.getRawParameterValue(param::Ids::channelPriority(ch));
        pMode[(size_t)ch]       = apvts.getRawParameterValue(param::Ids::channelMode(ch));
        pMute[(size_t)ch]       = apvts.getRawParameterValue(param::Ids::channelMute(ch));
        pSolo[(size_t)ch]       = apvts.getRawParameterValue(param::Ids::channelSolo(ch));
    }

    pThreshold      = apvts.getRawParameterValue(param::Ids::threshold);
    pAttack         = apvts.getRawParameterValue(param::Ids::attack);
    pRelease        = apvts.getRawParameterValue(param::Ids::release);
    pGainRamp       = apvts.getRawParameterValue(param::Ids::gainRamp);
    pMaxNOM         = apvts.getRawParameterValue(param::Ids::maxNOM);
    pAlgorithm      = apvts.getRawParameterValue(param::Ids::algorithm);
    pMasterFxBypass = apvts.getRawParameterValue(param::Ids::masterFxBypass);
    pMasterPre      = apvts.getRawParameterValue(param::Ids::masterPre);
    pMasterPost     = apvts.getRawParameterValue(param::Ids::masterPost);
    pEqLow          = apvts.getRawParameterValue(param::Ids::eqLow);
    pEqMid          = apvts.getRawParameterValue(param::Ids::eqMid);
    pEqHigh         = apvts.getRawParameterValue(param::Ids::eqHigh);
    pEqBypass       = apvts.getRawParameterValue(param::Ids::eqBypass);
    pCompThreshold  = apvts.getRawParameterValue(param::Ids::compThreshold);
    pCompRatio      = apvts.getRawParameterValue(param::Ids::compRatio);
    pCompAttack     = apvts.getRawParameterValue(param::Ids::compAttack);
    pCompRelease    = apvts.getRawParameterValue(param::Ids::compRelease);
    pCompMakeup     = apvts.getRawParameterValue(param::Ids::compMakeup);
    pCompBypass     = apvts.getRawParameterValue(param::Ids::compBypass);

    masterEq.gainDb = {pEqLow, pEqMid, pEqHigh};

    masterComp.thresholdDb = pCompThreshold;
    masterComp.ratio       = pCompRatio;
    masterComp.attackMs    = pCompAttack;
    masterComp.releaseMs   = pCompRelease;
    masterComp.makeupDb    = pCompMakeup;
}

AutomixerAudioProcessor::~AutomixerAudioProcessor() = default;

const juce::String AutomixerAudioProcessor::getName() const {
    return JucePlugin_Name;
}

bool AutomixerAudioProcessor::acceptsMidi() const {
    return false;
}
bool AutomixerAudioProcessor::producesMidi() const {
    return false;
}
bool AutomixerAudioProcessor::isMidiEffect() const {
    return false;
}
double AutomixerAudioProcessor::getTailLengthSeconds() const {
    return 0.0;
}

int AutomixerAudioProcessor::getNumPrograms() {
    return 1;
}
int AutomixerAudioProcessor::getCurrentProgram() {
    return 0;
}
void               AutomixerAudioProcessor::setCurrentProgram(int) {}
const juce::String AutomixerAudioProcessor::getProgramName(int) {
    return {};
}
void AutomixerAudioProcessor::changeProgramName(int, const juce::String&) {}

void AutomixerAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    engine.prepare(automixer::kNumChannels, (float)sampleRate);
    masterEq.prepare({sampleRate, (juce::uint32)samplesPerBlock, 2});
    masterComp.prepare({sampleRate, (juce::uint32)samplesPerBlock, 2});
    mixBuffer.setSize(2, samplesPerBlock);
}

void AutomixerAudioProcessor::releaseResources() {
    mixBuffer.setSize(0, 0);
}

bool AutomixerAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet().size() == automixer::kNumChannels;
}

// APVTS parameters -> UI-facing atomics (APVTS is the source of truth).
void AutomixerAudioProcessor::syncParametersToState() noexcept {
    for (int ch = 0; ch < automixer::kNumChannels; ++ch) {
        auto& cs = channelStates[(size_t)ch];
        cs.inputGainDb.store(pInputGain[(size_t)ch]->load(std::memory_order_relaxed),
                             std::memory_order_relaxed);
        cs.manualGainDb.store(pManualGain[(size_t)ch]->load(std::memory_order_relaxed),
                              std::memory_order_relaxed);
        cs.priorityGainDb.store(pPriority[(size_t)ch]->load(std::memory_order_relaxed),
                                std::memory_order_relaxed);
        const int modeIdx = (int)pMode[(size_t)ch]->load(std::memory_order_relaxed);
        cs.muted.store(pMute[(size_t)ch]->load(std::memory_order_relaxed) > 0.5f,
                       std::memory_order_relaxed);
        cs.solo.store(pSolo[(size_t)ch]->load(std::memory_order_relaxed) > 0.5f,
                      std::memory_order_relaxed);
        cs.manualMode.store(modeIdx == 1, std::memory_order_relaxed);
        cs.priorityMode.store(modeIdx == 2, std::memory_order_relaxed);
    }

    globalState.thresholdDb.store(pThreshold->load(std::memory_order_relaxed),
                                  std::memory_order_relaxed);
    globalState.maxNOM.store((int)pMaxNOM->load(std::memory_order_relaxed),
                             std::memory_order_relaxed);
    globalState.masterPreDb.store(pMasterPre->load(std::memory_order_relaxed),
                                  std::memory_order_relaxed);
    globalState.masterPostDb.store(pMasterPost->load(std::memory_order_relaxed),
                                   std::memory_order_relaxed);
}

// Map the state atomics onto the engine's lock-free controls.
void AutomixerAudioProcessor::pushControlsToEngine() noexcept {
    for (int ch = 0; ch < automixer::kNumChannels; ++ch) {
        const auto& cs  = channelStates[(size_t)ch];
        auto&       ctl = engine.channelControls(ch);

        ctl.inputGainDb.store(cs.inputGainDb.load(std::memory_order_relaxed),
                              std::memory_order_relaxed);
        ctl.manualGainDb.store(cs.manualGainDb.load(std::memory_order_relaxed),
                               std::memory_order_relaxed);
        ctl.priorityGainDb.store(cs.priorityGainDb.load(std::memory_order_relaxed),
                                 std::memory_order_relaxed);

        automixer::dsp::ChannelMode mode = automixer::dsp::ChannelMode::Auto;
        if (cs.muted.load(std::memory_order_relaxed))
            mode = automixer::dsp::ChannelMode::Mute;
        else if (cs.solo.load(std::memory_order_relaxed))
            mode = automixer::dsp::ChannelMode::Solo;
        else if (cs.priorityMode.load(std::memory_order_relaxed))
            mode = automixer::dsp::ChannelMode::Priority;
        else if (cs.manualMode.load(std::memory_order_relaxed))
            mode = automixer::dsp::ChannelMode::Manual;
        ctl.setMode(mode);
    }

    auto&       gc        = engine.globalControls();
    const float threshold = globalState.thresholdDb.load(std::memory_order_relaxed);
    gc.thresholdOpenDb.store(threshold, std::memory_order_relaxed);
    gc.thresholdCloseDb.store(threshold - 4.0f, std::memory_order_relaxed);
    gc.attackMs.store(pAttack->load(std::memory_order_relaxed), std::memory_order_relaxed);
    gc.releaseMs.store(pRelease->load(std::memory_order_relaxed), std::memory_order_relaxed);
    gc.gainRampMs.store(pGainRamp->load(std::memory_order_relaxed), std::memory_order_relaxed);
    gc.maxNOM.store(globalState.maxNOM.load(std::memory_order_relaxed), std::memory_order_relaxed);
    gc.setAlgorithm(pAlgorithm->load(std::memory_order_relaxed) > 0.5f
                        ? automixer::dsp::Algorithm::GainSharing
                        : automixer::dsp::Algorithm::GatedNOM);
    gc.masterPreDb.store(globalState.masterPreDb.load(std::memory_order_relaxed),
                         std::memory_order_relaxed);
    // Post gain is applied after the master FX in processBlock, not here.
    gc.masterPostDb.store(0.0f, std::memory_order_relaxed);
}

// Engine meters -> state atomics for the editor timers.
void AutomixerAudioProcessor::publishMetersToState() noexcept {
    for (int ch = 0; ch < automixer::kNumChannels; ++ch) {
        auto& cs = channelStates[(size_t)ch];
        cs.rmsDb.store(engine.rmsDb(ch), std::memory_order_relaxed);
        cs.attenuationDb.store(engine.gainDb(ch), std::memory_order_relaxed);
        cs.active.store(engine.gateOpen(ch), std::memory_order_relaxed);
    }

    globalState.currentNOM.store(engine.nom(0), std::memory_order_relaxed);
}

void AutomixerAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;

    const auto blockStartTicks = juce::Time::getHighResolutionTicks();
    const int  numSamples      = buffer.getNumSamples();
    const int  numOut          = buffer.getNumChannels();

    // Clear any output channels beyond stereo
    for (int i = 2; i < numOut; ++i)
        buffer.clear(i, 0, numSamples);

    syncParametersToState();
    pushControlsToEngine();

    // The first kNumChannels hold the input signals; the engine processes
    // them in place (trim -> gate -> Dugan gain -> masters).
    automixer::dsp::Sample* channels[automixer::dsp::kMaxChannels];
    for (int ch = 0; ch < automixer::kNumChannels; ++ch)
        channels[ch] = buffer.getWritePointer(ch);

    engine.process(channels, numSamples);

    // Sum all channels into the stereo mix.
    mixBuffer.clear(0, numSamples);
    for (int ch = 0; ch < automixer::kNumChannels; ++ch) {
        mixBuffer.addFrom(0, 0, buffer, ch, 0, numSamples);
        mixBuffer.addFrom(1, 0, buffer, ch, 0, numSamples);
    }

    publishMetersToState();

    globalState.outRmsPreDb.store(
        juce::Decibels::gainToDecibels(mixBuffer.getRMSLevel(0, 0, numSamples) + 1e-10f),
        std::memory_order_relaxed);

    // Master FX: EQ -> compressor -> post gain. The master FX bypass forces
    // both FX blocks off; pre/post gain staging stays active.
    const bool fxBypassed = pMasterFxBypass->load(std::memory_order_relaxed) > 0.5f;
    masterEq.bypass.store(fxBypassed || pEqBypass->load(std::memory_order_relaxed) > 0.5f,
                          std::memory_order_relaxed);
    masterEq.process(juce::dsp::AudioBlock<float>(mixBuffer));

    masterComp.bypass.store(fxBypassed || pCompBypass->load(std::memory_order_relaxed) > 0.5f,
                            std::memory_order_relaxed);
    masterComp.process(juce::dsp::AudioBlock<float>(mixBuffer));

    mixBuffer.applyGain(
        juce::Decibels::decibelsToGain(pMasterPost->load(std::memory_order_relaxed)));

    globalState.outRmsPostDb.store(
        juce::Decibels::gainToDecibels(mixBuffer.getRMSLevel(0, 0, numSamples) + 1e-10f),
        std::memory_order_relaxed);

    // Write mix to the stereo outputs (overwrites input channels 0-1, which
    // alias the outputs and were already consumed above).
    for (int outCh = 0; outCh < juce::jmin(2, numOut); ++outCh)
        buffer.copyFrom(outCh, 0, mixBuffer, outCh, 0, numSamples);

    const double secondsUsed = juce::Time::highResolutionTicksToSeconds(
        juce::Time::getHighResolutionTicks() - blockStartTicks);
    const double secondsAvailable = numSamples / getSampleRate();
    const float  loadPct = (float)(100.0 * secondsUsed / juce::jmax(secondsAvailable, 1e-9));
    dspLoadSmoothed      = 0.9f * dspLoadSmoothed + 0.1f * loadPct;
    globalState.dspLoadPct.store(dspLoadSmoothed, std::memory_order_relaxed);
}

bool AutomixerAudioProcessor::hasEditor() const {
    return true;
}

juce::AudioProcessorEditor* AutomixerAudioProcessor::createEditor() {
    return new AutomixerAudioProcessorEditor(*this);
}

void AutomixerAudioProcessor::getStateInformation(juce::MemoryBlock& destData) {
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary(*xml, destData);
}

void AutomixerAudioProcessor::setStateInformation(const void* data, int sizeInBytes) {
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new AutomixerAudioProcessor();
}

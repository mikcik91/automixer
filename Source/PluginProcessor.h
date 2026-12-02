#pragma once

#include "AutomixerParams.h"
#include "MasterFx.h"
#include "PluginParameters.h"
#include "dsp/AutomixerEngine.h"
#include <juce_audio_processors/juce_audio_processors.h>
class AutomixerAudioProcessor : public juce::AudioProcessor {
  public:
    AutomixerAudioProcessor();
    ~AutomixerAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool                        hasEditor() const override;

    const juce::String getName() const override;

    bool   acceptsMidi() const override;
    bool   producesMidi() const override;
    bool   isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int                getNumPrograms() override;
    int                getCurrentProgram() override;
    void               setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void               changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Shared state between DSP thread and editor (lock-free atomics):
    // synced from APVTS parameters on the audio thread; meters published back.
    std::array<automixer::ChannelState, automixer::kNumChannels> channelStates;
    automixer::GlobalState                                       globalState;

    juce::AudioProcessorValueTreeState apvts;

  private:
    void syncParametersToState() noexcept;
    void pushControlsToEngine() noexcept;
    void publishMetersToState() noexcept;

    // Raw parameter pointers cached at construction; reading them on the
    // audio thread is a lock-free atomic load.
    std::array<std::atomic<float>*, automixer::kNumChannels> pInputGain{};
    std::array<std::atomic<float>*, automixer::kNumChannels> pManualGain{};
    std::array<std::atomic<float>*, automixer::kNumChannels> pPriority{};
    std::array<std::atomic<float>*, automixer::kNumChannels> pMode{};
    std::array<std::atomic<float>*, automixer::kNumChannels> pMute{};
    std::array<std::atomic<float>*, automixer::kNumChannels> pSolo{};
    std::atomic<float>*                                      pThreshold      = nullptr;
    std::atomic<float>*                                      pAttack         = nullptr;
    std::atomic<float>*                                      pRelease        = nullptr;
    std::atomic<float>*                                      pGainRamp       = nullptr;
    std::atomic<float>*                                      pMaxNOM         = nullptr;
    std::atomic<float>*                                      pAlgorithm      = nullptr;
    std::atomic<float>*                                      pMasterFxBypass = nullptr;
    std::atomic<float>*                                      pMasterPre      = nullptr;
    std::atomic<float>*                                      pMasterPost     = nullptr;
    std::atomic<float>*                                      pEqLow          = nullptr;
    std::atomic<float>*                                      pEqMid          = nullptr;
    std::atomic<float>*                                      pEqHigh         = nullptr;
    std::atomic<float>*                                      pEqBypass       = nullptr;
    std::atomic<float>*                                      pCompThreshold  = nullptr;
    std::atomic<float>*                                      pCompRatio      = nullptr;
    std::atomic<float>*                                      pCompAttack     = nullptr;
    std::atomic<float>*                                      pCompRelease    = nullptr;
    std::atomic<float>*                                      pCompMakeup     = nullptr;
    std::atomic<float>*                                      pCompBypass     = nullptr;

    automixer::dsp::AutomixerEngine engine;
    MasterEq                        masterEq;
    MasterCompressor                masterComp;
    juce::AudioBuffer<float>        mixBuffer;              // stereo accumulation
    float                           dspLoadSmoothed = 0.0f; // audio-thread only

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AutomixerAudioProcessor)
};

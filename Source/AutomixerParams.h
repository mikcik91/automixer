#pragma once

#include <array>
#include <atomic>
#include <juce_core/juce_core.h>

namespace automixer {

constexpr int kNumChannels = 8;

struct ChannelState {
    std::atomic<float> inputGainDb{0.0f};    // input gain knob, dB
    std::atomic<float> manualGainDb{0.0f};   // manual-mode fader gain, dB
    std::atomic<float> priorityGainDb{0.0f}; // attenuation relief in Priority mode, dB
    std::atomic<float> attenuationDb{0.0f};  // [meter] current automix gain, dB
    std::atomic<float> rmsDb{-100.0f};       // current RMS level, dB
    std::atomic<bool>  muted{false};
    std::atomic<bool>  solo{false};
    std::atomic<bool>  manualMode{false};
    std::atomic<bool>  priorityMode{false};
    std::atomic<bool>  active{false}; // above silence floor
};

struct GlobalState {
    std::atomic<float> thresholdDb{-40.0f};
    std::atomic<int>   maxNOM{4};
    std::atomic<int>   currentNOM{0};
    std::atomic<float> masterPreDb{0.0f};
    std::atomic<float> masterPostDb{0.0f};
    std::atomic<float> outRmsPreDb{-100.0f};
    std::atomic<float> outRmsPostDb{-100.0f};
    std::atomic<float> dspLoadPct{0.0f}; // smoothed processBlock time / block time
};

} // namespace automixer

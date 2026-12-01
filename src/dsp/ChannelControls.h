#pragma once

#include <atomic>
#include <cstdint>

#include "DspTypes.h"

namespace automixer::dsp {

// UI/parameter thread writes, audio thread reads; relaxed atomics, a
// one-block skew between threads is acceptable by design.
struct ChannelControls {
    std::atomic<float>        inputGainDb{0.0f};
    std::atomic<float>        manualGainDb{0.0f};   // target in Manual mode
    std::atomic<float>        priorityGainDb{0.0f}; // attenuation relief in Priority mode
    std::atomic<std::uint8_t> mode{static_cast<std::uint8_t>(ChannelMode::Auto)};

    void setMode(ChannelMode m) noexcept {
        mode.store(static_cast<std::uint8_t>(m), std::memory_order_relaxed);
    }

    ChannelMode getMode() const noexcept {
        return static_cast<ChannelMode>(mode.load(std::memory_order_relaxed));
    }
};

struct GlobalControls {
    std::atomic<float> thresholdOpenDb{-40.0f};
    std::atomic<float> thresholdCloseDb{-44.0f}; // hysteresis: <= thresholdOpenDb
    std::atomic<float> attackMs{5.0f};
    std::atomic<float> releaseMs{120.0f};
    std::atomic<float> gainRampMs{30.0f};
    std::atomic<float> masterPreDb{0.0f};
    std::atomic<float> masterPostDb{0.0f};
    std::atomic<int>   maxNOM{4};

    std::atomic<std::uint8_t> algorithm{static_cast<std::uint8_t>(Algorithm::GainSharing)};

    void setAlgorithm(Algorithm a) noexcept {
        algorithm.store(static_cast<std::uint8_t>(a), std::memory_order_relaxed);
    }

    Algorithm getAlgorithm() const noexcept {
        return static_cast<Algorithm>(algorithm.load(std::memory_order_relaxed));
    }
};

static_assert(std::atomic<float>::is_always_lock_free);
static_assert(std::atomic<int>::is_always_lock_free);
static_assert(std::atomic<std::uint8_t>::is_always_lock_free);

} // namespace automixer::dsp

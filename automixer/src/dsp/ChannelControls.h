#pragma once

#include <atomic>
#include <cstdint>

#include "DspTypes.h"

namespace automixer::dsp
{

    // Lock-free per-channel controls: the UI/parameter thread writes, the audio
    // thread reads inside process(). All fields are relaxed atomics; a one-block
    // skew between threads is acceptable by design.
    struct ChannelControls
    {
        std::atomic<float> inputGainDb{0.0f};    // input trim, dB
        std::atomic<float> manualGainDb{0.0f};   // fixed target in Manual mode, dB
        std::atomic<float> priorityGainDb{0.0f}; // attenuation relief in Priority mode, dB (<= 0 dB effect)
        std::atomic<std::uint8_t> mode{static_cast<std::uint8_t>(ChannelMode::Auto)};

        void setMode(ChannelMode m) noexcept
        {
            mode.store(static_cast<std::uint8_t>(m), std::memory_order_relaxed);
        }

        ChannelMode getMode() const noexcept
        {
            return static_cast<ChannelMode>(mode.load(std::memory_order_relaxed));
        }
    };

    // Lock-free global controls (detector ballistics, masters, NOM limit).
    struct GlobalControls
    {
        std::atomic<float> thresholdOpenDb{-40.0f};  // gate opens at/above this envelope level
        std::atomic<float> thresholdCloseDb{-44.0f}; // gate closes at/below this (hysteresis band)
        std::atomic<float> attackMs{5.0f};
        std::atomic<float> releaseMs{120.0f};
        std::atomic<float> gainRampMs{30.0f}; // Dugan gain-sharing time constant
        std::atomic<float> masterPreDb{0.0f};
        std::atomic<float> masterPostDb{0.0f};
        std::atomic<int> maxNOM{4}; // clamp for shared attenuation
    };

    static_assert(std::atomic<float>::is_always_lock_free);
    static_assert(std::atomic<int>::is_always_lock_free);
    static_assert(std::atomic<std::uint8_t>::is_always_lock_free);

} // namespace automixer::dsp

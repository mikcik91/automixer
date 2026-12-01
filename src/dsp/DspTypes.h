#pragma once

#include <cmath>
#include <cstdint>

// All storage is pre-allocated in prepare(); nothing allocates or locks on
// the audio thread. See AutomixerEngine for the full real-time contract.
namespace automixer::dsp {

using Sample = float;

inline constexpr int kMaxChannels = 32;
inline constexpr int kMaxBanks    = 8;

// Bank assignment meaning "no automixer group": bypasses gain sharing
// (unity target, excluded from NOM counting).
inline constexpr int kNoBank = -1;

inline constexpr float kSilenceDb = -100.0f;

inline float dbToGain(float db) noexcept {
    return std::pow(10.0f, db / 20.0f);
}
inline float gainToDb(float gain) noexcept { // gain must be > 0
    return 20.0f * std::log10(gain);
}

enum class ChannelMode : std::uint8_t {
    Auto,    // gated; takes the shared NOM attenuation when open
    Manual,  // fixed manualGainDb target; excluded from NOM
    Mute,    // exact digital silence on output; excluded from NOM
    Solo,    // gated, passes at unity, excluded from NOM; any active solo
             // silences every non-soloed channel
    Priority // like Auto, with priorityGainDb relief from the shared
             // attenuation (clamped at 0 dB)
};

enum class Algorithm : std::uint8_t {
    GainSharing, // classic Dugan: per-channel gain = weighted envelope /
                 // bank envelope sum; constant unity system gain
    GatedNOM     // gated-open channels share -10log10(max(1, NOM)),
                 // gated-closed channels ramp to unity
};

} // namespace automixer::dsp

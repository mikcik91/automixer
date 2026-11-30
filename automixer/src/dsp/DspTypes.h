#pragma once

#include <cmath>
#include <cstdint>

namespace automixer::dsp
{

    using Sample = float;

    // Hard capacity limits. All per-channel / per-bank storage is pre-allocated
    // once, so N is only a runtime configuration value clamped to these caps;
    // nothing allocates on the audio thread, ever.
    inline constexpr int kMaxChannels = 32;
    inline constexpr int kMaxBanks = 8;

    // Bank assignment meaning "no automixer group": the channel bypasses gain
    // sharing entirely (unity target, excluded from NOM counting).
    inline constexpr int kNoBank = -1;

    inline constexpr float kSilenceDb = -100.0f;

    inline float dbToGain(float db) noexcept { return std::pow(10.0f, db / 20.0f); }
    inline float gainToDb(float gain) noexcept { return 20.0f * std::log10(gain); } // gain must be > 0

    // Channel operating mode.
    enum class ChannelMode : std::uint8_t
    {
        Auto,    // gated; takes the shared NOM attenuation when open
        Manual,  // fixed manualGainDb target; excluded from NOM
        Mute,    // exact digital silence on output; excluded from NOM
        Solo,    // gated, passes at unity, excluded from NOM; while any solo is
                 // active every non-soloed channel is silenced
        Priority // like Auto, but keeps priorityGainDb relief from the shared
                 // attenuation (clamped so the target never exceeds 0 dB)
    };

} // namespace automixer::dsp

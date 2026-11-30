#pragma once

#include "DspTypes.h"

namespace automixer::dsp
{

    // Dugan-style gain sharing for one channel: the channel's gain ramps with a
    // common time constant toward a shared target (NOM attenuation when gated
    // open, unity when closed), so the bus sum stays roughly constant as mics
    // come and go.
    //
    // Real-time safety: no allocation, no locks.
    class GainShare
    {
    public:
        void prepare(float sampleRate) noexcept;

        // Returns the gain to unity (0 dB).
        void reset() noexcept;

        void setTimeConstant(float rampMs) noexcept;

        // Ramps the current gain one sample toward targetGainDb and returns the
        // linear gain for that sample. Call exactly once per output sample.
        float nextGain(float targetGainDb) noexcept;

        float currentGainDb() const noexcept { return gainDb_; }

    private:
        float sampleRate_ = 48000.0f;
        float rampCoef_ = 0.0f; // one-pole coefficient toward the target
        float gainDb_ = 0.0f;   // current smoothed gain in dB
    };

} // namespace automixer::dsp

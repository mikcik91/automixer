#pragma once

#include "DspTypes.h"

namespace automixer::dsp {

// Dugan gain ramp for one channel: gain moves one-pole toward the target
// (NOM attenuation when open, unity when closed) so the bus sum stays
// roughly constant as mics come and go.
class GainShare {
  public:
    void prepare(float sampleRate) noexcept;
    void reset() noexcept;
    void setTimeConstant(float rampMs) noexcept;

    // One sample of the ramp; returns the linear gain for that sample.
    float nextGain(float targetGainDb) noexcept;

    float currentGainDb() const noexcept {
        return gainDb_;
    }

  private:
    float sampleRate_ = 48000.0f;
    float rampCoef_   = 0.0f;
    float gainDb_     = 0.0f;
};

} // namespace automixer::dsp

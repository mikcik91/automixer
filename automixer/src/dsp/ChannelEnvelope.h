#pragma once

#include "DspTypes.h"

namespace automixer::dsp {

// Per-channel RMS envelope follower with attack/release ballistics and a
// hysteresis gate.
class ChannelEnvelope {
  public:
    void prepare(float sampleRate) noexcept;
    void reset() noexcept;

    void setTimes(float attackMs, float releaseMs) noexcept;
    void setHysteresis(float openDb, float closeDb) noexcept; // closeDb <= openDb

    // Advances the detector over one block (input is not modified) and
    // returns the smoothed envelope level in dB. Non-finite samples are
    // ignored for detection.
    float process(const Sample* samples, int numSamples) noexcept;

    bool isOpen() const noexcept {
        return open_;
    }
    float rmsDb() const noexcept {
        return rmsDb_;
    }

  private:
    float sampleRate_  = 48000.0f;
    float attackCoef_  = 0.0f;
    float releaseCoef_ = 0.0f;
    float openDb_      = -40.0f;
    float closeDb_     = -44.0f;
    float rmsDb_       = kSilenceDb;
    bool  open_        = false;
};

} // namespace automixer::dsp

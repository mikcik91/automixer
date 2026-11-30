#pragma once

#include "DspTypes.h"

namespace automixer::dsp
{

    // Per-channel RMS envelope follower with attack/release ballistics and a
    // hysteresis gate (separate open/close thresholds).
    //
    // Real-time safety: no allocation, no locks. prepare() does the setup;
    // process() only touches members.
    class ChannelEnvelope
    {
    public:
        void prepare(float sampleRate) noexcept;
        void reset() noexcept;

        // Ballistics; safe to call every block from the audio thread.
        void setTimes(float attackMs, float releaseMs) noexcept;

        // Hysteresis thresholds in dB; closeDb must be <= openDb.
        void setHysteresis(float openDb, float closeDb) noexcept;

        // Advances the detector over one block (input is not modified) and
        // returns the smoothed envelope level in dB. Non-finite input samples
        // are ignored for detection, so NaN/Inf can never move the gate.
        float process(const Sample *samples, int numSamples) noexcept;

        bool isOpen() const noexcept { return open_; }
        float rmsDb() const noexcept { return rmsDb_; }

    private:
        float sampleRate_ = 48000.0f;
        float attackCoef_ = 0.0f;  // one-pole coefficient, rising
        float releaseCoef_ = 0.0f; // one-pole coefficient, falling
        float openDb_ = -40.0f;
        float closeDb_ = -44.0f;
        float rmsDb_ = kSilenceDb;
        bool open_ = false;
    };

} // namespace automixer::dsp

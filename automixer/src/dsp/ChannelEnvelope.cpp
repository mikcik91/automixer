#include "ChannelEnvelope.h"

#include <algorithm>
#include <cmath>

namespace automixer::dsp {

void ChannelEnvelope::prepare(float sampleRate) noexcept {
    sampleRate_ = (sampleRate > 0.0f && std::isfinite(sampleRate)) ? sampleRate : 48000.0f;
    setTimes(5.0f, 120.0f);
    setHysteresis(-40.0f, -44.0f);
    reset();
}

void ChannelEnvelope::reset() noexcept {
    rmsDb_ = kSilenceDb;
    open_  = false;
}

void ChannelEnvelope::setTimes(float attackMs, float releaseMs) noexcept {
    // Per-sample one-pole time constants; process() raises them to block size.
    const float tauAttackSamples  = 0.001f * std::max(attackMs, 0.01f) * sampleRate_;
    const float tauReleaseSamples = 0.001f * std::max(releaseMs, 0.01f) * sampleRate_;
    attackCoef_                   = std::exp(-1.0f / tauAttackSamples);
    releaseCoef_                  = std::exp(-1.0f / tauReleaseSamples);
}

void ChannelEnvelope::setHysteresis(float openDb, float closeDb) noexcept {
    openDb_  = openDb;
    closeDb_ = std::min(closeDb, openDb);
}

float ChannelEnvelope::process(const Sample* samples, int numSamples) noexcept {
    if (samples == nullptr || numSamples <= 0)
        return rmsDb_;

    // Block mean square; non-finite samples are excluded so NaN/Inf cannot
    // move the detector.
    double sumSquares = 0.0;
    int    counted    = 0;
    for (int i = 0; i < numSamples; ++i) {
        const float s = samples[i];
        if (std::isfinite(s)) {
            sumSquares += (double)s * (double)s;
            ++counted;
        }
    }

    float targetDb = kSilenceDb;
    if (counted > 0) {
        const float rms = std::sqrt((float)(sumSquares / (double)counted));
        if (rms > 1.0e-6f) // below -120 dBFS counts as silence
            targetDb = std::clamp(gainToDb(rms), kSilenceDb, 0.0f);
    }

    // One-pole toward the block level: attack on the rise, release on the fall.
    const float& coefPerSample = (targetDb > rmsDb_) ? attackCoef_ : releaseCoef_;
    const float  blockCoef     = std::pow(coefPerSample, (float)numSamples);
    rmsDb_                     = targetDb + blockCoef * (rmsDb_ - targetDb);

    if (rmsDb_ >= openDb_)
        open_ = true;
    else if (rmsDb_ <= closeDb_)
        open_ = false;

    return rmsDb_;
}

} // namespace automixer::dsp

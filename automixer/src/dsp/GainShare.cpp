#include "GainShare.h"

#include <algorithm>
#include <cmath>

namespace automixer::dsp {

void GainShare::prepare(float sampleRate) noexcept {
    sampleRate_ = (sampleRate > 0.0f && std::isfinite(sampleRate)) ? sampleRate : 48000.0f;
    setTimeConstant(30.0f);
    reset();
}

void GainShare::reset() noexcept {
    gainDb_ = 0.0f;
}

void GainShare::setTimeConstant(float rampMs) noexcept {
    const float tauSamples = 0.001f * std::max(rampMs, 0.01f) * sampleRate_;
    rampCoef_              = std::exp(-1.0f / tauSamples);
}

float GainShare::nextGain(float targetGainDb) noexcept {
    gainDb_ = targetGainDb + rampCoef_ * (gainDb_ - targetGainDb);
    return dbToGain(gainDb_);
}

} // namespace automixer::dsp

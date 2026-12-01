#pragma once

#include "ChannelControls.h"
#include "ChannelEnvelope.h"
#include "GainShare.h"

namespace automixer::dsp {

struct ChannelContext {
    float nomAttenuationDb = 0.0f; // shared attenuation of this channel's bank
    bool  anySoloActive    = false;

    // GainSharing algorithm: engine-computed proportional target for
    // Auto/Priority channels (priority weighting already applied).
    bool  useProportionalGain = false;
    float proportionalGainDb  = 0.0f;
};

// One input channel: trim -> detector -> Dugan gain, in place. The engine
// decides targets and NOM; this class owns the per-channel sample loop.
class ChannelProcessor {
  public:
    void prepare(float sampleRate) noexcept;
    void reset() noexcept;

    ChannelEnvelope& envelope() noexcept {
        return envelope_;
    }
    GainShare& gainShare() noexcept {
        return gainShare_;
    }
    const ChannelEnvelope& envelope() const noexcept {
        return envelope_;
    }
    const GainShare& gainShare() const noexcept {
        return gainShare_;
    }

    // Processes one block in place; returns the gate decision. Non-finite
    // input samples are sanitized to silence.
    bool process(Sample* samples, int numSamples, const ChannelControls& controls,
                 const ChannelContext& context) noexcept;

  private:
    ChannelEnvelope envelope_;
    GainShare       gainShare_;
};

} // namespace automixer::dsp

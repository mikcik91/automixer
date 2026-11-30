#pragma once

#include "ChannelControls.h"
#include "ChannelEnvelope.h"
#include "GainShare.h"

namespace automixer::dsp
{

    // Bus-wide context handed to every channel for one block.
    struct ChannelContext
    {
        float nomAttenuationDb = 0.0f; // shared attenuation of this channel's bank
        bool anySoloActive = false;
    };

    // One input channel: input trim, detector and Dugan gain ramp, applied in
    // place. The engine decides targets and NOM; this class owns per-channel
    // state and the sample loop.
    //
    // Real-time safety: no allocation, no locks; prepare() does the setup.
    class ChannelProcessor
    {
    public:
        void prepare(float sampleRate) noexcept;
        void reset() noexcept;

        ChannelEnvelope &envelope() noexcept { return envelope_; }
        GainShare &gainShare() noexcept { return gainShare_; }
        const ChannelEnvelope &envelope() const noexcept { return envelope_; }
        const GainShare &gainShare() const noexcept { return gainShare_; }

        // Processes one block in place: non-finite input samples are sanitized to
        // silence, then the input trim and automix gain are applied. Returns the
        // gate decision for this block.
        bool process(Sample *samples, int numSamples,
                     const ChannelControls &controls,
                     const ChannelContext &context) noexcept;

    private:
        ChannelEnvelope envelope_;
        GainShare gainShare_;
    };

} // namespace automixer::dsp

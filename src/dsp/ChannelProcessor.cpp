#include "ChannelProcessor.h"

#include <algorithm>
#include <cmath>

namespace automixer::dsp {

void ChannelProcessor::prepare(float sampleRate) noexcept {
    envelope_.prepare(sampleRate);
    gainShare_.prepare(sampleRate);
}

void ChannelProcessor::reset() noexcept {
    envelope_.reset();
    gainShare_.reset();
}

bool ChannelProcessor::process(Sample* samples, int numSamples, const ChannelControls& controls,
                               const ChannelContext& context) noexcept {
    if (samples == nullptr || numSamples <= 0)
        return envelope_.isOpen();

    for (int i = 0; i < numSamples; ++i)
        if (!std::isfinite(samples[i]))
            samples[i] = 0.0f;

    envelope_.process(samples, numSamples);

    if (controls.getMode() == ChannelMode::Mute) {
        for (int i = 0; i < numSamples; ++i)
            samples[i] = 0.0f;
        gainShare_.reset();
        return false;
    }

    // Gated-closed channels ramp to unity (classic Dugan); open ones take
    // the shared bank attenuation.
    float targetDb;
    switch (controls.getMode()) {
    case ChannelMode::Manual:
        targetDb = controls.manualGainDb.load(std::memory_order_relaxed);
        break;

    case ChannelMode::Solo:
        if (context.anySoloActive)
            targetDb = envelope_.isOpen() ? 0.0f : kSilenceDb;
        else
            targetDb = envelope_.isOpen() ? context.nomAttenuationDb : 0.0f;
        break;

    case ChannelMode::Priority:
        if (context.useProportionalGain)
            targetDb = context.proportionalGainDb;
        else
            targetDb =
                envelope_.isOpen()
                    ? std::min(0.0f, context.nomAttenuationDb +
                                         controls.priorityGainDb.load(std::memory_order_relaxed))
                    : 0.0f;
        break;

    case ChannelMode::Auto:
    default:
        targetDb = context.useProportionalGain
                       ? context.proportionalGainDb
                       : (envelope_.isOpen() ? context.nomAttenuationDb : 0.0f);
        break;
    }

    if (context.anySoloActive && controls.getMode() != ChannelMode::Solo)
        targetDb = kSilenceDb; // an active solo silences every non-soloed channel

    const float inputGain = dbToGain(controls.inputGainDb.load(std::memory_order_relaxed));
    for (int i = 0; i < numSamples; ++i)
        samples[i] *= inputGain * gainShare_.nextGain(targetDb);

    return envelope_.isOpen();
}

} // namespace automixer::dsp

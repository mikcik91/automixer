#include "AutomixerEngine.h"

#include <algorithm>

namespace automixer::dsp {

void AutomixerEngine::prepare(int numChannels, float sampleRate) noexcept {
    numChannels_ = std::clamp(numChannels, 1, kMaxChannels);
    for (auto& p : processors_)
        p.prepare(sampleRate);
    for (auto& b : banks_)
        b.reset();
}

void AutomixerEngine::reset() noexcept {
    for (auto& p : processors_)
        p.reset();
    for (auto& b : banks_)
        b.reset();
}

ChannelControls& AutomixerEngine::channelControls(int index) noexcept {
    return controls_[(size_t)std::clamp(index, 0, kMaxChannels - 1)];
}

GlobalControls& AutomixerEngine::globalControls() noexcept {
    return globals_;
}

void AutomixerEngine::setBank(int channelIndex, int bank) noexcept {
    const size_t idx = (size_t)std::clamp(channelIndex, 0, kMaxChannels - 1);
    bankOf_[idx]     = (std::int8_t)((bank >= 0 && bank < kMaxBanks) ? bank : kNoBank);
}

int AutomixerEngine::bank(int channelIndex) const noexcept {
    return (int)bankOf_[(size_t)std::clamp(channelIndex, 0, kMaxChannels - 1)];
}

void AutomixerEngine::process(Sample* const* channelBuffers, int numSamples) noexcept {
    const int n = numChannels_;
    if (channelBuffers == nullptr || n <= 0 || numSamples <= 0)
        return;

    const float openDb = globals_.thresholdOpenDb.load(std::memory_order_relaxed);
    const float closeDb =
        std::min(globals_.thresholdCloseDb.load(std::memory_order_relaxed), openDb);
    const float attackMs  = globals_.attackMs.load(std::memory_order_relaxed);
    const float releaseMs = globals_.releaseMs.load(std::memory_order_relaxed);
    const float rampMs    = globals_.gainRampMs.load(std::memory_order_relaxed);
    const float preGain   = dbToGain(globals_.masterPreDb.load(std::memory_order_relaxed));
    const float postGain  = dbToGain(globals_.masterPostDb.load(std::memory_order_relaxed));
    const int   maxNOM    = std::max(1, globals_.maxNOM.load(std::memory_order_relaxed));

    bool anySolo = false;
    for (int c = 0; c < n; ++c)
        if (controls_[(size_t)c].getMode() == ChannelMode::Solo)
            anySolo = true;

    // Detectors first, so gate states are current for NOM counting.
    for (int c = 0; c < n; ++c) {
        auto& env = processors_[(size_t)c].envelope();
        env.setTimes(attackMs, releaseMs);
        env.setHysteresis(openDb, closeDb);
        env.process(channelBuffers[c], numSamples);
    }

    int openCount[kMaxBanks] = {};
    for (int c = 0; c < n; ++c) {
        const ChannelMode mode = controls_[(size_t)c].getMode();
        const int         b    = (int)bankOf_[(size_t)c];
        if (b != kNoBank && (mode == ChannelMode::Auto || mode == ChannelMode::Priority) &&
            processors_[(size_t)c].envelope().isOpen()) {
            ++openCount[b];
        }
    }

    float bankAtt[kMaxBanks];
    for (int b = 0; b < kMaxBanks; ++b) {
        banks_[(size_t)b].update(openCount[b], maxNOM);
        bankAtt[b] = NomCounter::attenuationDb(banks_[(size_t)b].value());
    }

    // GainSharing: per-bank proportional targets from the smoothed
    // envelopes of gated-open channels; priority weighting scales a
    // channel's share. Closed channels fall through to the gate path
    // (ramp to unity), keeping the silent-system gain at unity.
    const bool proportional      = globals_.getAlgorithm() == Algorithm::GainSharing;
    float      envSum[kMaxBanks] = {};
    float      envWeight[kMaxChannels];
    for (int c = 0; c < n; ++c) {
        const ChannelMode mode = controls_[(size_t)c].getMode();
        const int         b    = (int)bankOf_[(size_t)c];
        float             w    = 0.0f;
        if (proportional && b != kNoBank &&
            (mode == ChannelMode::Auto || mode == ChannelMode::Priority) &&
            processors_[(size_t)c].envelope().isOpen()) {
            w = dbToGain(processors_[(size_t)c].envelope().rmsDb());
            if (mode == ChannelMode::Priority)
                w *= dbToGain(controls_[(size_t)c].priorityGainDb.load(std::memory_order_relaxed));
        }
        envWeight[c] = w;
        if (b != kNoBank)
            envSum[b] += w;
    }

    for (int c = 0; c < n; ++c) {
        ChannelContext ctx;
        const int      b     = (int)bankOf_[(size_t)c];
        ctx.nomAttenuationDb = (b == kNoBank) ? 0.0f : bankAtt[b];
        ctx.anySoloActive    = anySolo;
        if (proportional && envWeight[c] > 0.0f && b != kNoBank) {
            const float share       = envSum[b] > 1e-9f ? envWeight[c] / envSum[b] : 1.0f;
            ctx.proportionalGainDb  = std::max(kSilenceDb, gainToDb(share));
            ctx.useProportionalGain = true;
        }

        Sample* buf = channelBuffers[c];
        processors_[(size_t)c].process(buf, numSamples, controls_[(size_t)c], ctx);

        if (preGain != 1.0f || postGain != 1.0f)
            for (int i = 0; i < numSamples; ++i)
                buf[i] *= preGain * postGain;
    }
}

float AutomixerEngine::rmsDb(int channel) const noexcept {
    if (channel < 0 || channel >= numChannels_)
        return kSilenceDb;
    return processors_[(size_t)channel].envelope().rmsDb();
}

float AutomixerEngine::gainDb(int channel) const noexcept {
    if (channel < 0 || channel >= numChannels_)
        return 0.0f;
    return processors_[(size_t)channel].gainShare().currentGainDb();
}

bool AutomixerEngine::gateOpen(int channel) const noexcept {
    if (channel < 0 || channel >= numChannels_)
        return false;
    return processors_[(size_t)channel].envelope().isOpen();
}

int AutomixerEngine::nom(int bankIndex) const noexcept {
    if (bankIndex < 0 || bankIndex >= kMaxBanks)
        return 0;
    return banks_[(size_t)bankIndex].value();
}

} // namespace automixer::dsp

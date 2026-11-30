#pragma once

#include <algorithm>
#include <cmath>

#include "dsp/AutomixerEngine.h"

namespace testutil {

using automixer::dsp::AutomixerEngine;
using automixer::dsp::Sample;

constexpr int   kBlock = 128;
constexpr float kRate  = 48000.0f;

inline void fillSine(Sample* buf, int n, float amp) {
    for (int i = 0; i < n; ++i)
        buf[i] = amp * std::sin(0.125f * (float)i);
}

// Runs `blocks` blocks, refilling every channel buffer from `amps` each block
// (engine processing is in place, so inputs must be refreshed per block).
// amp == 0 means silence.
inline void run(AutomixerEngine& engine, Sample* const* bufs, int blocks, const float* amps) {
    for (int b = 0; b < blocks; ++b) {
        for (int c = 0; c < engine.numChannels(); ++c) {
            if (amps[c] > 0.0f)
                fillSine(bufs[c], kBlock, amps[c]);
            else
                std::fill(bufs[c], bufs[c] + kBlock, 0.0f);
        }
        engine.process(bufs, kBlock);
    }
}

// Amplitude of a sine whose RMS is `rmsDb` dBFS.
inline float ampForRms(float rmsDb) {
    return std::sqrt(2.0f) * std::pow(10.0f, rmsDb / 20.0f);
}

} // namespace testutil

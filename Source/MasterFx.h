#pragma once

#include <array>
#include <atomic>
#include <cmath>

#include <juce_dsp/juce_dsp.h>

// Stereo master EQ: low shelf (120 Hz), parametric mid peak (1 kHz, Q 0.7),
// high shelf (8 kHz). Coefficients are recomputed only when the matching
// gain value changes. prepare()/process() run on the audio thread; the gain
// and bypass atomics are written from the parameter thread.
class MasterEq {
  public:
    using Stereo = juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,
                                                  juce::dsp::IIR::Coefficients<float>>;

    void prepare(const juce::dsp::ProcessSpec& spec) {
        sampleRate = spec.sampleRate;
        for (auto& f : filters)
            f.prepare(spec);
        lastGainDb.fill(std::nanf(""));
    }

    void process(juce::dsp::AudioBlock<float> block) {
        if (bypass.load(std::memory_order_relaxed))
            return;
        updateCoefficients();
        for (auto& f : filters)
            f.process(juce::dsp::ProcessContextReplacing<float>(block));
    }

    // Assigned once by the processor at construction.
    std::array<std::atomic<float>*, 3> gainDb{};
    std::atomic<bool>                  bypass{false};

  private:
    void updateCoefficients() {
        for (size_t i = 0; i < 3; ++i) {
            const float g = gainDb[i]->load(std::memory_order_relaxed);
            if (g == lastGainDb[i])
                continue;
            lastGainDb[i]       = g;
            const float gainLin = juce::Decibels::decibelsToGain(g);
            switch (i) {
            case 0:
                *filters[0].state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(
                    sampleRate, 120.0f, 0.707f, gainLin);
                break;
            case 1:
                *filters[1].state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(
                    sampleRate, 1000.0f, 0.707f, gainLin);
                break;
            case 2:
                *filters[2].state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
                    sampleRate, 8000.0f, 0.707f, gainLin);
                break;
            }
        }
    }

    std::array<Stereo, 3> filters;
    std::array<float, 3>  lastGainDb{std::nanf(""), std::nanf(""), std::nanf("")};
    double                sampleRate = 48000.0;
};

// Stereo master compressor with post make-up gain. juce::dsp::Compressor has
// no make-up stage, so the gain is applied by a separate Gain processor.
// Parameter atomics are written from the parameter thread; process() runs on
// the audio thread.
class MasterCompressor {
  public:
    void prepare(const juce::dsp::ProcessSpec& spec) {
        compressor.prepare(spec);
        makeupGain.prepare(spec);
    }

    void process(juce::dsp::AudioBlock<float> block) {
        if (bypass.load(std::memory_order_relaxed))
            return;
        compressor.setThreshold(thresholdDb->load(std::memory_order_relaxed));
        compressor.setRatio(ratio->load(std::memory_order_relaxed));
        compressor.setAttack(attackMs->load(std::memory_order_relaxed));
        compressor.setRelease(releaseMs->load(std::memory_order_relaxed));
        compressor.process(juce::dsp::ProcessContextReplacing<float>(block));

        makeupGain.setGainLinear(
            juce::Decibels::decibelsToGain(makeupDb->load(std::memory_order_relaxed)));
        makeupGain.process(juce::dsp::ProcessContextReplacing<float>(block));
    }

    // Assigned once by the processor at construction.
    std::atomic<float>* thresholdDb = nullptr;
    std::atomic<float>* ratio       = nullptr;
    std::atomic<float>* attackMs    = nullptr;
    std::atomic<float>* releaseMs   = nullptr;
    std::atomic<float>* makeupDb    = nullptr;
    std::atomic<bool>   bypass{false};

  private:
    juce::dsp::Compressor<float> compressor;
    juce::dsp::Gain<float>       makeupGain;
};

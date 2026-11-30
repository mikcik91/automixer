#pragma once

#include <array>
#include <cstdint>

#include "ChannelProcessor.h"
#include "NomCounter.h"

namespace automixer::dsp
{

    // N-channel Dugan-style automixer with bank grouping. Pure C++20: no JUCE,
    // no UI, no AudioProcessor dependencies.
    //
    // Signal flow per block, in place, per channel:
    //   input -> input trim -> [detector + hysteresis + state] -> Dugan gain
    //         -> masterPre -> masterPost
    //
    // Real-time contract:
    //   - prepare() is the only setup/allocation point; call it from a
    //     non-real-time thread. numChannels is clamped to [1, kMaxChannels].
    //   - process() is allocation- and lock-free; it reads controls through
    //     relaxed atomics, so the UI thread may write them concurrently.
    //   - reset() is real-time safe (state writes only).
    class AutomixerEngine
    {
    public:
        void prepare(int numChannels, float sampleRate) noexcept;
        void reset() noexcept;

        // Lock-free control blocks (UI thread writes, audio thread reads).
        ChannelControls &channelControls(int index) noexcept;
        GlobalControls &globalControls() noexcept;

        // Bank grouping: bank in [0, kMaxBanks) or kNoBank. Channels without a
        // bank bypass gain sharing (unity target, excluded from NOM counting).
        void setBank(int channelIndex, int bank) noexcept;
        int bank(int channelIndex) const noexcept;

        // Processes numSamples frames in place. channelBuffers[c] must hold at
        // least numSamples samples for every c in [0, numChannels()).
        void process(Sample *const *channelBuffers, int numSamples) noexcept;

        int numChannels() const noexcept { return numChannels_; }

        // Meters. Plain reads; poll from the UI thread and accept a tiny skew,
        // or snapshot under your own synchronization in the wrapper layer.
        float rmsDb(int channel) const noexcept;
        float gainDb(int channel) const noexcept;
        bool gateOpen(int channel) const noexcept;
        int nom(int bankIndex) const noexcept;

    private:
        std::array<ChannelProcessor, kMaxChannels> processors_{};
        std::array<ChannelControls, kMaxChannels> controls_{};
        std::array<std::int8_t, kMaxChannels> bankOf_{}; // kNoBank-encoded
        std::array<NomCounter, kMaxBanks> banks_{};
        GlobalControls globals_;
        int numChannels_ = 0;
    };

} // namespace automixer::dsp

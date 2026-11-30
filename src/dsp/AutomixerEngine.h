#pragma once

#include <array>
#include <cstdint>

#include "ChannelProcessor.h"
#include "NomCounter.h"

namespace automixer::dsp {

// N-channel Dugan-style automixer with bank grouping.
//
// Real-time contract: prepare() is the only allocation/setup point (call it
// off the audio thread); process() and reset() are allocation- and
// lock-free. Controls are relaxed atomics, safe to write from the UI thread
// during process(). Buffers are processed in place — treat the contents as
// scratch input.
class AutomixerEngine {
  public:
    void prepare(int   numChannels,
                 float sampleRate) noexcept; // numChannels clamped to [1, kMaxChannels]
    void reset() noexcept;

    ChannelControls& channelControls(int index) noexcept;
    GlobalControls&  globalControls() noexcept;

    // bank in [0, kMaxBanks) or kNoBank.
    void setBank(int channelIndex, int bank) noexcept;
    int  bank(int channelIndex) const noexcept;

    void process(Sample* const* channelBuffers, int numSamples) noexcept;

    int numChannels() const noexcept {
        return numChannels_;
    }

    // Meters; plain reads, safe to poll from the UI thread.
    float rmsDb(int channel) const noexcept;
    float gainDb(int channel) const noexcept;
    bool  gateOpen(int channel) const noexcept;
    int   nom(int bankIndex) const noexcept;

  private:
    std::array<ChannelProcessor, kMaxChannels> processors_{};
    std::array<ChannelControls, kMaxChannels>  controls_{};
    std::array<std::int8_t, kMaxChannels>      bankOf_{};
    std::array<NomCounter, kMaxBanks>          banks_{};
    GlobalControls                             globals_;
    int                                        numChannels_ = 0;
};

} // namespace automixer::dsp

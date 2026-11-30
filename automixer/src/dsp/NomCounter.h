#pragma once

#include "DspTypes.h"

namespace automixer::dsp
{

    // Gated-NOM bookkeeping for one bank.
    //
    // NOM = number of currently gated-open Auto/Priority channels in the bank,
    // clamped to maxNOM (Max NOM). The shared attenuation is
    // -10 * log10(max(1, NOM)): 0 dB (unity) for NOM <= 1, -10 dB for NOM = 10.
    class NomCounter
    {
    public:
        void reset() noexcept { nom_ = 1; }

        // openCount: channels in this bank gated open this block.
        // maxNOM is clamped to at least 1. Returns the NOM used for this block.
        int update(int openCount, int maxNOM) noexcept;

        int value() const noexcept { return nom_; }

        static float attenuationDb(int nom) noexcept;

    private:
        int nom_ = 1;
    };

} // namespace automixer::dsp

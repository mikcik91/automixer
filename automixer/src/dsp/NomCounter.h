#pragma once

#include "DspTypes.h"

namespace automixer::dsp {

// Gated NOM for one bank: NOM = gated-open Auto/Priority channels, clamped
// to maxNOM; shared attenuation is -10 * log10(max(1, NOM)).
class NomCounter {
  public:
    void reset() noexcept {
        nom_ = 1;
    }

    int update(int openCount, int maxNOM) noexcept;
    int value() const noexcept {
        return nom_;
    }

    static float attenuationDb(int nom) noexcept;

  private:
    int nom_ = 1;
};

} // namespace automixer::dsp

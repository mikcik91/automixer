#include "NomCounter.h"

#include <algorithm>
#include <cmath>

namespace automixer::dsp {

int NomCounter::update(int openCount, int maxNOM) noexcept {
    const int limit = std::max(1, maxNOM);
    nom_            = std::clamp(openCount, 1, limit);
    return nom_;
}

float NomCounter::attenuationDb(int nom) noexcept {
    if (nom <= 1)
        return 0.0f;
    return -10.0f * std::log10((float)nom);
}

} // namespace automixer::dsp

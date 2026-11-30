#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>

#include "dsp/NomCounter.h"

using automixer::dsp::NomCounter;

TEST_CASE("attenuation is -10log10(max(1, NOM))", "[nom]") {
    CHECK(NomCounter::attenuationDb(0) == 0.0f);
    CHECK(NomCounter::attenuationDb(1) == 0.0f);
    CHECK(NomCounter::attenuationDb(2) == Catch::Approx(-10.0f * std::log10(2.0f)));
    CHECK(NomCounter::attenuationDb(4) == Catch::Approx(-6.0206f).margin(1e-3));
    CHECK(NomCounter::attenuationDb(10) == Catch::Approx(-10.0f).margin(1e-4));
    CHECK(NomCounter::attenuationDb(-5) == 0.0f);
}

TEST_CASE("update clamps NOM to [1, maxNOM]", "[nom]") {
    NomCounter nom;
    CHECK(nom.value() == 1);

    CHECK(nom.update(0, 4) == 1);
    CHECK(nom.update(1, 4) == 1);
    CHECK(nom.update(3, 4) == 3);
    CHECK(nom.update(9, 4) == 4);
    CHECK(nom.update(5, 0) == 1);
    CHECK(nom.update(-3, 4) == 1);

    nom.reset();
    CHECK(nom.value() == 1);
}

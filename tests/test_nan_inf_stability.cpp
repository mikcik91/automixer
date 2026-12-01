#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <limits>

#include "test_helpers.h"

using namespace automixer::dsp;
using namespace testutil;

TEST_CASE("digital silence keeps the gate closed and output silent", "[nan-inf]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);

    Sample      buf0[kBlock] = {}, buf1[kBlock] = {};
    Sample*     bufs[] = {buf0, buf1};
    const float amps[] = {0.0f, 0.0f};

    run(engine, bufs, 10, amps);

    CHECK(engine.rmsDb(0) == kSilenceDb);
    CHECK_FALSE(engine.gateOpen(0));
    CHECK(engine.nom(0) == 1);
    for (int i = 0; i < kBlock; ++i) {
        CHECK(buf0[i] == 0.0f);
        CHECK(buf1[i] == 0.0f);
    }
}

TEST_CASE("NaN samples never propagate to output or meters", "[nan-inf]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);

    Sample      buf[kBlock];
    Sample*     bufs[] = {buf};
    const float amps[] = {0.4f};

    for (int b = 0; b < 10; ++b) {
        fillSine(buf, kBlock, amps[0]);
        for (int i = 0; i < kBlock; i += 16)
            buf[i] = std::numeric_limits<float>::quiet_NaN();
        engine.process(bufs, kBlock);

        for (int i = 0; i < kBlock; ++i)
            REQUIRE(std::isfinite(buf[i]));
        REQUIRE(std::isfinite(engine.rmsDb(0)));
        REQUIRE(std::isfinite(engine.gainDb(0)));
    }

    // The finite 15/16 of the signal still drives the gate open.
    CHECK(engine.gateOpen(0));
}

TEST_CASE("Inf samples are sanitized to silence", "[nan-inf]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);

    Sample      buf[kBlock];
    Sample*     bufs[] = {buf};
    const float amps[] = {0.4f};

    for (int b = 0; b < 10; ++b) {
        fillSine(buf, kBlock, amps[0]);
        for (int i = 0; i < kBlock; i += 32)
            buf[i] = std::numeric_limits<float>::infinity();
        engine.process(bufs, kBlock);

        for (int i = 0; i < kBlock; ++i)
            REQUIRE(std::isfinite(buf[i]));
        REQUIRE(std::isfinite(engine.rmsDb(0)));
    }
}

TEST_CASE("pure NaN input decays to silence, no stuck gate", "[nan-inf]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);

    Sample      buf[kBlock];
    Sample*     bufs[] = {buf};
    const float amps[] = {0.4f};
    run(engine, bufs, 20, amps);
    REQUIRE(engine.gateOpen(0));

    for (int b = 0; b < 30; ++b) {
        for (int i = 0; i < kBlock; ++i)
            buf[i] = std::numeric_limits<float>::quiet_NaN();
        engine.process(bufs, kBlock);
    }

    // All-NaN blocks read as silence: gate closes, gain ramps to unity.
    CHECK_FALSE(engine.gateOpen(0));
    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));
    for (int i = 0; i < kBlock; ++i)
        REQUIRE(std::isfinite(buf[i]));
}

TEST_CASE("NOM=0 (nothing open) passes unity, no attenuation kick", "[nan-inf]") {
    AutomixerEngine engine;
    engine.prepare(3, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);

    Sample      buf0[kBlock], buf1[kBlock], buf2[kBlock];
    Sample*     bufs[] = {buf0, buf1, buf2};
    const float amps[] = {ampForRms(-60.0f), ampForRms(-60.0f), 0.0f};

    run(engine, bufs, 20, amps);

    CHECK(engine.nom(0) == 1);
    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));
    CHECK(engine.gainDb(1) == Catch::Approx(0.0f).margin(0.05f));
}

TEST_CASE("meters stay finite at 0 dBFS with max settings", "[nan-inf]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.globalControls().attackMs.store(0.01f);
    engine.globalControls().releaseMs.store(0.01f);
    engine.globalControls().gainRampMs.store(0.01f);

    Sample      buf0[kBlock], buf1[kBlock];
    Sample*     bufs[] = {buf0, buf1};
    const float amps[] = {1.0f, 1.0f};

    run(engine, bufs, 50, amps);

    CHECK(std::isfinite(engine.rmsDb(0)));
    CHECK(std::isfinite(engine.gainDb(0)));
    CHECK(engine.rmsDb(0) <= 0.0f);
    CHECK(engine.rmsDb(0) >= kSilenceDb);
}

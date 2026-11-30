#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cstring>

#include "test_helpers.h"

using namespace automixer::dsp;
using namespace testutil;

TEST_CASE("open Auto channel at NOM=1 passes bit-exact unity", "[unity]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);

    Sample      buf[kBlock];
    Sample*     bufs[] = {buf};
    const float amps[] = {0.5f};

    run(engine, bufs, 20, amps);
    REQUIRE(engine.gateOpen(0));
    REQUIRE(engine.nom(0) == 1);

    fillSine(buf, kBlock, 0.5f);
    Sample expected[kBlock];
    std::memcpy(expected, buf, sizeof(expected));

    engine.process(bufs, kBlock);

    for (int i = 0; i < kBlock; ++i)
        REQUIRE(buf[i] == expected[i]);
}

TEST_CASE("silence passes through unchanged with gate closed", "[unity]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);

    Sample      buf0[kBlock] = {}, buf1[kBlock] = {};
    Sample*     bufs[] = {buf0, buf1};
    const float amps[] = {0.0f, 0.0f};

    run(engine, bufs, 10, amps);

    for (int i = 0; i < kBlock; ++i) {
        CHECK(buf0[i] == 0.0f);
        CHECK(buf1[i] == 0.0f);
    }
    CHECK_FALSE(engine.gateOpen(0));
    CHECK(engine.nom(0) == 1); // NOM floor, attenuation 0
    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));
}

TEST_CASE("sub-threshold signal is not attenuated (closed = unity)", "[unity]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);

    Sample      buf[kBlock];
    Sample*     bufs[] = {buf};
    const float amps[] = {ampForRms(-60.0f)}; // well below the -44 dB close threshold

    run(engine, bufs, 20, amps);

    CHECK_FALSE(engine.gateOpen(0));
    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));

    fillSine(buf, kBlock, amps[0]);
    Sample expected[kBlock];
    std::memcpy(expected, buf, sizeof(expected));
    engine.process(bufs, kBlock);
    for (int i = 0; i < kBlock; ++i)
        REQUIRE(buf[i] == expected[i]);
}

TEST_CASE("0 dBFS input stays unity, no gain boost", "[unity]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);

    Sample      buf[kBlock];
    Sample*     bufs[] = {buf};
    const float amps[] = {1.0f};

    run(engine, bufs, 20, amps);

    CHECK(engine.gateOpen(0));
    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));

    fillSine(buf, kBlock, 1.0f);
    engine.process(bufs, kBlock);
    float peak = 0.0f;
    for (int i = 0; i < kBlock; ++i)
        peak = std::max(peak, std::abs(buf[i]));
    CHECK(peak <= 1.0f + 1e-6f);
}

TEST_CASE("input trim scales the signal", "[unity]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);
    engine.channelControls(0).inputGainDb.store(-6.0206f); // ~0.5x

    Sample      buf[kBlock];
    Sample*     bufs[] = {buf};
    const float amps[] = {0.5f};

    run(engine, bufs, 20, amps);

    fillSine(buf, kBlock, 0.5f);
    engine.process(bufs, kBlock);
    for (int i = 0; i < kBlock; ++i)
        REQUIRE(buf[i] == Catch::Approx(0.25f * std::sin(0.125f * (float)i)).margin(1e-4f));
}

TEST_CASE("0 dB masters are transparent", "[unity]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);
    engine.globalControls().masterPreDb.store(0.0f);
    engine.globalControls().masterPostDb.store(0.0f);

    Sample      buf[kBlock];
    Sample*     bufs[] = {buf};
    const float amps[] = {0.5f};

    run(engine, bufs, 5, amps);

    fillSine(buf, kBlock, 0.5f);
    engine.process(bufs, kBlock);
    for (int i = 0; i < kBlock; ++i)
        REQUIRE(buf[i] == Catch::Approx(0.5f * std::sin(0.125f * (float)i)).margin(1e-6f));
}

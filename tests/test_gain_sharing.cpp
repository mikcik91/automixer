#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>

#include "test_helpers.h"

using namespace automixer::dsp;
using namespace testutil;

TEST_CASE("N open channels share -10log10(N)", "[sharing]") {
    for (const int nOpen : {2, 3, 4}) {
        AutomixerEngine engine;
        engine.prepare(4, kRate);
        engine.globalControls().setAlgorithm(Algorithm::GatedNOM);

        Sample      storage[4][kBlock];
        Sample*     bufs[] = {storage[0], storage[1], storage[2], storage[3]};
        const float amps[] = {0.5f, 0.5f, nOpen > 2 ? 0.5f : 0.0f, nOpen > 3 ? 0.5f : 0.0f};

        run(engine, bufs, 200, amps);

        const float expected = -10.0f * std::log10((float)nOpen);
        CHECK(engine.nom(0) == nOpen);
        for (int c = 0; c < nOpen; ++c)
            CHECK(engine.gainDb(c) == Catch::Approx(expected).margin(0.05f));
    }
}

TEST_CASE("all open channels receive the same gain", "[sharing]") {
    AutomixerEngine engine;
    engine.prepare(4, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);

    Sample      storage[4][kBlock];
    Sample*     bufs[] = {storage[0], storage[1], storage[2], storage[3]};
    const float amps[] = {0.5f, 0.5f, 0.5f, 0.5f};

    run(engine, bufs, 200, amps);

    for (int c = 1; c < 4; ++c)
        CHECK(engine.gainDb(c) == engine.gainDb(0));
}

TEST_CASE("Max NOM clamps the shared attenuation", "[sharing]") {
    AutomixerEngine engine;
    engine.prepare(4, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);
    engine.globalControls().maxNOM.store(2);

    Sample      storage[4][kBlock];
    Sample*     bufs[] = {storage[0], storage[1], storage[2], storage[3]};
    const float amps[] = {0.5f, 0.5f, 0.5f, 0.5f};

    run(engine, bufs, 200, amps);

    const float expected = -10.0f * std::log10(2.0f);
    CHECK(engine.nom(0) == 2);
    for (int c = 0; c < 4; ++c)
        CHECK(engine.gainDb(c) == Catch::Approx(expected).margin(0.05f));
}

TEST_CASE("gated-closed channel ramps to unity while others attenuate", "[sharing]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);

    Sample      storage[2][kBlock];
    Sample*     bufs[] = {storage[0], storage[1]};
    const float amps[] = {0.5f, ampForRms(-60.0f)}; // ch1 stays below the close threshold

    run(engine, bufs, 200, amps);

    CHECK(engine.nom(0) == 1);
    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));
    CHECK(engine.gainDb(1) == Catch::Approx(0.0f).margin(0.05f));
}

TEST_CASE("banks keep independent NOM and attenuation", "[sharing]") {
    AutomixerEngine engine;
    engine.prepare(4, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);
    engine.setBank(0, 0);
    engine.setBank(1, 0);
    engine.setBank(2, 1);
    engine.setBank(3, 1);

    Sample      storage[4][kBlock];
    Sample*     bufs[] = {storage[0], storage[1], storage[2], storage[3]};
    const float amps[] = {0.5f, 0.5f, 0.5f, 0.0f}; // bank0: 2 open, bank1: 1 open

    run(engine, bufs, 200, amps);

    const float att2 = -10.0f * std::log10(2.0f);
    CHECK(engine.nom(0) == 2);
    CHECK(engine.nom(1) == 1);
    CHECK(engine.gainDb(0) == Catch::Approx(att2).margin(0.05f));
    CHECK(engine.gainDb(1) == Catch::Approx(att2).margin(0.05f));
    CHECK(engine.gainDb(2) == Catch::Approx(0.0f).margin(0.05f));
}

TEST_CASE("kNoBank channel bypasses gain sharing", "[sharing]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);
    engine.setBank(1, kNoBank);

    Sample      storage[2][kBlock];
    Sample*     bufs[] = {storage[0], storage[1]};
    const float amps[] = {0.5f, 0.5f};

    run(engine, bufs, 200, amps);

    CHECK(engine.nom(0) == 1); // kNoBank channel not counted
    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));
    CHECK(engine.gainDb(1) == Catch::Approx(0.0f).margin(0.05f));
}

TEST_CASE("gain ramps smoothly toward the target, no jumps", "[sharing]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);

    Sample      storage[2][kBlock];
    Sample*     bufs[] = {storage[0], storage[1]};
    const float amps[] = {0.5f, 0.5f};

    const float target   = -10.0f * std::log10(2.0f);
    float       previous = 0.0f;
    for (int b = 0; b < 200; ++b) {
        for (auto* buf : storage)
            fillSine(buf, kBlock, amps[0]);
        engine.process(bufs, kBlock);

        const float g = engine.gainDb(0);
        REQUIRE(g <= previous + 1e-4); // never rises toward the target
        REQUIRE(g >= target - 0.5f);   // never overshoots the floor
        previous = g;
    }
    REQUIRE(previous == Catch::Approx(target).margin(0.05f));
}

TEST_CASE("proportional sharing: equal speakers split the gain, sum stays unity",
          "[sharing][dugan]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);

    Sample      storage[2][kBlock];
    Sample*     bufs[] = {storage[0], storage[1]};
    const float amps[] = {0.5f, 0.5f};

    run(engine, bufs, 200, amps);

    const float expected = 20.0f * std::log10(1.0f / 2.0f); // -6.02 dB each
    CHECK(engine.gainDb(0) == Catch::Approx(expected).margin(0.05f));
    CHECK(engine.gainDb(1) == Catch::Approx(expected).margin(0.05f));

    // Two identical sines at half gain reassemble the input exactly.
    double acc = 0.0;
    for (int i = 0; i < kBlock; ++i) {
        const float s = storage[0][i] + storage[1][i];
        acc += (double)s * s;
    }
    const float sumRms = (float)std::sqrt(acc / kBlock);
    CHECK(sumRms == Catch::Approx(0.5f * std::sqrt(0.5f)).margin(0.02f));
}

TEST_CASE("proportional sharing: lone speaker passes at unity", "[sharing][dugan]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);

    Sample      storage[2][kBlock];
    Sample*     bufs[] = {storage[0], storage[1]};
    const float amps[] = {0.5f, 0.0f};

    run(engine, bufs, 200, amps);

    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));
}

TEST_CASE("proportional sharing: priority weighting shifts the split, sum stays unity",
          "[sharing][dugan]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.channelControls(0).setMode(ChannelMode::Priority);
    engine.channelControls(0).priorityGainDb.store(6.0206f); // envelope weight x2

    Sample      storage[2][kBlock];
    Sample*     bufs[] = {storage[0], storage[1]};
    const float amps[] = {0.5f, 0.5f};

    run(engine, bufs, 200, amps);

    CHECK(engine.gainDb(0) == Catch::Approx(20.0f * std::log10(2.0f / 3.0f)).margin(0.05f));
    CHECK(engine.gainDb(1) == Catch::Approx(20.0f * std::log10(1.0f / 3.0f)).margin(0.05f));

    const float sumGain =
        std::pow(10.0f, engine.gainDb(0) / 20.0f) + std::pow(10.0f, engine.gainDb(1) / 20.0f);
    CHECK(sumGain == Catch::Approx(1.0f).margin(0.01f));
}

TEST_CASE("gated NOM mode keeps -10log10(N) attenuation when selected", "[sharing][nom]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);

    Sample      storage[2][kBlock];
    Sample*     bufs[] = {storage[0], storage[1]};
    const float amps[] = {0.5f, 0.5f};

    run(engine, bufs, 200, amps);

    CHECK(engine.nom(0) == 2);
    CHECK(engine.gainDb(0) == Catch::Approx(-10.0f * std::log10(2.0f)).margin(0.05f));
    CHECK(engine.gainDb(1) == Catch::Approx(-10.0f * std::log10(2.0f)).margin(0.05f));
}

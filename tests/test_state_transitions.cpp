#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>

#include "test_helpers.h"

using namespace automixer::dsp;
using namespace testutil;

// Default hysteresis: open at -40 dB, close at -44 dB RMS.

TEST_CASE("gate opens above the open threshold", "[states]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);

    Sample      buf[kBlock];
    Sample*     bufs[] = {buf};
    const float amps[] = {0.5f}; // -9 dBFS RMS

    CHECK_FALSE(engine.gateOpen(0));
    run(engine, bufs, 20, amps);
    CHECK(engine.gateOpen(0));
}

TEST_CASE("hysteresis holds the gate between close and open thresholds", "[states]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);

    Sample  buf[kBlock];
    Sample* bufs[] = {buf};

    const float loud[] = {0.5f};
    run(engine, bufs, 20, loud);
    REQUIRE(engine.gateOpen(0));

    // -42 dBFS RMS sits between close (-44) and open (-40): gate must hold.
    const float mid[] = {ampForRms(-42.0f)};
    run(engine, bufs, 50, mid);
    CHECK(engine.gateOpen(0));

    // Below the close threshold the gate finally releases.
    const float quiet[] = {ampForRms(-60.0f)};
    run(engine, bufs, 50, quiet);
    CHECK_FALSE(engine.gateOpen(0));
}

TEST_CASE("mute outputs exact digital silence", "[states]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.channelControls(0).setMode(ChannelMode::Mute);

    Sample      storage[2][kBlock];
    Sample*     bufs[] = {storage[0], storage[1]};
    const float amps[] = {0.5f, 0.0f}; // ch1 silent so NOM stays 1 after unmute

    run(engine, bufs, 5, amps);

    CHECK(engine.nom(0) == 1); // muted channel not counted
    for (int i = 0; i < kBlock; ++i)
        CHECK(storage[0][i] == 0.0f);

    // Back to Auto: gain resets to unity, signal passes again.
    engine.channelControls(0).setMode(ChannelMode::Auto);
    run(engine, bufs, 20, amps);
    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));
    float peak = 0.0f;
    for (int i = 0; i < kBlock; ++i)
        peak = std::max(peak, std::abs(storage[0][i]));
    CHECK(peak > 0.1f);
}

TEST_CASE("manual mode holds its trim and stays out of NOM", "[states]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.channelControls(1).setMode(ChannelMode::Manual);
    engine.channelControls(1).manualGainDb.store(-6.0206f);

    Sample      storage[2][kBlock];
    Sample*     bufs[] = {storage[0], storage[1]};
    const float amps[] = {0.5f, 0.5f};

    run(engine, bufs, 200, amps);

    CHECK(engine.nom(0) == 1);
    CHECK(engine.gainDb(1) == Catch::Approx(-6.0206f).margin(0.05f));
    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));
}

TEST_CASE("solo silences all other channels and is released cleanly", "[states]") {
    AutomixerEngine engine;
    engine.prepare(3, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);

    Sample      storage[3][kBlock];
    Sample*     bufs[] = {storage[0], storage[1], storage[2]};
    const float amps[] = {0.5f, 0.5f, 0.5f};

    run(engine, bufs, 20, amps);

    engine.channelControls(2).setMode(ChannelMode::Solo);
    run(engine, bufs, 200, amps);

    // Soloed channel passes at unity, everyone else is silenced.
    CHECK(engine.gainDb(2) == Catch::Approx(0.0f).margin(0.05f));
    CHECK(engine.gainDb(0) < -60.0f);
    CHECK(engine.gainDb(1) < -60.0f);

    engine.channelControls(2).setMode(ChannelMode::Auto);
    run(engine, bufs, 200, amps);
    // All three channels are Auto and open again: shared NOM=3 attenuation.
    const float shared = -10.0f * std::log10(3.0f);
    CHECK(engine.nom(0) == 3);
    CHECK(engine.gainDb(0) == Catch::Approx(shared).margin(0.05f));
    CHECK(engine.gainDb(2) == Catch::Approx(shared).margin(0.05f));
}

TEST_CASE("priority channel gets relief from the shared attenuation", "[states]") {
    AutomixerEngine engine;
    engine.prepare(3, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);
    engine.channelControls(0).setMode(ChannelMode::Priority);
    engine.channelControls(0).priorityGainDb.store(6.0206f);

    Sample      storage[3][kBlock];
    Sample*     bufs[] = {storage[0], storage[1], storage[2]};
    const float amps[] = {0.5f, 0.5f, 0.5f}; // NOM = 3 -> -4.77 dB shared

    run(engine, bufs, 200, amps);

    const float shared = -10.0f * std::log10(3.0f);
    CHECK(engine.nom(0) == 3); // priority still counts toward NOM
    CHECK(engine.gainDb(1) == Catch::Approx(shared).margin(0.05f));
    CHECK(engine.gainDb(2) == Catch::Approx(shared).margin(0.05f));
    // -4.77 + 6.02 relief, clamped at 0 dB.
    CHECK(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.05f));
}

TEST_CASE("partial priority relief lands between shared and unity", "[states]") {
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.globalControls().setAlgorithm(Algorithm::GatedNOM);
    engine.channelControls(0).setMode(ChannelMode::Priority);
    engine.channelControls(0).priorityGainDb.store(1.0f);

    Sample      storage[2][kBlock];
    Sample*     bufs[] = {storage[0], storage[1]};
    const float amps[] = {0.5f, 0.5f};

    run(engine, bufs, 200, amps);

    const float shared = -10.0f * std::log10(2.0f);
    CHECK(engine.gainDb(0) == Catch::Approx(shared + 1.0f).margin(0.05f));
    CHECK(engine.gainDb(1) == Catch::Approx(shared).margin(0.05f));
}

TEST_CASE("mode changes take effect without clicks at block boundaries", "[states]") {
    AutomixerEngine engine;
    engine.prepare(1, kRate);

    Sample      buf[kBlock];
    Sample*     bufs[] = {buf};
    const float amps[] = {0.5f};
    run(engine, bufs, 20, amps);

    // Flip through modes; nothing may go non-finite.
    for (auto mode : {ChannelMode::Mute, ChannelMode::Manual, ChannelMode::Solo,
                      ChannelMode::Priority, ChannelMode::Auto}) {
        engine.channelControls(0).setMode(mode);
        run(engine, bufs, 3, amps);
        for (int i = 0; i < kBlock; ++i)
            REQUIRE(std::isfinite(buf[i]));
        REQUIRE(std::isfinite(engine.gainDb(0)));
    }
}

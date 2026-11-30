#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>

#include "dsp/AutomixerEngine.h"

using namespace automixer::dsp;

namespace
{
constexpr int kBlockSize = 128;
constexpr float kRate = 48000.0f;

void fillSine(Sample* buf, int n, float amp)
{
    for (int i = 0; i < n; ++i)
        buf[i] = amp * std::sin(0.125f * (float) i);
}
} // namespace

TEST_CASE("smoke: silent bus passes at unity", "[smoke]")
{
    AutomixerEngine engine;
    engine.prepare(2, kRate);

    Sample ch0[kBlockSize] = {}, ch1[kBlockSize] = {};
    Sample* bufs[] = { ch0, ch1 };
    fillSine(ch0, kBlockSize, 0.0f); // silence
    fillSine(ch1, kBlockSize, 0.5f);

    engine.process(bufs, kBlockSize);
    engine.process(bufs, kBlockSize);

    // Closed channels ramp to unity; nothing active -> no attenuation.
    for (int i = 0; i < kBlockSize; ++i)
    {
        REQUIRE(ch0[i] == 0.0f);
        REQUIRE(ch1[i] == Catch::Approx(0.5f * std::sin(0.125f * (float) i)).margin(1e-4f));
    }
    REQUIRE(engine.nom(0) == 1); // clamped floor
}

TEST_CASE("smoke: single active channel is unity", "[smoke]")
{
    AutomixerEngine engine;
    engine.prepare(1, kRate);

    Sample ch0[kBlockSize];
    Sample* bufs[] = { ch0 };
    fillSine(ch0, kBlockSize, 0.5f);

    for (int b = 0; b < 20; ++b) // let gate open and gain settle
    {
        fillSine(ch0, kBlockSize, 0.5f);
        engine.process(bufs, kBlockSize);
    }

    REQUIRE(engine.gateOpen(0));
    REQUIRE(engine.nom(0) == 1);
    REQUIRE(engine.gainDb(0) == Catch::Approx(0.0f).margin(0.1f));
    REQUIRE(engine.rmsDb(0) > -12.0f); // 0.5 sine = -9 dBFS RMS, minus attack skew
}

TEST_CASE("smoke: two active channels share ~-3.01 dB", "[smoke]")
{
    AutomixerEngine engine;
    engine.prepare(2, kRate);

    Sample ch0[kBlockSize], ch1[kBlockSize];
    Sample* bufs[] = { ch0, ch1 };
    fillSine(ch0, kBlockSize, 0.5f);
    fillSine(ch1, kBlockSize, 0.5f);

    for (int b = 0; b < 200; ++b) // settle past the 30 ms ramp
    {
        fillSine(ch0, kBlockSize, 0.5f);
        fillSine(ch1, kBlockSize, 0.5f);
        engine.process(bufs, kBlockSize);
    }

    REQUIRE(engine.nom(0) == 2);
    REQUIRE(engine.gainDb(0) == Catch::Approx(-10.0f * std::log10(2.0f)).margin(0.2f));
    REQUIRE(engine.gainDb(1) == engine.gainDb(0));
}

TEST_CASE("smoke: Max NOM clamps attenuation", "[smoke]")
{
    AutomixerEngine engine;
    engine.prepare(4, kRate);
    engine.globalControls().maxNOM.store(2);

    Sample bufs0[kBlockSize], bufs1[kBlockSize], bufs2[kBlockSize], bufs3[kBlockSize];
    Sample* bufs[] = { bufs0, bufs1, bufs2, bufs3 };
    for (auto* b : bufs)
        fillSine(b, kBlockSize, 0.5f);

    for (int b = 0; b < 200; ++b)
    {
        for (auto* buf : bufs)
            fillSine(buf, kBlockSize, 0.5f);
        engine.process(bufs, kBlockSize);
    }

    REQUIRE(engine.nom(0) == 2);
    REQUIRE(engine.gainDb(0) == Catch::Approx(-10.0f * std::log10(2.0f)).margin(0.2f));
}

TEST_CASE("smoke: mute outputs exact silence", "[smoke]")
{
    AutomixerEngine engine;
    engine.prepare(1, kRate);
    engine.channelControls(0).setMode(ChannelMode::Mute);

    Sample ch0[kBlockSize];
    Sample* bufs[] = { ch0 };
    fillSine(ch0, kBlockSize, 0.5f);

    for (int b = 0; b < 5; ++b)
    {
        fillSine(ch0, kBlockSize, 0.5f);
        engine.process(bufs, kBlockSize);
        for (int i = 0; i < kBlockSize; ++i)
            REQUIRE(ch0[i] == 0.0f);
    }
}

TEST_CASE("smoke: solo silences other channels", "[smoke]")
{
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.channelControls(1).setMode(ChannelMode::Solo);

    Sample ch0[kBlockSize], ch1[kBlockSize];
    Sample* bufs[] = { ch0, ch1 };
    fillSine(ch0, kBlockSize, 0.5f);
    fillSine(ch1, kBlockSize, 0.5f);

    for (int b = 0; b < 200; ++b)
    {
        fillSine(ch0, kBlockSize, 0.5f);
        fillSine(ch1, kBlockSize, 0.5f);
        engine.process(bufs, kBlockSize);
    }

    REQUIRE(engine.gateOpen(1));
    REQUIRE(engine.gainDb(1) == Catch::Approx(0.0f).margin(0.1f));

    // The silenced channel ramps toward -100 dB asymptotically, so it is
    // effectively silent but not exactly zero.
    for (int i = 0; i < kBlockSize; ++i)
        REQUIRE(std::abs(ch0[i]) < 1e-3f);
}

TEST_CASE("smoke: NaN/Inf sanitized, engine stays finite", "[smoke]")
{
    AutomixerEngine engine;
    engine.prepare(2, kRate);

    Sample ch0[kBlockSize], ch1[kBlockSize];
    Sample* bufs[] = { ch0, ch1 };
    for (int b = 0; b < 10; ++b)
    {
        for (int i = 0; i < kBlockSize; ++i)
        {
            ch0[i] = (i % 16 == 0) ? std::nanf("") : 0.4f * std::sin(0.125f * (float) i);
            ch1[i] = (i % 32 == 0) ? std::numeric_limits<float>::infinity() : 0.4f;
        }
        engine.process(bufs, kBlockSize);
        for (int i = 0; i < kBlockSize; ++i)
        {
            REQUIRE(std::isfinite(ch0[i]));
            REQUIRE(std::isfinite(ch1[i]));
        }
        REQUIRE(std::isfinite(engine.rmsDb(0)));
        REQUIRE(std::isfinite(engine.gainDb(0)));
    }
}

TEST_CASE("smoke: manual mode holds trim, excluded from NOM", "[smoke]")
{
    AutomixerEngine engine;
    engine.prepare(2, kRate);
    engine.channelControls(1).setMode(ChannelMode::Manual);
    engine.channelControls(1).manualGainDb.store(-6.0f);

    Sample ch0[kBlockSize], ch1[kBlockSize];
    Sample* bufs[] = { ch0, ch1 };
    fillSine(ch0, kBlockSize, 0.5f);
    fillSine(ch1, kBlockSize, 0.5f);

    for (int b = 0; b < 200; ++b)
    {
        fillSine(ch0, kBlockSize, 0.5f);
        fillSine(ch1, kBlockSize, 0.5f);
        engine.process(bufs, kBlockSize);
    }

    REQUIRE(engine.nom(0) == 1); // manual channel not counted
    REQUIRE(engine.gainDb(1) == Catch::Approx(-6.0f).margin(0.1f));
}

TEST_CASE("smoke: master gains apply", "[smoke]")
{
    AutomixerEngine engine;
    engine.prepare(1, kRate);
    engine.globalControls().masterPostDb.store(-20.0f);

    Sample ch0[kBlockSize];
    Sample* bufs[] = { ch0 };
    fillSine(ch0, kBlockSize, 0.5f);

    for (int b = 0; b < 20; ++b)
    {
        fillSine(ch0, kBlockSize, 0.5f);
        engine.process(bufs, kBlockSize);
    }
    REQUIRE(std::abs(ch0[64]) < 0.5f * 0.11f); // ~-20 dB of the input sine
}

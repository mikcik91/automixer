// Functional tests: exercise the automixer-cli executable end to end on
// generated WAV fixtures — WAV I/O, engine processing, and the CLI plumbing
// as a user would invoke it.

#include <catch2/catch_approx.hpp>
#include <catch2/catch_session.hpp>
#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "WavFile.h"

namespace fs = std::filesystem;

namespace {

// Path of the automixer-cli executable, resolved in main() from argv[0]
// (CMake copies the CLI next to this test binary).
fs::path g_cliPath;

fs::path tempDir() {
    static const fs::path dir = [] {
        fs::path d = fs::temp_directory_path() / "automixer_functional_tests";
        fs::create_directories(d);
        return d;
    }();
    return dir;
}

fs::path cliPath() {
    return g_cliPath;
}

// Sine with the given peak amplitude; index-aligned across channels.
void fillSine(std::vector<float>& samples, int sampleRate, float freq, float amp) {
    for (size_t i = 0; i < samples.size(); ++i)
        samples[i] = amp * std::sin(2.0f * 3.14159265f * freq * (float)i / (float)sampleRate);
}

// Generates a 4-channel fixture: three continuous tones at -6 dBFS peak and
// one silent channel. Returns the written path.
fs::path writeFixture(const std::string& name, int sampleRate, int seconds) {
    wav::AudioData audio;
    audio.sampleRate = sampleRate;
    audio.channels.assign(4, std::vector<float>((size_t)sampleRate * seconds));
    fillSine(audio.channels[0], sampleRate, 440.0f, 0.5f);
    fillSine(audio.channels[1], sampleRate, 330.0f, 0.5f);
    fillSine(audio.channels[2], sampleRate, 220.0f, 0.5f);
    // channels[3] stays silent

    const fs::path path = tempDir() / name;
    std::string    error;
    REQUIRE(wav::write(path.string(), audio, error));
    return path;
}

int runCli(const std::string& args) {
    // std::system routes through cmd.exe, which strips the first and last
    // quote of the command line — wrapping in an extra pair keeps the quoted
    // executable path intact.
    const std::string cmd = "\"\"" + cliPath().string() + "\" " + args + "\"";
    return std::system(cmd.c_str());
}

float rmsDb(const std::vector<float>& samples) {
    if (samples.empty())
        return -200.0f;
    double sum = 0.0;
    for (float s : samples)
        sum += (double)s * (double)s;
    return 20.0f * std::log10(std::max(std::sqrt(sum / (double)samples.size()), 1e-10));
}

} // namespace

int main(int argc, char* argv[]) {
    g_cliPath = fs::absolute(fs::path(argv[0])).parent_path() / "automixer-cli";
#ifdef _WIN32
    g_cliPath += ".exe";
#endif
    return Catch::Session().run(argc, argv);
}

TEST_CASE("CLI processes a fixture end to end", "[functional]") {
    const fs::path in  = writeFixture("func_nom_in.wav", 48000, 2);
    const fs::path out = tempDir() / "func_nom_out.wav";
    fs::remove(out);

    const int rc = runCli("--algorithm nom \"" + in.string() + "\" \"" + out.string() + "\"");
    REQUIRE(rc == 0);
    REQUIRE(fs::exists(out));

    wav::AudioData result;
    std::string    error;
    REQUIRE(wav::read(out.string(), result, error));
    REQUIRE(result.channels.size() == 4);
    REQUIRE(result.numFrames() == 48000 * 2);
    // The writer always emits 32-bit float: file size = header + 4 bytes/frame.
    const auto size = (size_t)fs::file_size(out);
    REQUIRE(size == 44 + (size_t)4 * 4 * 48000 * 2);
}

TEST_CASE("Gated NOM attenuates three open mics by -10log10(3)", "[functional]") {
    const fs::path in  = writeFixture("func_att_in.wav", 48000, 2);
    const fs::path out = tempDir() / "func_att_out.wav";
    REQUIRE(runCli("--algorithm nom \"" + in.string() + "\" \"" + out.string() + "\"") == 0);

    wav::AudioData inData, outData;
    std::string    error;
    REQUIRE(wav::read(in.string(), inData, error));
    REQUIRE(wav::read(out.string(), outData, error));

    const float inRmsDb  = rmsDb(inData.channels[0]);
    const float outRmsDb = rmsDb(outData.channels[0]);
    // Steady state is exactly -4.77 dB; the ramp-in pulls the file average
    // slightly above it, hence the asymmetric margin.
    CHECK(outRmsDb == Catch::Approx(inRmsDb - 4.7709f).margin(0.4f));

    // Equal open channels receive the same attenuation.
    CHECK(rmsDb(outData.channels[1]) == Catch::Approx(rmsDb(outData.channels[0])).margin(0.05f));

    // The silent channel must remain silent.
    CHECK(rmsDb(outData.channels[3]) < -140.0f);
}

TEST_CASE("Dugan gain sharing keeps the bank sum at unity", "[functional]") {
    const fs::path in  = writeFixture("func_dugan_in.wav", 48000, 2);
    const fs::path out = tempDir() / "func_dugan_out.wav";
    REQUIRE(runCli("--algorithm dugan \"" + in.string() + "\" \"" + out.string() + "\"") == 0);

    wav::AudioData inData, outData;
    std::string    error;
    REQUIRE(wav::read(in.string(), inData, error));
    REQUIRE(wav::read(out.string(), outData, error));

    double gainSum = 0.0;
    for (int c = 0; c < 3; ++c)
        gainSum += std::pow(10.0, (rmsDb(outData.channels[c]) - rmsDb(inData.channels[c])) / 20.0);
    CHECK(gainSum == Catch::Approx(1.0).margin(0.05));
}

TEST_CASE("Output contains no NaN or Inf", "[functional]") {
    const fs::path in  = writeFixture("func_nan_in.wav", 48000, 1);
    const fs::path out = tempDir() / "func_nan_out.wav";
    REQUIRE(runCli("--algorithm nom \"" + in.string() + "\" \"" + out.string() + "\"") == 0);

    wav::AudioData result;
    std::string    error;
    REQUIRE(wav::read(out.string(), result, error));
    for (const auto& ch : result.channels)
        for (float s : ch) {
            REQUIRE(std::isfinite(s));
        }
}

TEST_CASE("CLI fails with a nonzero exit code on a missing input", "[functional]") {
    const fs::path out = tempDir() / "func_missing_out.wav";
    const int      rc  = runCli("--algorithm nom \"" + (tempDir() / "does_not_exist.wav").string() +
                                "\" \"" + out.string() + "\"");
    CHECK(rc != 0);
    CHECK(!fs::exists(out));
}

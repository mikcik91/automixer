// automixer-cli: offline multichannel WAV processor built on the pure DSP
// core. Reads any PCM 16/24/32-bit or float 32-bit WAV, runs the automixer
// engine over the whole file, and writes a 32-bit float WAV.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "WavFile.h"
#include "dsp/AutomixerEngine.h"

namespace {

struct Options {
    std::string               inputPath, outputPath;
    float                     thresholdDb  = -40.0f;
    float                     closeDb      = -44.0f;
    float                     attackMs     = 5.0f;
    float                     releaseMs    = 120.0f;
    float                     rampMs       = 30.0f;
    float                     masterPreDb  = 0.0f;
    float                     masterPostDb = 0.0f;
    int                       maxNOM       = 4;
    automixer::dsp::Algorithm algorithm    = automixer::dsp::Algorithm::GainSharing;
    int                       block        = 256;
    bool                      stats        = false;
};

void printUsage() {
    std::cout << "usage: automixer-cli [options] <input.wav> <output.wav>\n"
                 "\n"
                 "options:\n"
                 "  --threshold-db N    gate open threshold, dBFS (default -40)\n"
                 "  --close-db N        gate close threshold, dBFS (default -44)\n"
                 "  --attack-ms N       envelope attack (default 5)\n"
                 "  --release-ms N      envelope release (default 120)\n"
                 "  --ramp-ms N         gain ramp time (default 30)\n"
                 "  --master-pre-db N   master pre gain (default 0)\n"
                 "  --master-post-db N  master post gain (default 0)\n"
                 "  --max-nom N         NOM attenuation ceiling, 1..8 (default 4)\n"
                 "  --algorithm NAME    dugan | nom (default dugan)\n"
                 "  --block N           processing block size, samples (default 256)\n"
                 "  --stats             print per-channel statistics after processing\n";
}

bool parseArgs(int argc, char** argv, Options& opt, std::string& error) {
    std::vector<std::string> positional;
    for (int i = 1; i < argc; ++i) {
        const std::string arg       = argv[i];
        auto              needValue = [&](const char* name, float& out) -> bool {
            if (i + 1 >= argc) {
                error = std::string(name) + " requires a value";
                return false;
            }
            out = std::stof(argv[++i]);
            return true;
        };
        if (arg == "-h" || arg == "--help") {
            printUsage();
            std::exit(0);
        } else if (arg == "--threshold-db") {
            if (!needValue("--threshold-db", opt.thresholdDb))
                return false;
        } else if (arg == "--close-db") {
            if (!needValue("--close-db", opt.closeDb))
                return false;
        } else if (arg == "--attack-ms") {
            if (!needValue("--attack-ms", opt.attackMs))
                return false;
        } else if (arg == "--release-ms") {
            if (!needValue("--release-ms", opt.releaseMs))
                return false;
        } else if (arg == "--ramp-ms") {
            if (!needValue("--ramp-ms", opt.rampMs))
                return false;
        } else if (arg == "--master-pre-db") {
            if (!needValue("--master-pre-db", opt.masterPreDb))
                return false;
        } else if (arg == "--master-post-db") {
            if (!needValue("--master-post-db", opt.masterPostDb))
                return false;
        } else if (arg == "--max-nom") {
            float v = 0;
            if (!needValue("--max-nom", v))
                return false;
            opt.maxNOM = (int)v;
        } else if (arg == "--algorithm") {
            if (i + 1 >= argc) {
                error = "--algorithm requires a value";
                return false;
            }
            const std::string a = argv[++i];
            if (a == "dugan")
                opt.algorithm = automixer::dsp::Algorithm::GainSharing;
            else if (a == "nom")
                opt.algorithm = automixer::dsp::Algorithm::GatedNOM;
            else {
                error = "unknown algorithm '" + a + "' (expected dugan or nom)";
                return false;
            }
        } else if (arg == "--block") {
            float v = 0;
            if (!needValue("--block", v))
                return false;
            opt.block = (int)v;
        } else if (arg == "--stats") {
            opt.stats = true;
        } else if (arg.rfind("--", 0) == 0) {
            error = "unknown option '" + arg + "'";
            return false;
        } else {
            positional.push_back(arg);
        }
    }
    if (positional.size() != 2) {
        error = "expected exactly <input.wav> <output.wav>";
        return false;
    }
    opt.inputPath  = positional[0];
    opt.outputPath = positional[1];
    return true;
}

float peakDb(const std::vector<float>& samples) {
    float peak = 0.0f;
    for (float s : samples)
        peak = std::max(peak, std::fabs(s));
    return 20.0f * std::log10(std::max(peak, 1e-10f));
}

float rmsDb(const std::vector<float>& samples) {
    if (samples.empty())
        return -200.0f;
    double sum = 0.0;
    for (float s : samples)
        sum += (double)s * (double)s;
    return 20.0f * std::log10(std::max(std::sqrt(sum / samples.size()), 1e-10));
}

} // namespace

int main(int argc, char** argv) {
    Options     options;
    std::string error;
    if (!parseArgs(argc, argv, options, error)) {
        std::cerr << "automixer-cli: " << error << "\n\n";
        printUsage();
        return 1;
    }

    wav::AudioData audio;
    if (!wav::read(options.inputPath, audio, error)) {
        std::cerr << "automixer-cli: " << error << "\n";
        return 1;
    }

    const int numChannels = (int)audio.channels.size();
    if (numChannels > automixer::dsp::kMaxChannels) {
        std::cerr << "automixer-cli: input has " << numChannels
                  << " channels, the engine supports up to " << automixer::dsp::kMaxChannels
                  << "\n";
        return 1;
    }

    const int numFrames = audio.numFrames();
    std::cout << "input: " << options.inputPath << " (" << numChannels << " channels, "
              << audio.sampleRate << " Hz, " << numFrames << " frames)\n";

    automixer::dsp::AutomixerEngine engine;
    engine.prepare(numChannels, (float)audio.sampleRate);

    auto& gc = engine.globalControls();
    gc.thresholdOpenDb.store(options.thresholdDb, std::memory_order_relaxed);
    gc.thresholdCloseDb.store(std::min(options.closeDb, options.thresholdDb),
                              std::memory_order_relaxed);
    gc.attackMs.store(options.attackMs, std::memory_order_relaxed);
    gc.releaseMs.store(options.releaseMs, std::memory_order_relaxed);
    gc.gainRampMs.store(options.rampMs, std::memory_order_relaxed);
    gc.masterPreDb.store(options.masterPreDb, std::memory_order_relaxed);
    gc.masterPostDb.store(options.masterPostDb, std::memory_order_relaxed);
    gc.maxNOM.store(std::clamp(options.maxNOM, 1, automixer::dsp::kMaxBanks),
                    std::memory_order_relaxed);
    gc.setAlgorithm(options.algorithm);

    // Engine processing is in place, so each block is copied from the
    // pristine input into a scratch buffer before processing.
    std::vector<std::vector<float>>      scratch = audio.channels;
    std::vector<automixer::dsp::Sample*> pointers(numChannels);
    for (int c = 0; c < numChannels; ++c)
        pointers[c] = scratch[c].data();

    std::vector<float> inputPeakDb(numChannels), inputRmsDb(numChannels);
    for (int c = 0; c < numChannels; ++c) {
        inputPeakDb[c] = peakDb(audio.channels[c]);
        inputRmsDb[c]  = rmsDb(audio.channels[c]);
    }

    std::vector<long long> openFrames(numChannels, 0);
    const int              block = std::clamp(options.block, 1, 8192);
    for (int start = 0; start < numFrames; start += block) {
        const int count = std::min(block, numFrames - start);
        for (int c = 0; c < numChannels; ++c)
            std::copy_n(audio.channels[c].data() + start, count, scratch[c].data());
        engine.process(pointers.data(), count);
        for (int c = 0; c < numChannels; ++c) {
            std::copy_n(scratch[c].data(), count, audio.channels[c].data() + start);
            if (engine.gateOpen(c))
                openFrames[c] += count;
        }
    }

    wav::AudioData output;
    output.sampleRate = audio.sampleRate;
    output.channels   = std::move(audio.channels);
    if (!wav::write(options.outputPath, output, error)) {
        std::cerr << "automixer-cli: " << error << "\n";
        return 1;
    }
    std::cout << "output: " << options.outputPath << " (32-bit float WAV)\n";

    if (options.stats) {
        std::cout << "\nper-channel statistics:\n";
        std::cout << "  ch  in-peak-dB  in-rms-dB  out-rms-dB  gate-open-%  final-gain-dB\n";
        for (int c = 0; c < numChannels; ++c) {
            const double openPct = numFrames > 0 ? 100.0 * (double)openFrames[c] / numFrames : 0.0;
            std::cout << "  " << c + 1 << "  " << inputPeakDb[c] << "  " << inputRmsDb[c] << "  "
                      << rmsDb(output.channels[c]) << "  " << openPct << "  " << engine.gainDb(c)
                      << "\n";
        }
    }
    return 0;
}

# Automixer v2.0

Modern JUCE (CMake-based) port of the 2019 Projucer automixer plugin.

## Prerequisites

- **CMake** >= 3.22
- **JUCE** 7.x or 8.x — clone it next to this project:

```powershell
# from the parent directory of this repo
cd ..
git clone --depth 1 https://github.com/juce-framework/JUCE.git
```

Expected layout:
```
parent/
├── automixer/   (this repo)
└── JUCE/
```

- A C++20 compiler for the DSP core and tests (MSVC 2022 on Windows, Clang on
  macOS, GCC on Linux); the JUCE plugin itself builds as C++17

## Build

```powershell
# Configure
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build build --config Release
```

## Output

| Format  | Path (Windows) |
|---------|----------------|
| VST3    | `build/automixer_artefacts/Release/VST3/Automixer.vst3` |
| Standalone | `build/automixer_artefacts/Release/Standalone/Automixer.exe` |
| AU (macOS) | `build/automixer_artefacts/Release/AU/Automixer.component` |

## Headless tests

The DSP core (`src/dsp`) is pure C++20 with no JUCE dependency and ships with
Catch2 unit tests. They build and run without any JUCE checkout:

```powershell
cmake -S . -B build-tests -DAUTOMIXER_BUILD_TESTS=ON
cmake --build build-tests --target automixer_dsp_tests --config Release
ctest --test-dir build-tests -C Release --output-on-failure
```

## Project structure

```
automixer/  (repo root)
├── CMakeLists.txt
├── src/dsp/                         — pure C++20 DSP core (no JUCE, no UI)
│   ├── DspTypes.h                   — sample type, channel/bank limits, ChannelMode
│   ├── ChannelControls.h            — lock-free per-channel + global controls
│   ├── ChannelEnvelope.h            — RMS envelope with hysteresis gate
│   ├── NomCounter.h                 — gated NOM / Max NOM, -10log10(NOM) attenuation
│   ├── GainShare.h                  — Dugan-style gain ramp
│   ├── ChannelProcessor.h           — per-channel trim -> detect -> gain
│   └── AutomixerEngine.h            — N-channel engine with bank grouping
├── tests/                           — Catch2 headless tests (automixer_dsp_tests)
├── Source/
│   ├── PluginProcessor.h / .cpp     — audio engine (64 in / stereo out)
│   ├── PluginEditor.h / .cpp        — main editor
│   └── Components/
│       ├── SimpleMeter.h / .cpp     — vertical LED level meter
│       └── OutputStereoChannel.h / .cpp — stereo output strip (pre/post FX)
└── archive/
    └── projucer-2019/               — 2019 Projucer codebase (reference only)
```

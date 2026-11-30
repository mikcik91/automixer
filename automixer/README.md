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
cmake -S automixer -B automixer/build -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build automixer/build --config Release
```

## Output

| Format  | Path (Windows) |
|---------|----------------|
| VST3    | `automixer/build/automixer_artefacts/Release/VST3/Automixer.vst3` |
| Standalone | `automixer/build/automixer_artefacts/Release/Standalone/Automixer.exe` |
| AU (macOS) | `automixer/build/automixer_artefacts/Release/AU/Automixer.component` |

## Headless tests

The DSP core (`src/dsp`) is pure C++20 with no JUCE dependency and ships with
Catch2 unit tests. They build and run without any JUCE checkout:

```powershell
cmake -S automixer -B automixer/build-tests -DAUTOMIXER_BUILD_TESTS=ON
cmake --build automixer/build-tests --target automixer_dsp_tests --config Release
ctest --test-dir automixer/build-tests -C Release --output-on-failure
```

## Project structure

```
automixer/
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
└── Source/
    ├── PluginProcessor.h / .cpp     — audio engine (64 in / stereo out)
    ├── PluginEditor.h / .cpp        — main editor
    └── Components/
        ├── SimpleMeter.h / .cpp     — vertical LED level meter
        └── OutputStereoChannel.h / .cpp — stereo output strip (pre/post FX)
```

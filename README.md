# Automixer v2.0

Modern JUCE (CMake-based) port of the 2019 Projucer automixer plugin.

Status: the pure C++20 DSP core ships with unit tests; the JUCE
AudioProcessor is wired to the engine via APVTS parameters and a three-panel
editor (bank overview, channel strips, global/master controls). Master EQ,
compressor, and preset manager are placeholders.

## Automixer algorithms

The engine ships two selectable mixing algorithms (toggle in the Global
Automixer Controls panel):

- **Dugan Gain-Sharing** (default) — classic proportional sharing: each open
  channel's gain is its envelope's share of the bank envelope sum, keeping the
  summed output at unity no matter how many speakers are active. The per-channel
  Priority trim weights a channel's share.
- **Gated NOM** — gate-driven: open microphones share -10log10(NOM)
  attenuation with a configurable Max NOM ceiling; closed microphones ramp to
  unity.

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

## Running the UI

The fastest way to see the editor is the standalone app (no DAW needed):

```
build/automixer_artefacts/Release/Standalone/Automixer.exe
```

Pick your audio device under Options -> Audio Settings; the plugin expects
8 mono inputs summed to a stereo output. In a DAW, load the VST3 on a track
with 8 inputs.

All controls are APVTS parameters, so host automation and session state
persistence work end to end.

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
│   ├── PluginProcessor.h / .cpp     — AudioProcessor: APVTS + engine bridge
│   ├── PluginParameters.h / .cpp    — APVTS parameter IDs and layout
│   ├── PluginEditor.h / .cpp        — three-panel editor layout
│   └── Components/
│       ├── InputChannelStrip.h / .cpp   — per-channel strip (gain, S/M/A, fader, meter)
│       ├── BankOverviewPanel.h / .cpp   — group overview and bank selection
│       ├── ControlPanel.h / .cpp        — global automixer + master controls
│       ├── SimpleMeter.h / .cpp         — vertical LED level meter
│       └── OutputStereoChannel.h / .cpp — stereo output strip (pre/post FX)
└── archive/
    └── projucer-2019/               — 2019 Projucer codebase (reference only)
```

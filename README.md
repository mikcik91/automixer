# Automixer v2.0

[![CI](https://github.com/mikcik91/automixer/actions/workflows/ci.yml/badge.svg)](https://github.com/mikcik91/automixer/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

Modern JUCE (CMake-based) port of the 2019 Projucer automixer plugin.

Status: the pure C++20 DSP core ships with unit tests; the JUCE
AudioProcessor is wired to the engine via APVTS parameters and a three-panel
editor (bank overview, channel strips, global/master controls) including a
working 3-band master EQ and master compressor with make-up gain. The preset
manager and DSP-load telemetry are placeholders.

## Architecture

```mermaid
flowchart LR
    subgraph UI[UI thread - 30 Hz timer]
        E[PluginEditor] -->|APVTS attachments| P[APVTS parameters]
        E -->|poll| S[GlobalState atomics]
    end
    subgraph Audio[Audio thread - processBlock]
        A[AudioProcessor] -->|atomic reads| P
        A --> ENG[AutomixerEngine src/dsp]
        ENG --> FX[MasterFx: EQ + compressor]
        FX --> OUT[Stereo out]
        FX -->|rms / gain / NOM| S
    end
    S -.lock-free atomics.-> E
```

- **UI / host -> audio**: parameter values are read via `std::atomic<float>*`
  pointers cached from the APVTS; no locks, no allocations in `processBlock()`.
- **Audio -> UI**: channel RMS, gain reduction, NOM count, and master
  pre/post meters are published into plain atomics polled by a single
  `juce::Timer` in the editor.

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

![Automixer editor screenshot](assets/screenshot.png)

The fastest way to see the editor is the standalone app (no DAW needed):

```
build/automixer_artefacts/Release/Standalone/Automixer.exe
```

Pick your audio device under Options -> Audio Settings; the plugin expects
8 mono inputs summed to a stereo output. In a DAW, load the VST3 on a track
with 8 inputs.

All controls are APVTS parameters, so host automation and session state
persistence work end to end.

## Command-line tool (automixer-cli)

`automixer-cli` is a headless offline processor built directly on the pure DSP
core (no JUCE). It reads any PCM 16/24/32-bit or float 32-bit multichannel
WAV, runs the automixer over the whole file, and writes a 32-bit float WAV.
This makes it useful for deterministic regression testing and benchmarking
without opening a DAW.

```powershell
# built alongside the plugin by default (disable with -DAUTOMIXER_BUILD_CLI=OFF)
build/src/cli/Release/automixer-cli.exe --stats input.wav output.wav

# Gated NOM algorithm with a custom gate threshold and Max NOM ceiling
build/src/cli/Release/automixer-cli.exe --algorithm nom --threshold-db -45 --max-nom 6 in.wav out.wav
```

Options:

| Option             | Default | Description                                |
|--------------------|---------|--------------------------------------------|
| `--threshold-db N` | -40     | gate open threshold (dBFS)                 |
| `--close-db N`     | -44     | gate close threshold (hysteresis)          |
| `--attack-ms N`    | 5       | envelope attack                            |
| `--release-ms N`   | 120     | envelope release                           |
| `--ramp-ms N`      | 30      | gain ramp time                             |
| `--master-pre-db N` / `--master-post-db N` | 0 | master gain staging |
| `--max-nom N`      | 4       | NOM attenuation ceiling (1..8)             |
| `--algorithm NAME` | dugan   | `dugan` (gain-sharing) or `nom` (gated NOM)|
| `--block N`        | 256     | processing block size in samples           |
| `--stats`          | off     | print per-channel in/out RMS, gate-open %, final gain |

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
├── src/cli/                         — headless offline WAV processor
│   ├── main.cpp                     — argument parsing + engine run loop
│   └── WavFile.h                    — minimal RIFF WAV reader/writer
├── tests/                           — Catch2 headless tests (automixer_dsp_tests)
├── Source/
│   ├── PluginProcessor.h / .cpp     — AudioProcessor: APVTS + engine bridge
│   ├── PluginParameters.h / .cpp    — APVTS parameter IDs and layout
│   ├── MasterFx.h                   — master 3-band EQ + compressor (dsp module)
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

## License

Released under the [MIT License](LICENSE). Note that the plugin builds against
the [JUCE framework](https://juce.com), which is dual-licensed under the AGPLv3
and a commercial JUCE license — building and distributing the binaries is
subject to JUCE's own license terms.


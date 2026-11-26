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

- A C++17 compiler (MSVC 2022 on Windows, Clang on macOS, GCC on Linux)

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

## Project structure

```
automixer/
├── CMakeLists.txt
└── Source/
    ├── PluginProcessor.h / .cpp     — audio engine (64 in / stereo out)
    ├── PluginEditor.h / .cpp        — main editor
    └── Components/
        ├── SimpleMeter.h / .cpp     — vertical LED level meter
        └── OutputStereoChannel.h / .cpp — stereo output strip (pre/post FX)
```

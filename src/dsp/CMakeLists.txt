# Pure C++20 DSP core: zero JUCE dependencies, buildable and testable headless.

add_library(automixer_dsp STATIC
    ChannelEnvelope.cpp
    NomCounter.cpp
    GainShare.cpp
    ChannelProcessor.cpp
    AutomixerEngine.cpp
)
add_library(automixer::dsp ALIAS automixer_dsp)

target_include_directories(automixer_dsp PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_compile_features(automixer_dsp PUBLIC cxx_std_20)
# Note: deliberately no -ffast-math / /fp:fast — the DSP contract requires
# well-defined NaN/Inf handling, which fast-math optimization removes.

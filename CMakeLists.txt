cmake_minimum_required(VERSION 3.22)

project(automixer VERSION 2.0.0)

# Search for JUCE in several common locations:
#   1. -DJUCE_DIR=C:/path/to/JUCE cache variable
#   2. ../JUCE            (JUCE cloned next to the repo)
#   3. ../../JUCE         (JUCE cloned one level further up)
#   4. $ENV{JUCE_DIR}
set(_JUCE_CANDIDATES
    "${JUCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/../JUCE"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../JUCE"
    "$ENV{JUCE_DIR}"
)

set(JUCE_PATH "")
foreach(_candidate IN LISTS _JUCE_CANDIDATES)
    if(_candidate AND EXISTS "${_candidate}/CMakeLists.txt")
        set(JUCE_PATH "${_candidate}")
        break()
    endif()
endforeach()

if(JUCE_PATH)
    message(STATUS "Found JUCE at: ${JUCE_PATH}")
    add_subdirectory("${JUCE_PATH}" juce)
else()
    message(FATAL_ERROR
        "JUCE not found. Clone it and either:\n"
        "  - put it at <repo>/JUCE or <parent-of-repo>/JUCE, or\n"
        "  - pass -DJUCE_DIR=C:/path/to/JUCE")
endif()

juce_add_plugin(automixer
    COMPANY_NAME "Automixer"
    PLUGIN_MANUFACTURER_CODE Atmx
    PLUGIN_CODE Atm0
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "Automixer"
    BUNDLE_ID com.automixer.automixer
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_SYNTH FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(automixer PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginParameters.cpp
    Source/PluginEditor.cpp
    Source/Components/SimpleMeter.cpp
    Source/Components/OutputStereoChannel.cpp
    Source/Components/ControlPanel.cpp
    Source/Components/InputChannelStrip.cpp
    Source/Components/BankOverviewPanel.cpp
)

target_include_directories(automixer PRIVATE
    Source
)

target_compile_definitions(automixer PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_HOST_CROSS_PLATFORM_UID=1
    # New plugin (v2.0) — no released VST2 exists, safe to silence the VST2/VST3
    # parameter-ID mismatch guard:
    JUCE_IGNORE_VST3_MISMATCHED_PARAMETER_ID_WARNING=1
)

target_link_libraries(automixer PRIVATE
    automixer::dsp
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_gui_extra
    juce::juce_dsp
    juce::juce_core
    juce::juce_graphics
    juce::juce_gui_basics
    juce::juce_data_structures
    juce::juce_events
    juce::juce_audio_basics
    juce::juce_audio_formats
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

add_subdirectory(src/dsp)

option(AUTOMIXER_BUILD_CLI "Build the headless automixer-cli WAV processor" ON)
if(AUTOMIXER_BUILD_CLI)
    add_subdirectory(src/cli)
endif()

option(AUTOMIXER_BUILD_TESTS "Build headless DSP unit tests" ON)
if(AUTOMIXER_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

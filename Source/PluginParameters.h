#pragma once

#include "AutomixerParams.h"
#include <juce_audio_processors/juce_audio_processors.h>

// APVTS parameter IDs and layout. Per-channel parameters are prefixed
// ch1..ch8; globals are unprefixed.
namespace param {

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

struct Ids {
    static juce::String channelInputGain(int ch) {
        return "ch" + juce::String(ch + 1) + "InputGain";
    }
    static juce::String channelManualGain(int ch) {
        return "ch" + juce::String(ch + 1) + "ManualGain";
    }
    static juce::String channelPriority(int ch) {
        return "ch" + juce::String(ch + 1) + "Priority";
    }
    static juce::String channelMode(int ch) {
        return "ch" + juce::String(ch + 1) + "Mode";
    }
    static juce::String channelMute(int ch) {
        return "ch" + juce::String(ch + 1) + "Mute";
    }
    static juce::String channelSolo(int ch) {
        return "ch" + juce::String(ch + 1) + "Solo";
    }

    static constexpr const char* threshold      = "gateThreshold";
    static constexpr const char* attack         = "attack";
    static constexpr const char* release        = "release";
    static constexpr const char* gainRamp       = "gainRamp";
    static constexpr const char* maxNOM         = "maxNOM";
    static constexpr const char* masterPre      = "masterPre";
    static constexpr const char* masterPost     = "masterPost";
    static constexpr const char* algorithm      = "algorithm";
    static constexpr const char* masterFxBypass = "masterFxBypass";
    static constexpr const char* eqLow          = "eqLow";
    static constexpr const char* eqMid          = "eqMid";
    static constexpr const char* eqHigh         = "eqHigh";
    static constexpr const char* eqBypass       = "eqBypass";
    static constexpr const char* compThreshold  = "compThreshold";
    static constexpr const char* compRatio      = "compRatio";
    static constexpr const char* compAttack     = "compAttack";
    static constexpr const char* compRelease    = "compRelease";
    static constexpr const char* compMakeup     = "compMakeup";
    static constexpr const char* compBypass     = "compBypass";
};

} // namespace param

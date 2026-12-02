#include "PluginParameters.h"

namespace param {

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout() {
    using PFloat  = juce::AudioParameterFloat;
    using PBool   = juce::AudioParameterBool;
    using PChoice = juce::AudioParameterChoice;

    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    for (int ch = 0; ch < automixer::kNumChannels; ++ch) {
        const auto n = juce::String(ch + 1);
        layout.add(std::make_unique<PFloat>(Ids::channelInputGain(ch), "Ch " + n + " Input Gain",
                                            juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f),
                                            0.0f));
        layout.add(std::make_unique<PFloat>(Ids::channelManualGain(ch), "Ch " + n + " Manual Gain",
                                            juce::NormalisableRange<float>(-60.0f, 6.0f, 0.1f),
                                            0.0f));
        layout.add(std::make_unique<PFloat>(Ids::channelPriority(ch), "Ch " + n + " Priority",
                                            juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f),
                                            0.0f));
        layout.add(std::make_unique<PChoice>(Ids::channelMode(ch), "Ch " + n + " Mode",
                                             juce::StringArray{"Auto", "Manual", "Priority"}, 0));
        layout.add(std::make_unique<PBool>(Ids::channelMute(ch), "Ch " + n + " Mute", false));
        layout.add(std::make_unique<PBool>(Ids::channelSolo(ch), "Ch " + n + " Solo", false));
    }

    layout.add(std::make_unique<PFloat>(Ids::threshold, "Gate Threshold",
                                        juce::NormalisableRange<float>(-80.0f, -20.0f, 0.1f),
                                        -40.0f));
    layout.add(std::make_unique<PFloat>(
        Ids::attack, "Attack", juce::NormalisableRange<float>(0.1f, 100.0f, 0.0f, 0.3f), 5.0f));
    layout.add(std::make_unique<PFloat>(Ids::release, "Release",
                                        juce::NormalisableRange<float>(10.0f, 1000.0f, 0.0f, 0.3f),
                                        120.0f));
    layout.add(std::make_unique<PFloat>(Ids::gainRamp, "Gain Ramp",
                                        juce::NormalisableRange<float>(1.0f, 200.0f, 0.0f, 0.3f),
                                        30.0f));
    layout.add(std::make_unique<juce::AudioParameterInt>(Ids::maxNOM, "Max NOM", 1, 8, 4));
    // Index 0 = Gated NOM, 1 = Dugan Gain-Sharing (toggle-checked = Dugan).
    layout.add(std::make_unique<PChoice>(Ids::algorithm, "Algorithm",
                                         juce::StringArray{"Gated NOM", "Dugan Gain-Sharing"}, 1));
    layout.add(std::make_unique<PFloat>(Ids::masterPre, "Master Pre",
                                        juce::NormalisableRange<float>(-60.0f, 18.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<PFloat>(Ids::masterPost, "Master Post",
                                        juce::NormalisableRange<float>(-60.0f, 18.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<PBool>(Ids::masterFxBypass, "Master FX Bypass", false));
    layout.add(std::make_unique<PFloat>(Ids::eqLow, "EQ Low",
                                        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<PFloat>(Ids::eqMid, "EQ Mid",
                                        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<PFloat>(Ids::eqHigh, "EQ High",
                                        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<PBool>(Ids::eqBypass, "EQ Bypass", false));
    layout.add(std::make_unique<PFloat>(Ids::compThreshold, "Comp Threshold",
                                        juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f),
                                        -24.0f));
    layout.add(std::make_unique<PFloat>(Ids::compRatio, "Comp Ratio",
                                        juce::NormalisableRange<float>(1.0f, 20.0f, 0.0f, 0.3f),
                                        4.0f));
    layout.add(std::make_unique<PFloat>(Ids::compAttack, "Comp Attack",
                                        juce::NormalisableRange<float>(0.1f, 100.0f, 0.0f, 0.3f),
                                        10.0f));
    layout.add(std::make_unique<PFloat>(Ids::compRelease, "Comp Release",
                                        juce::NormalisableRange<float>(10.0f, 1000.0f, 0.0f, 0.3f),
                                        150.0f));
    layout.add(std::make_unique<PFloat>(Ids::compMakeup, "Comp Makeup",
                                        juce::NormalisableRange<float>(-12.0f, 24.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<PBool>(Ids::compBypass, "Comp Bypass", false));

    return layout;
}

} // namespace param

#pragma once

#include "AutomixerLookAndFeel.h"
#include "Components/BankOverviewPanel.h"
#include "Components/ControlPanel.h"
#include "Components/InputChannelStrip.h"
#include "PluginProcessor.h"
#include "PresetManager.h"
#include <juce_audio_processors/juce_audio_processors.h>

class AutomixerAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer {
  public:
    explicit AutomixerAudioProcessorEditor(AutomixerAudioProcessor&);
    ~AutomixerAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

  private:
    void                     timerCallback() override;
    AutomixerAudioProcessor& processor;

    // Must outlive all child components; detached in the destructor.
    AutomixerLookAndFeel lookAndFeel;

    std::array<std::unique_ptr<InputChannelStrip>, automixer::kNumChannels> strips;
    BankOverviewPanel                                                       bankOverview;
    ControlPanel                                                            controlPanel;

    juce::Label      titleLabel;
    juce::Label      dspLoadLabel;
    juce::Label      latencyLabel;
    PresetManager    presetManager;
    juce::ComboBox   presetBox;
    juce::TextButton bypassButton{"BYPASS"};
    juce::Label      versionLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AutomixerAudioProcessorEditor)
};

#pragma once

#include "../AutomixerParams.h"
#include "../PluginParameters.h"
#include "SimpleMeter.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

// Right column: global automixer controls, master section with output
// meters, EQ, and compressor panels.
class ControlPanel : public juce::Component, public juce::Timer {
  public:
    ControlPanel(juce::AudioProcessorValueTreeState& apvts, automixer::GlobalState& state);
    ~ControlPanel() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

  private:
    void timerCallback() override;

    automixer::GlobalState& state;

    // Global automixer controls
    juce::ToggleButton algorithmToggle{"DUGAN GAIN-SHARING"};
    juce::Slider       thresholdKnob;
    juce::Slider       attackKnob;
    juce::Slider       releaseKnob;
    juce::Slider       maxNOMKnob;
    juce::Label        thresholdLabel, attackLabel, releaseLabel, maxNOMLabel;
    juce::Label        nomLabel, nomValue, systemGainLabel, systemGainValue;

    juce::AudioProcessorValueTreeState::SliderAttachment thresholdAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment attackAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment releaseAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment maxNOMAttach;
    juce::AudioProcessorValueTreeState::ButtonAttachment algorithmAttach;

    std::atomic<float>* algorithmParam = nullptr; // polled in timerCallback for the label

    // Master section
    SimpleMeter        outMeterL;
    SimpleMeter        outMeterR;
    juce::Slider       masterPreKnob;
    juce::Slider       masterPostKnob;
    juce::Label        masterPreLabel, masterPostLabel;
    juce::ToggleButton masterBypass{"BYPASS"};

    juce::AudioProcessorValueTreeState::SliderAttachment masterPreAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment masterPostAttach;
    juce::AudioProcessorValueTreeState::ButtonAttachment masterBypassAttach;

    // FX controls (placeholders remain disabled in the constructor)
    juce::ToggleButton eqBypass{"BYPASS"};
    juce::Slider       eqLowKnob, eqMidKnob, eqHighKnob;
    juce::Label        eqLowLabel, eqMidLabel, eqHighLabel;
    juce::ToggleButton compBypass{"BYPASS"};
    juce::Slider       compThresholdKnob, compRatioKnob, compMakeupKnob;
    juce::Label        compThresholdLabel, compRatioLabel, compMakeupLabel;

    // Attachments must come after the controls they reference.
    juce::AudioProcessorValueTreeState::SliderAttachment eqLowAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment eqMidAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment eqHighAttach;
    juce::AudioProcessorValueTreeState::ButtonAttachment eqBypassAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment compThresholdAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment compRatioAttach;
    juce::AudioProcessorValueTreeState::SliderAttachment compMakeupAttach;
    juce::AudioProcessorValueTreeState::ButtonAttachment compBypassAttach;

    // Section rectangles computed in resized(); paint() draws headers/borders
    // from these so text and layout always align.
    juce::Rectangle<int> masterSection, eqSection, compSection;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ControlPanel)
};

#pragma once

#include "../AutomixerParams.h"
#include "SimpleMeter.h"
#include <juce_gui_basics/juce_gui_basics.h>

// Left column: mini level overview across the current bank plus bank
// selection. Only bank 1 (channels 1-8) is active for now.
class BankOverviewPanel : public juce::Component, public juce::Timer {
  public:
    explicit BankOverviewPanel(
        std::array<automixer::ChannelState, automixer::kNumChannels>& states);
    ~BankOverviewPanel() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

  private:
    void timerCallback() override;

    std::array<automixer::ChannelState, automixer::kNumChannels>& states;

    std::array<juce::ToggleButton, automixer::kNumChannels> bankTabs{
        juce::ToggleButton("1"), juce::ToggleButton("2"), juce::ToggleButton("3"),
        juce::ToggleButton("4"), juce::ToggleButton("5"), juce::ToggleButton("6"),
        juce::ToggleButton("7"), juce::ToggleButton("8")};
    std::array<juce::Label, automixer::kNumChannels> chLabels;
    std::array<SimpleMeter, automixer::kNumChannels> miniMeters;

    juce::TextButton bankSelect1{"1-8"};
    juce::TextButton bankSelect2{"9-16"};
    juce::TextButton bankSelect3{"17-24"};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BankOverviewPanel)
};

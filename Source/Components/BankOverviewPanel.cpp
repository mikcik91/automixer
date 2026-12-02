#include "../AutomixerLookAndFeel.h"

#include "BankOverviewPanel.h"

BankOverviewPanel::BankOverviewPanel(
    std::array<automixer::ChannelState, automixer::kNumChannels>& s)
    : states(s) {
    bankTabs[0].setToggleState(true, juce::dontSendNotification);
    for (auto& tab : bankTabs) {
        addAndMakeVisible(tab);
        tab.setInterceptsMouseClicks(false, false);
        tab.setColour(juce::ToggleButton::textColourId, automixer::ui::textDim);
    }

    for (int i = 0; i < automixer::kNumChannels; ++i) {
        addAndMakeVisible(chLabels[(size_t)i]);
        chLabels[(size_t)i].setText(juce::String(i + 1), juce::dontSendNotification);
        chLabels[(size_t)i].setJustificationType(juce::Justification::centred);
        chLabels[(size_t)i].setFont(juce::Font(juce::FontOptions{11.0f}));
        chLabels[(size_t)i].setColour(juce::Label::textColourId, automixer::ui::textDim);

        addAndMakeVisible(miniMeters[(size_t)i]);
        miniMeters[(size_t)i].setNumElements(10);
    }

    auto setupBankSelect = [&](juce::TextButton& btn, bool enabled) {
        addAndMakeVisible(btn);
        btn.setEnabled(enabled);
        btn.setColour(juce::TextButton::buttonColourId, automixer::ui::panelHi);
    };
    setupBankSelect(bankSelect1, true);
    setupBankSelect(bankSelect2, false);
    setupBankSelect(bankSelect3, false);

    startTimerHz(30);
}

BankOverviewPanel::~BankOverviewPanel() {
    stopTimer();
}

void BankOverviewPanel::paint(juce::Graphics& g) {
    g.fillAll(automixer::ui::panel);
    g.setColour(automixer::ui::border);
    g.drawRect(getLocalBounds().toFloat(), 1.0f);

    g.setColour(automixer::ui::text);
    g.setFont(juce::Font(juce::FontOptions{13.0f}.withStyle("Bold")));
    g.drawText("GROUP OVERVIEW & BANK", getLocalBounds().removeFromTop(24),
               juce::Justification::centred);
}

void BankOverviewPanel::resized() {
    auto b = getLocalBounds().reduced(6);
    b.removeFromTop(24); // title

    auto      tabs = b.removeFromTop(20);
    const int tabW = tabs.getWidth() / automixer::kNumChannels;
    for (auto& tab : bankTabs)
        tab.setBounds(tabs.removeFromLeft(tabW).reduced(1));

    auto      meters = b.removeFromTop(b.getHeight() - 30);
    const int mw     = meters.getWidth() / automixer::kNumChannels;
    for (int i = 0; i < automixer::kNumChannels; ++i) {
        auto cell = meters.removeFromLeft(mw).reduced(1);
        chLabels[(size_t)i].setBounds(cell.removeFromBottom(16));
        miniMeters[(size_t)i].setBounds(cell);
    }

    auto      bankRow = b.removeFromBottom(24);
    const int bw      = bankRow.getWidth() / 3;
    bankSelect1.setBounds(bankRow.removeFromLeft(bw).reduced(2));
    bankSelect2.setBounds(bankRow.removeFromLeft(bw).reduced(2));
    bankSelect3.setBounds(bankRow.removeFromLeft(bw).reduced(2));
}

void BankOverviewPanel::timerCallback() {
    for (int i = 0; i < automixer::kNumChannels; ++i)
        miniMeters[(size_t)i].setLevel(juce::jlimit(-70.0f, 10.0f, states[(size_t)i].rmsDb.load()));

    repaint();
}

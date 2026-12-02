#include "PluginEditor.h"

AutomixerAudioProcessorEditor::AutomixerAudioProcessorEditor(AutomixerAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p), bankOverview(processor.channelStates),
      controlPanel(processor.apvts, processor.globalState), presetManager(processor.apvts) {
    setLookAndFeel(&lookAndFeel);
    for (int i = 0; i < automixer::kNumChannels; ++i) {
        strips[i] = std::make_unique<InputChannelStrip>(i, processor.apvts,
                                                        processor.channelStates[(size_t)i]);
        addAndMakeVisible(*strips[i]);
    }

    addAndMakeVisible(bankOverview);
    addAndMakeVisible(controlPanel);

    titleLabel.setText("MODERN C++ AUTOMIXER", juce::dontSendNotification);
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setFont(juce::Font(juce::FontOptions{18.0f}.withStyle("Bold")));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xff4a9fd4));
    addAndMakeVisible(titleLabel);

    auto setupFooterLabel = [](juce::Label& lbl, const juce::String& text, bool value) {
        lbl.setText(text, juce::dontSendNotification);
        lbl.setJustificationType(juce::Justification::centredLeft);
        lbl.setFont(juce::Font(juce::FontOptions{12.0f}));
        lbl.setColour(juce::Label::textColourId,
                      value ? juce::Colours::white : juce::Colours::lightgrey);
    };
    setupFooterLabel(dspLoadLabel, "DSP LOAD  --", false);
    setupFooterLabel(latencyLabel, "LATENCY  0 samples", false);
    addAndMakeVisible(dspLoadLabel);
    addAndMakeVisible(latencyLabel);

    presetBox.addItemList(presetManager.names(), 1);
    presetBox.setTextWhenNothingSelected("Factory Presets");
    presetBox.setJustificationType(juce::Justification::centredLeft);
    presetBox.onChange = [this] {
        presetManager.apply(presetBox.getSelectedId() - 1);
        presetBox.setSelectedId(0, juce::dontSendNotification); // allow re-selection
    };
    addAndMakeVisible(presetBox);

    bypassButton.setEnabled(false);
    addAndMakeVisible(bypassButton);

    versionLabel.setText("v2.0.0  |  C++20 JUCE", juce::dontSendNotification);
    versionLabel.setJustificationType(juce::Justification::centredRight);
    versionLabel.setFont(juce::Font(juce::FontOptions{12.0f}));
    versionLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(versionLabel);

    setSize(1400, 700);
    setResizable(true, true);
    startTimerHz(10);
}

AutomixerAudioProcessorEditor::~AutomixerAudioProcessorEditor() {
    setLookAndFeel(nullptr);
    stopTimer();
}

void AutomixerAudioProcessorEditor::timerCallback() {
    const float load = processor.globalState.dspLoadPct.load(std::memory_order_relaxed);
    dspLoadLabel.setText(juce::String::formatted("DSP LOAD  %.1f%%", load),
                         juce::dontSendNotification);
}

void AutomixerAudioProcessorEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff2b2b2e));
}

void AutomixerAudioProcessorEditor::resized() {
    auto area = getLocalBounds().reduced(4);

    // Outer skeleton: title bar / main area / footer.
    juce::FlexBox vertical;
    vertical.flexDirection = juce::FlexBox::Direction::column;
    vertical.items.add(juce::FlexItem().withHeight(30.0f));
    vertical.items.add(juce::FlexItem().withFlex(1.0f));
    vertical.items.add(juce::FlexItem().withHeight(32.0f));
    vertical.performLayout(area.toFloat());

    titleLabel.setBounds(vertical.items[0].currentBounds.toNearestInt());
    auto footerBounds = vertical.items[2].currentBounds.toNearestInt();
    auto mainBounds   = vertical.items[1].currentBounds.toNearestInt();
    mainBounds.reduce(0, 4);

    // Footer: telemetry labels, preset combo, bypass, version (4:4:6:2:8).
    juce::FlexBox footerRow;
    footerRow.flexDirection = juce::FlexBox::Direction::row;
    footerRow.items.add(juce::FlexItem(dspLoadLabel).withFlex(4.0f));
    footerRow.items.add(juce::FlexItem(latencyLabel).withFlex(4.0f));
    footerRow.items.add(juce::FlexItem(presetBox).withFlex(6.0f));
    footerRow.items.add(juce::FlexItem(bypassButton).withFlex(2.0f));
    footerRow.items.add(juce::FlexItem(versionLabel).withFlex(8.0f));
    footerRow.performLayout(footerBounds.toFloat());
    presetBox.setBounds(presetBox.getBounds().reduced(8, 2));
    bypassButton.setBounds(bypassButton.getBounds().reduced(4, 2));

    // Main row: bank overview / 8 channel strips / control panel.
    juce::FlexBox mainRow;
    mainRow.flexDirection = juce::FlexBox::Direction::row;
    mainRow.items.add(juce::FlexItem(bankOverview).withWidth(210.0f).withMinWidth(210.0f));
    for (int i = 0; i < automixer::kNumChannels; ++i)
        mainRow.items.add(juce::FlexItem().withFlex(1.0f));
    mainRow.items.add(juce::FlexItem(controlPanel).withWidth(330.0f).withMinWidth(330.0f));
    mainRow.performLayout(mainBounds.toFloat());

    for (int i = 0; i < automixer::kNumChannels; ++i)
        strips[(size_t)i]->setBounds(
            mainRow.items[1 + (size_t)i].currentBounds.toNearestInt().reduced(2));
}

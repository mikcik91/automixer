#include "PluginEditor.h"

AutomixerAudioProcessorEditor::AutomixerAudioProcessorEditor(AutomixerAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p), bankOverview(processor.channelStates),
      controlPanel(processor.apvts, processor.globalState) {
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

    presetBox.setTextWhenNothingSelected("Preset Manager");
    presetBox.setEnabled(false);
    addAndMakeVisible(presetBox);

    bypassButton.setEnabled(false);
    addAndMakeVisible(bypassButton);

    versionLabel.setText("v1.0.0  |  C++20 JUCE", juce::dontSendNotification);
    versionLabel.setJustificationType(juce::Justification::centredRight);
    versionLabel.setFont(juce::Font(juce::FontOptions{12.0f}));
    versionLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(versionLabel);

    setSize(1400, 760);
    setResizable(true, true);
}

AutomixerAudioProcessorEditor::~AutomixerAudioProcessorEditor() = default;

void AutomixerAudioProcessorEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff2b2b2e));
}

void AutomixerAudioProcessorEditor::resized() {
    auto b = getLocalBounds().reduced(4);

    titleLabel.setBounds(b.removeFromTop(30));

    auto      footer = b.removeFromBottom(32);
    const int fw     = footer.getWidth();
    dspLoadLabel.setBounds(footer.removeFromLeft(fw / 6));
    latencyLabel.setBounds(footer.removeFromLeft(fw / 6));
    presetBox.setBounds(footer.removeFromLeft(fw / 4).reduced(8, 2));
    bypassButton.setBounds(footer.removeFromLeft(fw / 8).reduced(4, 2));
    versionLabel.setBounds(footer);

    b.reduce(0, 4);

    juce::FlexBox main;
    main.flexDirection = juce::FlexBox::Direction::row;
    main.items.add(juce::FlexItem(bankOverview).withFlex(0.0f).withMinWidth(190.0f));
    main.items.add(juce::FlexItem().withFlex(0.05f));

    juce::FlexBox stripsRow;
    stripsRow.flexDirection = juce::FlexBox::Direction::row;
    for (auto& strip : strips)
        stripsRow.items.add(juce::FlexItem(*strip).withFlex(1.0f));
    main.items.add(juce::FlexItem(stripsRow).withFlex(1.0f));
    main.items.add(juce::FlexItem().withFlex(0.05f));
    main.items.add(juce::FlexItem(controlPanel).withFlex(0.0f).withMinWidth(300.0f));

    main.performLayout(b);
}

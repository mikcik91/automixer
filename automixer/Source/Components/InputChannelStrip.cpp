/*
  ==============================================================================

    InputChannelStrip.cpp

  ==============================================================================
*/

#include "InputChannelStrip.h"

InputChannelStrip::InputChannelStrip(int idx, automixer::ChannelState& s)
    : channelIndex(idx), state(s)
{
    const auto labelColour = juce::Colours::lightgrey;
    const juce::Font smallFont { juce::FontOptions { 11.0f } };
    const juce::Font midFont   { juce::FontOptions { 12.0f } };

    addAndMakeVisible(channelLabel);
    channelLabel.setText("CH " + juce::String(channelIndex + 1), juce::dontSendNotification);
    channelLabel.setJustificationType(juce::Justification::centred);
    channelLabel.setFont(midFont);
    channelLabel.setColour(juce::Label::textColourId, labelColour);

    addAndMakeVisible(inputGainLabel);
    inputGainLabel.setText("Gain", juce::dontSendNotification);
    inputGainLabel.setJustificationType(juce::Justification::centred);
    inputGainLabel.setFont(smallFont);
    inputGainLabel.setColour(juce::Label::textColourId, labelColour);

    addAndMakeVisible(inputGainKnob);
    inputGainKnob.setRange(-60.0, 18.0, 0.1);
    inputGainKnob.setValue(0.0, juce::dontSendNotification);
    inputGainKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    inputGainKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 14);
    inputGainKnob.setColour(juce::Slider::textBoxTextColourId, labelColour);
    inputGainKnob.onValueChange = [this]
    {
        state.inputGainDb.store(static_cast<float>(inputGainKnob.getValue()));
    };

    addAndMakeVisible(attenuationLabel);
    attenuationLabel.setText("Att", juce::dontSendNotification);
    attenuationLabel.setJustificationType(juce::Justification::centred);
    attenuationLabel.setFont(smallFont);
    attenuationLabel.setColour(juce::Label::textColourId, labelColour);

    addAndMakeVisible(attenuationKnob);
    attenuationKnob.setRange(-60.0, 0.0, 0.1);
    attenuationKnob.setValue(0.0, juce::dontSendNotification);
    attenuationKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    attenuationKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 14);
    attenuationKnob.setColour(juce::Slider::textBoxTextColourId, labelColour);
    attenuationKnob.setEnabled(false); // driven by automixer in auto mode
    attenuationKnob.onValueChange = [this]
    {
        if (state.manualMode.load())
            state.attenuationDb.store(static_cast<float>(attenuationKnob.getValue()));
    };

    addAndMakeVisible(meter);

    addAndMakeVisible(levelLabel);
    levelLabel.setJustificationType(juce::Justification::centred);
    levelLabel.setFont(smallFont);
    levelLabel.setColour(juce::Label::textColourId, labelColour);

    auto setupButton = [&](juce::ToggleButton& btn)
    {
        addAndMakeVisible(btn);
        btn.setColour(juce::ToggleButton::textColourId, labelColour);
    };
    setupButton(muteButton);
    setupButton(soloButton);
    setupButton(autoButton);
    setupButton(manualButton);

    autoButton.setToggleState(true, juce::dontSendNotification);
    manualButton.setToggleState(false, juce::dontSendNotification);

    muteButton.onClick   = [this] { state.muted.store(muteButton.getToggleState()); };
    soloButton.onClick   = [this] { state.solo.store(soloButton.getToggleState()); };
    autoButton.onClick   = [this]
    {
        const bool isAuto = autoButton.getToggleState();
        manualButton.setToggleState(!isAuto, juce::dontSendNotification);
        state.manualMode.store(!isAuto);
        attenuationKnob.setEnabled(!isAuto);
    };
    manualButton.onClick = [this]
    {
        const bool isManual = manualButton.getToggleState();
        autoButton.setToggleState(!isManual, juce::dontSendNotification);
        state.manualMode.store(isManual);
        attenuationKnob.setEnabled(isManual);
    };

    setSize(90, 420);
    startTimerHz(30);
}

InputChannelStrip::~InputChannelStrip()
{
    stopTimer();
}

void InputChannelStrip::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
    g.setColour(juce::Colours::grey);
    g.drawRect(getLocalBounds().toFloat(), 0.5f);

    // Active indicator dot
    g.setColour(state.active.load() ? juce::Colours::lime : juce::Colours::darkgrey);
    g.fillEllipse(juce::Rectangle<float>(getWidth() / 2.0f - 4.0f, 24.0f, 8.0f, 8.0f));
}

void InputChannelStrip::resized()
{
    auto b = getLocalBounds().reduced(4);

    channelLabel.setBounds(b.removeFromTop(18));
    b.removeFromTop(16); // active dot space

    inputGainLabel.setBounds(b.removeFromTop(14));
    inputGainKnob.setBounds(b.removeFromTop(58).reduced(2));

    attenuationLabel.setBounds(b.removeFromTop(14));
    attenuationKnob.setBounds(b.removeFromTop(58).reduced(2));

    levelLabel.setBounds(b.removeFromTop(16));
    meter.setBounds(b.removeFromTop(120).reduced(2));

    auto btnRow = b.removeFromBottom(22);
    const int bw = btnRow.getWidth() / 2;
    muteButton.setBounds(btnRow.removeFromLeft(bw).reduced(1));
    soloButton.setBounds(btnRow.removeFromLeft(bw).reduced(1));

    auto btnRow2 = b.removeFromBottom(22);
    const int bw2 = btnRow2.getWidth() / 2;
    autoButton.setBounds(btnRow2.removeFromLeft(bw2).reduced(1));
    manualButton.setBounds(btnRow2.removeFromLeft(bw2).reduced(1));
}

void InputChannelStrip::timerCallback()
{
    const float rms = state.rmsDb.load();
    meter.setLevel(juce::jlimit(-70.0f, 10.0f, rms));

    auto fmt = [](float v)
    {
        if (v <= -99.0f) return juce::String("-inf");
        return juce::String(v, 1);
    };
    levelLabel.setText(fmt(rms), juce::dontSendNotification);

    // Reflect auto attenuation in the knob (read-only in auto mode)
    if (!state.manualMode.load())
        attenuationKnob.setValue(state.attenuationDb.load(), juce::dontSendNotification);

    // Sync button visuals with state
    if (muteButton.getToggleState() != state.muted.load())
        muteButton.setToggleState(state.muted.load(), juce::dontSendNotification);

    repaint();
}

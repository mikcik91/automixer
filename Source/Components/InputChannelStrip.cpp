#include "../AutomixerLookAndFeel.h"

#include "InputChannelStrip.h"

#include <cmath>

InputChannelStrip::InputChannelStrip(int idx, juce::AudioProcessorValueTreeState& ats,
                                     automixer::ChannelState& s)
    : channelIndex(idx), state(s),
      inputGainAttach(ats, param::Ids::channelInputGain(idx), inputGainKnob),
      manualGainAttach(ats, param::Ids::channelManualGain(idx), manualGainFader),
      priorityAttach(ats, param::Ids::channelPriority(idx), priorityKnob),
      soloAttach(ats, param::Ids::channelSolo(idx), soloButton),
      muteAttach(ats, param::Ids::channelMute(idx), muteButton),
      modeAttach(
          *ats.getParameter(param::Ids::channelMode(idx)),
          [this](float v) {
              const bool isAuto = (int)v == 0;
              autoButton.setToggleState(isAuto, juce::dontSendNotification);
              manualGainFader.setEnabled(!isAuto);
          },
          nullptr) {
    const auto       labelColour = automixer::ui::textDim;
    const juce::Font smallFont{juce::FontOptions{11.0f}};
    const juce::Font midFont{juce::FontOptions{12.0f}.withStyle("Bold")};

    addAndMakeVisible(channelLabel);
    channelLabel.setText("CH " + juce::String(channelIndex + 1), juce::dontSendNotification);
    channelLabel.setJustificationType(juce::Justification::centred);
    channelLabel.setFont(midFont);
    channelLabel.setColour(juce::Label::textColourId, automixer::ui::text);

    addAndMakeVisible(meter);

    addAndMakeVisible(inputGainLabel);
    inputGainLabel.setText("INPUT GAIN", juce::dontSendNotification);
    inputGainLabel.setJustificationType(juce::Justification::centred);
    inputGainLabel.setFont(smallFont);
    inputGainLabel.setColour(juce::Label::textColourId, labelColour);

    addAndMakeVisible(inputGainKnob);
    inputGainKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    inputGainKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 14);
    inputGainKnob.setColour(juce::Slider::textBoxTextColourId, labelColour);

    addAndMakeVisible(priorityLabel);
    priorityLabel.setText("PRIORITY", juce::dontSendNotification);
    priorityLabel.setJustificationType(juce::Justification::centred);
    priorityLabel.setFont(smallFont);
    priorityLabel.setColour(juce::Label::textColourId, labelColour);

    addAndMakeVisible(priorityKnob);
    priorityKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    priorityKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 14);
    priorityKnob.textFromValueFunction = nullptr;
    priorityKnob.setNumDecimalPlacesToDisplay(1);
    priorityKnob.setColour(juce::Slider::textBoxTextColourId, labelColour);

    addAndMakeVisible(manualGainFader);
    manualGainFader.setSliderStyle(juce::Slider::LinearVertical);
    manualGainFader.setTextBoxStyle(juce::Slider::TextBoxAbove, false, 40, 14);
    manualGainFader.setColour(juce::Slider::textBoxTextColourId, labelColour);

    auto setupButton = [&](juce::ToggleButton& btn, juce::Colour onColour) {
        addAndMakeVisible(btn);
        btn.setColour(juce::ToggleButton::textColourId, labelColour);
        btn.setColour(juce::ToggleButton::tickColourId, onColour);
        btn.setClickingTogglesState(true);
    };
    setupButton(soloButton, automixer::ui::meterMid);
    setupButton(muteButton, automixer::ui::meterHi);
    setupButton(autoButton, automixer::ui::accent);

    autoButton.onClick = [this] {
        modeAttach.setValueAsCompleteGesture(autoButton.getToggleState() ? 0.0f : 1.0f);
    };

    addAndMakeVisible(attenuationLabel);
    attenuationLabel.setJustificationType(juce::Justification::centred);
    attenuationLabel.setFont(smallFont);
    attenuationLabel.setColour(juce::Label::textColourId, labelColour);

    modeAttach.sendInitialUpdate();

    setSize(96, 460);
    startTimerHz(30);
}

InputChannelStrip::~InputChannelStrip() {
    stopTimer();
}

void InputChannelStrip::paint(juce::Graphics& g) {
    g.fillAll(automixer::ui::panel);
    g.setColour(automixer::ui::border);
    g.drawRect(getLocalBounds().toFloat(), 1.0f);

    // Active indicator dot
    g.setColour(state.active.load() ? automixer::ui::meterLo : automixer::ui::border);
    g.fillEllipse(juce::Rectangle<float>(getWidth() / 2.0f - 4.0f, 20.0f, 8.0f, 8.0f));

    // Gain-reduction bar: full width = 20 dB of attenuation
    g.setColour(automixer::ui::border);
    g.fillRect(grBarBounds);
    const float att  = state.attenuationDb.load();
    const float frac = juce::jlimit(0.0f, 1.0f, -att / 20.0f);
    if (frac > 0.0f) {
        g.setColour(automixer::ui::accent);
        g.fillRect(grBarBounds.removeFromRight((int)std::lround(grBarBounds.getWidth() * frac)));
    }
}

void InputChannelStrip::resized() {
    auto b = getLocalBounds().reduced(4);

    channelLabel.setBounds(b.removeFromTop(18));
    b.removeFromTop(12); // active dot space

    auto knobLabel = b.removeFromTop(12);
    inputGainLabel.setBounds(knobLabel);
    inputGainKnob.setBounds(b.removeFromTop(60).reduced(2));

    auto      btnRow = b.removeFromTop(22);
    const int bw     = btnRow.getWidth() / 2;
    soloButton.setBounds(btnRow.removeFromLeft(bw).reduced(1));
    muteButton.setBounds(btnRow.removeFromLeft(bw).reduced(1));

    autoButton.setBounds(b.removeFromTop(22).reduced(1));

    priorityLabel.setBounds(b.removeFromTop(12));
    priorityKnob.setBounds(b.removeFromTop(48).reduced(2));

    grBarBounds = b.removeFromBottom(8).reduced(0, 2);

    auto      faderArea = b.removeFromTop(b.getHeight() - 18);
    const int faderW    = faderArea.getWidth() / 2;
    manualGainFader.setBounds(faderArea.removeFromLeft(faderW).reduced(2));
    meter.setBounds(faderArea.reduced(2));

    attenuationLabel.setBounds(b.removeFromBottom(18));
}

void InputChannelStrip::timerCallback() {
    meter.setLevel(juce::jlimit(-70.0f, 10.0f, state.rmsDb.load()));

    const float att = state.attenuationDb.load();
    attenuationLabel.setText(att <= -99.0f ? juce::String("-inf") : juce::String(att, 1) + " dB",
                             juce::dontSendNotification);

    repaint();
}

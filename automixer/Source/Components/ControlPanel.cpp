/*
  ==============================================================================

    ControlPanel.cpp

  ==============================================================================
*/

#include "ControlPanel.h"

ControlPanel::ControlPanel(automixer::GlobalState& s) : state(s)
{
    const auto labelColour = juce::Colours::lightgrey;
    const juce::Font smallFont { juce::FontOptions { 11.0f } };
    const juce::Font midFont   { juce::FontOptions { 12.0f } };

    auto setupLabel = [&](juce::Label& lbl, const juce::String& text, const juce::Font& font)
    {
        addAndMakeVisible(lbl);
        lbl.setText(text, juce::dontSendNotification);
        lbl.setJustificationType(juce::Justification::centred);
        lbl.setFont(font);
        lbl.setColour(juce::Label::textColourId, labelColour);
    };

    setupLabel(thresholdLabel, "Threshold", smallFont);
    addAndMakeVisible(thresholdKnob);
    thresholdKnob.setRange(-80.0, 0.0, 0.1);
    thresholdKnob.setValue(state.thresholdDb.load(), juce::dontSendNotification);
    thresholdKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    thresholdKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 55, 14);
    thresholdKnob.setColour(juce::Slider::textBoxTextColourId, labelColour);
    thresholdKnob.onValueChange = [this]
    {
        state.thresholdDb.store(static_cast<float>(thresholdKnob.getValue()));
    };

    setupLabel(maxNOMLabel, "Max NOM", smallFont);
    addAndMakeVisible(maxNOMSlider);
    maxNOMSlider.setRange(1.0, static_cast<double>(automixer::kNumChannels), 1.0);
    maxNOMSlider.setValue(state.maxNOM.load(), juce::dontSendNotification);
    maxNOMSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    maxNOMSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 40, 14);
    maxNOMSlider.setColour(juce::Slider::textBoxTextColourId, labelColour);
    maxNOMSlider.onValueChange = [this]
    {
        state.maxNOM.store(static_cast<int>(maxNOMSlider.getValue()));
    };

    setupLabel(currentNOMLabel, "NOM", smallFont);
    setupLabel(currentNOMValue, "0", midFont);

    setupLabel(masterPreLabel, "Pre FX", smallFont);
    addAndMakeVisible(masterPreKnob);
    masterPreKnob.setRange(-60.0, 18.0, 0.1);
    masterPreKnob.setValue(0.0, juce::dontSendNotification);
    masterPreKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    masterPreKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 55, 14);
    masterPreKnob.setColour(juce::Slider::textBoxTextColourId, labelColour);
    masterPreKnob.onValueChange = [this]
    {
        state.masterPreDb.store(static_cast<float>(masterPreKnob.getValue()));
    };

    setupLabel(masterPostLabel, "Post FX", smallFont);
    addAndMakeVisible(masterPostKnob);
    masterPostKnob.setRange(-60.0, 18.0, 0.1);
    masterPostKnob.setValue(0.0, juce::dontSendNotification);
    masterPostKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    masterPostKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 55, 14);
    masterPostKnob.setColour(juce::Slider::textBoxTextColourId, labelColour);
    masterPostKnob.onValueChange = [this]
    {
        state.masterPostDb.store(static_cast<float>(masterPostKnob.getValue()));
    };

    setupLabel(outLabel, "MASTER OUT", midFont);
    addAndMakeVisible(outMeterL);
    addAndMakeVisible(outMeterR);
    setupLabel(outLevelL, "-inf", smallFont);
    setupLabel(outLevelR, "-inf", smallFont);

    setSize(760, 170);
    startTimerHz(30);
}

ControlPanel::~ControlPanel()
{
    stopTimer();
}

void ControlPanel::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
    g.setColour(juce::Colours::grey);
    g.drawRect(getLocalBounds().toFloat(), 0.5f);
}

void ControlPanel::resized()
{
    auto b = getLocalBounds().reduced(6);

    // Right side: output meters
    auto outArea = b.removeFromRight(90);
    outLabel.setBounds(outArea.removeFromTop(16));
    auto meters = outArea.removeFromTop(110);
    outMeterL.setBounds(meters.removeFromLeft(30).reduced(2));
    outMeterR.setBounds(meters.reduced(2));
    outLevelL.setBounds(outArea.removeFromTop(14));
    outLevelR.setBounds(outArea.removeFromTop(14));

    // Remaining: knobs in a row
    auto row = b;
    auto cell = [&](int w) { return row.removeFromLeft(w); };

    auto thresholdCell = cell(90);
    thresholdLabel.setBounds(thresholdCell.removeFromTop(14));
    thresholdKnob.setBounds(thresholdCell.removeFromTop(70).reduced(4));

    auto maxNOMCell = cell(80);
    maxNOMLabel.setBounds(maxNOMCell.removeFromTop(14));
    maxNOMSlider.setBounds(maxNOMCell.removeFromTop(70).reduced(4));

    auto nomCell = cell(60);
    currentNOMLabel.setBounds(nomCell.removeFromTop(14));
    currentNOMValue.setBounds(nomCell.removeFromTop(30));

    auto preCell = cell(90);
    masterPreLabel.setBounds(preCell.removeFromTop(14));
    masterPreKnob.setBounds(preCell.removeFromTop(70).reduced(4));

    auto postCell = cell(90);
    masterPostLabel.setBounds(postCell.removeFromTop(14));
    masterPostKnob.setBounds(postCell.removeFromTop(70).reduced(4));
}

void ControlPanel::timerCallback()
{
    const int nom = state.currentNOM.load();
    currentNOMValue.setText(juce::String(nom), juce::dontSendNotification);

    const float preDb  = state.outRmsPreDb.load();
    const float postDb = state.outRmsPostDb.load();

    outMeterL.setLevel(juce::jlimit(-70.0f, 10.0f, preDb));
    outMeterR.setLevel(juce::jlimit(-70.0f, 10.0f, postDb));

    auto fmt = [](float v)
    {
        if (v <= -99.0f) return juce::String("-inf");
        return juce::String(v, 1);
    };
    outLevelL.setText(fmt(preDb), juce::dontSendNotification);
    outLevelR.setText(fmt(postDb), juce::dontSendNotification);

    repaint();
}

/*
  ==============================================================================

    OutputStereoChannel.cpp
    Modern JUCE port of the legacy stereo output channel strip.

  ==============================================================================
*/

#include "OutputStereoChannel.h"

OutputStereoChannel::OutputStereoChannel(int newOutChannelsNr)
    : outChannelsNr(newOutChannelsNr)
{
    labelColour = juce::Colours::lightgrey;

    const juce::Font font(12.0f);
    const juce::Font font2(13.0f);

    // Level labels
    addAndMakeVisible(levelLabel1);
    levelLabel1.setJustificationType(juce::Justification::centred);
    levelLabel1.setColour(juce::Label::textColourId, labelColour);

    addAndMakeVisible(levelLabel2);
    levelLabel2.setJustificationType(juce::Justification::centred);
    levelLabel2.setColour(juce::Label::textColourId, labelColour);

    // Output number labels
    addAndMakeVisible(outputNr1);
    outputNr1.setJustificationType(juce::Justification::centred);
    outputNr1.setFont(font2);
    outputNr1.setColour(juce::Label::textColourId, labelColour);
    outputNr1.setText("MASTER PRE", juce::dontSendNotification);

    addAndMakeVisible(outputNr2);
    outputNr2.setJustificationType(juce::Justification::centred);
    outputNr2.setFont(font2);
    outputNr2.setColour(juce::Label::textColourId, labelColour);
    outputNr2.setText("MASTER POST", juce::dontSendNotification);

    // FX labels
    addAndMakeVisible(preFxLabel);
    preFxLabel.setJustificationType(juce::Justification::centred);
    preFxLabel.setFont(font);
    preFxLabel.setColour(juce::Label::textColourId, labelColour);
    preFxLabel.setText("PreFX Gain", juce::dontSendNotification);

    addAndMakeVisible(postFxLabel);
    postFxLabel.setJustificationType(juce::Justification::centred);
    postFxLabel.setFont(font);
    postFxLabel.setColour(juce::Label::textColourId, labelColour);
    postFxLabel.setText("PostFX Gain", juce::dontSendNotification);

    // Gain sliders
    addAndMakeVisible(preFxGain);
    preFxGain.setRange(-60.0, 18.0, 0.01);
    preFxGain.setValue(0.0);
    preFxGain.setTextValueSuffix(" dB");
    preFxGain.setSliderStyle(juce::Slider::Rotary);
    preFxGain.setTextBoxStyle(juce::Slider::TextBoxAbove, false, 60, 15);

    addAndMakeVisible(postFxGain);
    postFxGain.setRange(-60.0, 18.0, 0.01);
    postFxGain.setValue(0.0);
    postFxGain.setTextValueSuffix(" dB");
    postFxGain.setSliderStyle(juce::Slider::Rotary);
    postFxGain.setTextBoxStyle(juce::Slider::TextBoxAbove, false, 60, 15);

    // Meters
    for (int i = 0; i < outChannelsNr && i < 2; ++i)
        addAndMakeVisible(outMeterArray[static_cast<size_t>(i)]);

    // Meter scale labels
    const juce::StringArray meterTexts = {
        "-60", "-40", "-28", "-20", "-16", "-12", "-8",
        "-4", "-2", " 0", " 2", " 4", " 6", " 8"
    };

    for (int i = 0; i < 14; ++i)
    {
        auto* label = meterLabels.add(new juce::Label());
        addAndMakeVisible(label);
        label->setJustificationType(juce::Justification::centred);
        label->setFont(font);
        label->setColour(juce::Label::textColourId, labelColour);
        label->setText(meterTexts[i], juce::dontSendNotification);
    }

    setSize(170, 280);
    setMute(false);
    startTimerHz(30);
}

OutputStereoChannel::~OutputStereoChannel()
{
    stopTimer();
}

void OutputStereoChannel::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
    g.setColour(juce::Colours::lightgrey);
    g.drawRect(getLocalBounds().toFloat(), 0.2f);
}

void OutputStereoChannel::resized()
{
    const int x = 20;
    const int y = 50;
    const int compWidth = 47;

    outputNr1.setBounds(15, y - 35, 70, 20);
    preFxLabel.setBounds(15, y - 10, 60, 20);
    preFxGain.setBounds(10, y + 10, 70, 70);
    levelLabel1.setBounds(x, y + 70, compWidth, 20);
    outMeterArray[0].setBounds(x + 2.5, y + 90, compWidth, 200);

    outputNr2.setBounds(x + 70, y - 35, 70, 20);
    postFxLabel.setBounds(x + 80, y - 10, 60, 20);
    postFxGain.setBounds(x + 75, y + 10, 70, 70);
    levelLabel2.setBounds(x + 85, y + 70, compWidth, 20);
    outMeterArray[1].setBounds(x + 87, y + 90, compWidth, 200);

    const float r = outMeterArray[0].getRatio();
    for (int i = 0; i < 14; ++i)
        meterLabels[i]->setBounds(x + 38, (y + 275) - static_cast<int>(i * r), 60, static_cast<int>(r));
}

void OutputStereoChannel::setCurrentRMS1(float newRMS)
{
    currentRMS1 = juce::jlimit(-outMeterArray[0].getMeterSize() + 10.0f, 10.0f, newRMS);
}

void OutputStereoChannel::setCurrentRMS2(float newRMS)
{
    currentRMS2 = juce::jlimit(-outMeterArray[1].getMeterSize() + 10.0f, 10.0f, newRMS);
}

void OutputStereoChannel::setMute(bool newMute)
{
    mute = newMute;
}

void OutputStereoChannel::timerCallback()
{
    outMeterArray[0].setLevel(currentRMS1);
    outMeterArray[1].setLevel(currentRMS2);

    auto formatLevel = [](float v) -> juce::String
    {
        v = std::round(v * 100.0f) / 100.0f;
        return (v == -60.0f) ? juce::String(v) + ".00" : juce::String(v);
    };

    levelLabel1.setText(formatLevel(currentRMS1), juce::dontSendNotification);
    levelLabel2.setText(formatLevel(currentRMS2), juce::dontSendNotification);
}

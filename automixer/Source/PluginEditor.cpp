/*
  ==============================================================================

    PluginEditor.cpp

  ==============================================================================
*/

#include "PluginEditor.h"

AutomixerAudioProcessorEditor::AutomixerAudioProcessorEditor(AutomixerAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    for (int i = 0; i < automixer::kNumChannels; ++i)
    {
        strips[i] = std::make_unique<InputChannelStrip>(i, processor.channelStates[i]);
        addAndMakeVisible(*strips[i]);
    }

    controlPanel = std::make_unique<ControlPanel>(processor.globalState);
    addAndMakeVisible(*controlPanel);

    setSize(8 * 90 + 16, 420 + 170 + 16);
    setResizable(true, true);
}

AutomixerAudioProcessorEditor::~AutomixerAudioProcessorEditor() = default;

void AutomixerAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void AutomixerAudioProcessorEditor::resized()
{
    auto b = getLocalBounds().reduced(8);

    controlPanel->setBounds(b.removeFromBottom(controlPanel->getHeight()));

    const int stripW = b.getWidth() / automixer::kNumChannels;
    for (int i = 0; i < automixer::kNumChannels; ++i)
        strips[i]->setBounds(b.removeFromLeft(stripW).reduced(2));
}

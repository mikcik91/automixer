/*
  ==============================================================================

    PluginEditor.cpp
    Modern JUCE editor for the Automixer plugin.

  ==============================================================================
*/

#include "PluginEditor.h"

AutomixerAudioProcessorEditor::AutomixerAudioProcessorEditor(AutomixerAudioProcessor& p)
    : AudioProcessorEditor(&p),
      processorRef(p),
      outputChannel(2)
{
    addAndMakeVisible(outputChannel);
    setSize(800, 600);
}

AutomixerAudioProcessorEditor::~AutomixerAudioProcessorEditor() = default;

void AutomixerAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void AutomixerAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    outputChannel.setBounds(bounds.removeFromRight(170).reduced(5));
}

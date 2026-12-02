#include "ControlPanel.h"

#include "../AutomixerLookAndFeel.h"

namespace {
juce::Label* makeLabel(juce::Label& lbl, const juce::String& text, float fontSize,
                       bool bold = false) {
    lbl.setText(text, juce::dontSendNotification);
    lbl.setJustificationType(juce::Justification::centred);
    auto options = juce::FontOptions{fontSize};
    if (bold)
        options = options.withStyle("Bold");
    lbl.setFont(juce::Font(options));
    lbl.setColour(juce::Label::textColourId, automixer::ui::textDim);
    return &lbl;
}

void setupKnob(juce::Slider& knob) {
    knob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    knob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 14);
    knob.textFromValueFunction = nullptr;
    knob.setNumDecimalPlacesToDisplay(1);
    knob.setColour(juce::Slider::textBoxTextColourId, automixer::ui::textDim);
}
} // namespace

ControlPanel::ControlPanel(juce::AudioProcessorValueTreeState& ats, automixer::GlobalState& s)
    : state(s), thresholdAttach(ats, param::Ids::threshold, thresholdKnob),
      attackAttach(ats, param::Ids::attack, attackKnob),
      releaseAttach(ats, param::Ids::release, releaseKnob),
      maxNOMAttach(ats, param::Ids::maxNOM, maxNOMKnob),
      algorithmAttach(ats, param::Ids::algorithm, algorithmToggle),
      masterPreAttach(ats, param::Ids::masterPre, masterPreKnob),
      masterPostAttach(ats, param::Ids::masterPost, masterPostKnob),
      masterBypassAttach(ats, param::Ids::masterFxBypass, masterBypass),
      eqLowAttach(ats, param::Ids::eqLow, eqLowKnob),
      eqMidAttach(ats, param::Ids::eqMid, eqMidKnob),
      eqHighAttach(ats, param::Ids::eqHigh, eqHighKnob),
      eqBypassAttach(ats, param::Ids::eqBypass, eqBypass),
      compThresholdAttach(ats, param::Ids::compThreshold, compThresholdKnob),
      compRatioAttach(ats, param::Ids::compRatio, compRatioKnob),
      compMakeupAttach(ats, param::Ids::compMakeup, compMakeupKnob),
      compBypassAttach(ats, param::Ids::compBypass, compBypass) {
    algorithmParam = ats.getRawParameterValue(param::Ids::algorithm);
    addAndMakeVisible(algorithmToggle);
    algorithmToggle.setColour(juce::ToggleButton::textColourId, automixer::ui::textDim);

    for (auto* knob : {&thresholdKnob, &attackKnob, &releaseKnob, &maxNOMKnob, &masterPreKnob,
                       &masterPostKnob, &eqLowKnob, &eqMidKnob, &eqHighKnob, &compThresholdKnob,
                       &compRatioKnob, &compMakeupKnob}) {
        setupKnob(*knob);
        addAndMakeVisible(*knob);
    }
    maxNOMKnob.setNumDecimalPlacesToDisplay(0);

    for (auto* lbl : {&thresholdLabel, &attackLabel, &releaseLabel, &maxNOMLabel, &nomLabel,
                      &systemGainLabel, &masterPreLabel, &masterPostLabel, &eqLowLabel, &eqMidLabel,
                      &eqHighLabel, &compThresholdLabel, &compRatioLabel, &compMakeupLabel})
        addAndMakeVisible(*lbl);

    makeLabel(thresholdLabel, "GATE THRESHOLD", 10.0f);
    makeLabel(attackLabel, "ATTACK", 10.0f);
    makeLabel(releaseLabel, "RELEASE", 10.0f);
    makeLabel(maxNOMLabel, "MAX NOM", 10.0f);
    makeLabel(nomLabel, "ACTIVE NOM COUNT", 10.0f);
    makeLabel(systemGainLabel, "TOTAL SYSTEM GAIN", 10.0f);
    makeLabel(nomValue, "0.0dB", 13.0f, true);
    makeLabel(systemGainValue, "0.0dB", 13.0f, true);
    nomValue.setColour(juce::Label::textColourId, automixer::ui::accent);
    systemGainValue.setColour(juce::Label::textColourId, automixer::ui::accent);

    addAndMakeVisible(outMeterL);
    addAndMakeVisible(outMeterR);
    makeLabel(masterPreLabel, "PRE", 10.0f);
    makeLabel(masterPostLabel, "POST", 10.0f);

    for (auto* toggle : {&masterBypass, &eqBypass, &compBypass}) {
        addAndMakeVisible(*toggle);
        toggle->setColour(juce::ToggleButton::textColourId, automixer::ui::textDim);
    }

    for (auto* knob :
         {&eqLowKnob, &eqMidKnob, &eqHighKnob, &compThresholdKnob, &compRatioKnob, &compMakeupKnob})
        knob->setEnabled(true);

    makeLabel(eqLowLabel, "Low", 10.0f);
    makeLabel(eqMidLabel, "Mid", 10.0f);
    makeLabel(eqHighLabel, "High", 10.0f);
    makeLabel(compThresholdLabel, "Threshold", 10.0f);
    makeLabel(compRatioLabel, "Ratio", 10.0f);
    makeLabel(compMakeupLabel, "Makeup Gain", 10.0f);

    startTimerHz(30);
}

ControlPanel::~ControlPanel() {
    stopTimer();
}

void ControlPanel::paint(juce::Graphics& g) {
    g.fillAll(automixer::ui::panel);

    g.setColour(automixer::ui::text);
    g.setFont(juce::Font(juce::FontOptions{13.0f}.withStyle("Bold")));

    auto header = [this, &g](int y, const juce::String& text) {
        g.drawText(text, juce::Rectangle<int>(0, y, getWidth(), 22), juce::Justification::centred);
    };
    header(0, "GLOBAL AUTOMIXER CONTROLS");

    g.setColour(automixer::ui::border);
    g.drawRect(getLocalBounds().toFloat(), 1.0f);

    g.setColour(automixer::ui::text);
    g.setFont(juce::Font(juce::FontOptions{13.0f}.withStyle("Bold")));
    g.drawText("GLOBAL AUTOMIXER CONTROLS", juce::Rectangle<int>(0, 0, getWidth(), 22),
               juce::Justification::centred);

    auto section = [&g](const juce::Rectangle<int>& r, const juce::String& text) {
        g.setColour(automixer::ui::border);
        g.drawRect(r.toFloat(), 1.0f);
        g.setColour(automixer::ui::text);
        g.setFont(juce::Font(juce::FontOptions{12.0f}.withStyle("Bold")));
        g.drawText(text, r.withHeight(22), juce::Justification::centred);
    };
    section(masterSection, "MASTER & FX");
    section(eqSection, "3-BAND EQ");
    section(compSection, "MASTER COMPRESSOR");
}

void ControlPanel::resized() {
    auto b = getLocalBounds().reduced(6);
    b.removeFromTop(24); // title

    auto row = [&](int h) { return b.removeFromTop(h); };

    algorithmToggle.setBounds(row(22).reduced(2));

    auto      knobs    = row(96);
    const int kw       = knobs.getWidth() / 4;
    auto      knobCell = [&](juce::Label& lbl, juce::Slider& k) {
        auto c = knobs.removeFromLeft(kw).reduced(1);
        lbl.setBounds(c.removeFromTop(14));
        k.setBounds(c);
    };
    knobCell(thresholdLabel, thresholdKnob);
    knobCell(attackLabel, attackKnob);
    knobCell(releaseLabel, releaseKnob);
    knobCell(maxNOMLabel, maxNOMKnob);

    b.removeFromTop(6);
    auto      readouts = row(24);
    const int rw       = readouts.getWidth() / 2;
    nomLabel.setBounds(readouts.removeFromLeft(rw / 2));
    nomValue.setBounds(readouts.removeFromLeft(rw / 2));
    systemGainLabel.setBounds(readouts.removeFromLeft(rw / 2));
    systemGainValue.setBounds(readouts);

    masterSection        = row(114);
    auto      masterArea = masterSection.withTrimmedTop(30);
    auto      meters     = masterArea.removeFromLeft(masterArea.getWidth() / 3);
    const int mh         = meters.getHeight() / 2;
    outMeterL.setBounds(meters.removeFromTop(mh).reduced(2));
    outMeterR.setBounds(meters.reduced(2));
    auto bypassCol = masterArea.removeFromLeft(56);
    masterBypass.setBounds(bypassCol.withSizeKeepingCentre(juce::jmin(48, bypassCol.getWidth()),
                                                           juce::jmin(30, bypassCol.getHeight())));
    const int kw2        = masterArea.getWidth() / 2;
    auto      masterCell = [&](juce::Label& lbl, juce::Slider& k) {
        auto c = masterArea.removeFromLeft(kw2).reduced(1);
        lbl.setBounds(c.removeFromBottom(14));
        k.setBounds(c);
    };
    masterCell(masterPreLabel, masterPreKnob);
    masterCell(masterPostLabel, masterPostKnob);

    eqSection        = row(114);
    auto eqArea      = eqSection.withTrimmedTop(30);
    auto eqBypassCol = eqArea.removeFromLeft(56);
    eqBypass.setBounds(eqBypassCol.withSizeKeepingCentre(juce::jmin(48, eqBypassCol.getWidth()),
                                                         juce::jmin(32, eqBypassCol.getHeight())));
    const int kw3    = eqArea.getWidth() / 3;
    auto      eqCell = [&](juce::Label& lbl, juce::Slider& k) {
        auto c = eqArea.removeFromLeft(kw3).reduced(1);
        lbl.setBounds(c.removeFromBottom(14));
        k.setBounds(c);
    };
    eqCell(eqLowLabel, eqLowKnob);
    eqCell(eqMidLabel, eqMidKnob);
    eqCell(eqHighLabel, eqHighKnob);

    compSection        = row(112);
    auto compArea      = compSection.withTrimmedTop(28);
    auto compBypassCol = compArea.removeFromLeft(56);
    compBypass.setBounds(compBypassCol.withSizeKeepingCentre(
        juce::jmin(48, compBypassCol.getWidth()), juce::jmin(32, compBypassCol.getHeight())));
    const int kw4      = compArea.getWidth() / 3;
    auto      compCell = [&](juce::Label& lbl, juce::Slider& k) {
        auto c = compArea.removeFromLeft(kw4).reduced(1);
        lbl.setBounds(c.removeFromBottom(14));
        k.setBounds(c);
    };
    compCell(compThresholdLabel, compThresholdKnob);
    compCell(compRatioLabel, compRatioKnob);
    compCell(compMakeupLabel, compMakeupKnob);
}

void ControlPanel::timerCallback() {
    const bool dugan = algorithmParam->load(std::memory_order_relaxed) > 0.5f;
    algorithmToggle.setButtonText(dugan ? "DUGAN GAIN-SHARING" : "GATED NOM");

    nomValue.setText(juce::String(state.currentNOM.load()) + " open", juce::dontSendNotification);

    const float totalDb = state.masterPreDb.load() + state.masterPostDb.load();
    systemGainValue.setText(juce::String(totalDb, 1) + " dB", juce::dontSendNotification);

    outMeterL.setLevel(juce::jlimit(-70.0f, 10.0f, state.outRmsPreDb.load()));
    outMeterR.setLevel(juce::jlimit(-70.0f, 10.0f, state.outRmsPostDb.load()));

    repaint();
}

#include "../AutomixerLookAndFeel.h"

#include "SimpleMeter.h"

SimpleMeter::SimpleMeter() {
    setOpaque(false);
}

void SimpleMeter::paint(juce::Graphics& g) {
    g.fillAll(automixer::ui::meterOff);

    const auto  bounds = getLocalBounds().toFloat();
    const float cellH  = bounds.getHeight() / static_cast<float>(numElements);
    const float gap    = cellH * 0.55f; // thin bars, tight spacing
    const float barH   = cellH - gap;
    const int   block  = levelToBlock();

    // Draw from bottom (i=0) up; colour thresholds green -> amber -> red
    for (int i = 0; i < numElements; ++i) {
        const float y = bounds.getBottom() - static_cast<float>(i + 1) * cellH + gap * 0.5f;

        if (i < block) {
            const float frac = static_cast<float>(i) / static_cast<float>(numElements - 1);
            if (frac < 0.6f)
                g.setColour(automixer::ui::meterLo);
            else if (frac < 0.85f)
                g.setColour(automixer::ui::meterMid);
            else
                g.setColour(automixer::ui::meterHi);
        } else {
            g.setColour(automixer::ui::meterOff);
        }

        g.fillRect(bounds.getX() + 1.0f, y, bounds.getWidth() - 2.0f, barH);
    }
}

int SimpleMeter::levelToBlock() const noexcept {
    // Map -70 dB .. +10 dB onto [0, numElements]
    constexpr float lo = -70.0f;
    constexpr float hi = 10.0f;
    const float     t  = juce::jlimit(0.0f, 1.0f, (level - lo) / (hi - lo));
    return juce::jlimit(0, numElements, static_cast<int>(t * numElements + 0.5f));
}

void SimpleMeter::setLevel(float newLevel) {
    level = juce::jlimit(-100.0f, 10.0f, newLevel);
    repaint();
}

void SimpleMeter::setNumElements(int newNumEl) {
    numElements = juce::jmax(1, newNumEl);
    repaint();
}

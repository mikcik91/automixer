#pragma once
#pragma once

#include <juce_graphics/juce_graphics.h>
#include <juce_gui_basics/juce_gui_basics.h>

// Graphite-navy theme: deep slate surfaces, white/blue-gray text, electric
// cyan accent. All UI components share the palette below.
// (Nested namespaces: the plugin target compiles as C++14/17.)
namespace automixer {
namespace ui {
inline const juce::Colour bg{0xff12151b};        // window background
inline const juce::Colour panel{0xff1b2028};     // panels / strips
inline const juce::Colour panelHi{0xff232b36};   // buttons, inset surfaces
inline const juce::Colour border{0xff2a3140};    // subtle outlines
inline const juce::Colour text{0xffffffff};      // primary labels
inline const juce::Colour textDim{0xff8b95a8};   // secondary text
inline const juce::Colour accent{0xff22d3ee};    // electric cyan
inline const juce::Colour accentHi{0xff67e0f4};  // hovered accent
inline const juce::Colour meterLo{0xff0e7490};   // deep teal
inline const juce::Colour meterMid{0xff22d3ee};  // cyan
inline const juce::Colour meterHi{0xff6ee7b7};   // mint green
inline const juce::Colour meterClip{0xffeab308}; // gold: clipping indicator
inline const juce::Colour meterOff{0xff151a21};  // unlit segments
inline const juce::Colour soloOn{0xffeab308};    // solo button (gold)
inline const juce::Colour muteOn{0xffe05252};    // mute button (red)
inline const juce::Colour activeDot{0xff6ee7b7}; // channel active indicator
} // namespace ui
} // namespace automixer

class AutomixerLookAndFeel : public juce::LookAndFeel_V4 {
  public:
    AutomixerLookAndFeel() {
        setColour(juce::Slider::backgroundColourId, automixer::ui::bg);
        setColour(juce::Slider::trackColourId, automixer::ui::accent);
        setColour(juce::Slider::thumbColourId, automixer::ui::accent);
        setColour(juce::Slider::rotarySliderFillColourId, automixer::ui::accent);
        setColour(juce::Slider::textBoxBackgroundColourId, automixer::ui::panel);
        setColour(juce::Slider::textBoxOutlineColourId, automixer::ui::border);
        setColour(juce::Slider::textBoxTextColourId, automixer::ui::textDim);

        setColour(juce::ComboBox::backgroundColourId, automixer::ui::panel);
        setColour(juce::ComboBox::outlineColourId, automixer::ui::border);
        setColour(juce::ComboBox::arrowColourId, automixer::ui::accent);
        setColour(juce::ComboBox::textColourId, automixer::ui::text);
        setColour(juce::PopupMenu::backgroundColourId, automixer::ui::panel);
        setColour(juce::PopupMenu::highlightedBackgroundColourId, automixer::ui::accent);
        setColour(juce::PopupMenu::highlightedTextColourId, automixer::ui::bg);
        setColour(juce::PopupMenu::textColourId, automixer::ui::text);

        setColour(juce::TextButton::buttonColourId, automixer::ui::panelHi);
        setColour(juce::TextButton::buttonOnColourId, automixer::ui::accent);
        setColour(juce::TextButton::textColourOffId, automixer::ui::text);
        setColour(juce::TextButton::textColourOnId, automixer::ui::bg);

        setColour(juce::ToggleButton::tickColourId, automixer::ui::accent);
        setColour(juce::ToggleButton::tickDisabledColourId, automixer::ui::border);
    }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h, float sliderPos,
                          float rotaryStartAngle, float rotaryEndAngle, juce::Slider&) override {
        const auto  bounds = juce::Rectangle<float>((float)x, (float)y, (float)w, (float)h);
        const float radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.5f - 2.0f;
        const auto  centre = bounds.getCentre();
        const float angle  = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

        juce::Path track;
        track.addCentredArc(centre.x, centre.y, radius, radius, 0.0f, rotaryStartAngle,
                            rotaryEndAngle, true);
        g.setColour(automixer::ui::border);
        g.strokePath(track, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));

        if (sliderPos > 0.0f) {
            juce::Path fill;
            fill.addCentredArc(centre.x, centre.y, radius, radius, 0.0f, rotaryStartAngle, angle,
                               true);
            g.setColour(automixer::ui::accent);
            g.strokePath(fill, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved,
                                                    juce::PathStrokeType::rounded));
        }

        g.setColour(automixer::ui::panel);
        g.fillEllipse(centre.x - radius * 0.55f, centre.y - radius * 0.55f, radius * 1.1f,
                      radius * 1.1f);
        g.setColour(automixer::ui::border);
        g.drawEllipse(centre.x - radius * 0.55f, centre.y - radius * 0.55f, radius * 1.1f,
                      radius * 1.1f, 1.0f);

        juce::Path pointer;
        pointer.startNewSubPath(centre.getPointOnCircumference(radius * 0.35f, angle));
        pointer.lineTo(centre.getPointOnCircumference(radius * 0.85f, angle));
        g.setColour(automixer::ui::accent);
        g.strokePath(pointer, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved,
                                                   juce::PathStrokeType::rounded));
    }

    void drawLinearSlider(juce::Graphics& g, int x, int y, int w, int h, float sliderPos,
                          float minSliderPos, float maxSliderPos, juce::Slider::SliderStyle style,
                          juce::Slider& slider) override {
        if (style != juce::Slider::LinearVertical && style != juce::Slider::LinearHorizontal) {
            LookAndFeel_V4::drawLinearSlider(g, x, y, w, h, sliderPos, minSliderPos, maxSliderPos,
                                             style, slider);
            return;
        }

        const auto trackBounds = juce::Rectangle<float>((float)x, (float)y, (float)w, (float)h);
        const bool vertical    = style == juce::Slider::LinearVertical;
        auto       track =
            vertical ? juce::Rectangle<float>(trackBounds.getCentreX() - 2.0f, trackBounds.getY(),
                                              4.0f, trackBounds.getHeight())
                           : juce::Rectangle<float>(trackBounds.getX(), trackBounds.getCentreY() - 2.0f,
                                              trackBounds.getWidth(), 4.0f);
        g.setColour(automixer::ui::border);
        g.fillRoundedRectangle(track, 2.0f);

        g.setColour(automixer::ui::accent);
        if (vertical) {
            const float thumbH = 12.0f;
            const float thumbY = juce::jlimit(trackBounds.getY(), trackBounds.getBottom() - thumbH,
                                              sliderPos - thumbH * 0.5f);
            g.fillRoundedRectangle(trackBounds.getX() + 2.0f, thumbY, trackBounds.getWidth() - 4.0f,
                                   thumbH, 3.0f);
        } else {
            const float thumbW = 12.0f;
            const float thumbX = juce::jlimit(trackBounds.getX(), trackBounds.getRight() - thumbW,
                                              sliderPos - thumbW * 0.5f);
            g.fillRoundedRectangle(thumbX, trackBounds.getY() + 2.0f, thumbW,
                                   trackBounds.getHeight() - 4.0f, 3.0f);
        }
    }

    void drawComboBox(juce::Graphics& g, int width, int height, bool, int, int, int, int,
                      juce::ComboBox& box) override {
        auto bounds = juce::Rectangle<float>(0.0f, 0.0f, (float)width, (float)height);
        g.setColour(box.findColour(juce::ComboBox::backgroundColourId));
        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(box.findColour(juce::ComboBox::outlineColourId));
        g.drawRoundedRectangle(bounds.reduced(0.5f), 4.0f, 1.0f);

        const float arrowSize = 8.0f;
        auto        arrowBounds =
            juce::Rectangle<float>((float)width - arrowSize - 8.0f,
                                   ((float)height - arrowSize) * 0.5f, arrowSize, arrowSize);
        juce::Path arrow;
        arrow.addTriangle(arrowBounds.getX(), arrowBounds.getY() + arrowSize * 0.25f,
                          arrowBounds.getRight(), arrowBounds.getY() + arrowSize * 0.25f,
                          arrowBounds.getCentreX(), arrowBounds.getBottom());
        g.setColour(box.findColour(juce::ComboBox::arrowColourId));
        g.fillPath(arrow);
    }

    void drawPopupMenuBackgroundWithOptions(juce::Graphics& g, int width, int height,
                                            const juce::PopupMenu::Options&) override {
        auto bounds = juce::Rectangle<float>(0.0f, 0.0f, (float)width, (float)height);
        g.setColour(automixer::ui::panel);
        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(automixer::ui::border);
        g.drawRoundedRectangle(bounds.reduced(0.5f), 4.0f, 1.0f);
    }

    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                              const juce::Colour& backgroundColour, bool highlighted,
                              bool down) override {
        auto bounds = button.getLocalBounds().toFloat().reduced(0.5f);
        auto base   = backgroundColour;
        if (down)
            base = base.brighter(0.25f);
        else if (highlighted)
            base = base.brighter(0.12f);

        g.setColour(base);
        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(automixer::ui::border);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
    }

    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button, bool highlighted,
                          bool down) override {
        auto       bounds = button.getLocalBounds().toFloat().reduced(0.5f);
        const bool on     = button.getToggleState();
        auto       base =
            on ? button.findColour(juce::ToggleButton::tickColourId) : automixer::ui::panelHi;
        if (down)
            base = base.brighter(0.25f);
        else if (highlighted)
            base = base.brighter(0.12f);

        g.setColour(base);
        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(on ? base.brighter(0.2f) : automixer::ui::border);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        g.setColour(on ? juce::Colours::white
                       : button.findColour(juce::ToggleButton::textColourId));
        g.setFont(juce::FontOptions(juce::jmin(13.0f, button.getHeight() * 0.6f)));
        g.drawText(button.getButtonText(), bounds, juce::Justification::centred);
    }
};

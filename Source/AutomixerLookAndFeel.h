#pragma once

#include <juce_graphics/juce_graphics.h>
#include <juce_gui_basics/juce_gui_basics.h>

// Dark theme LookAndFeel matching the editor palette:
// background #2b2b2e, panels #353539, borders #4a4a4e, accent #4a9fd4.
class AutomixerLookAndFeel : public juce::LookAndFeel_V4 {
  public:
    AutomixerLookAndFeel() {
        setColour(juce::Slider::backgroundColourId, juce::Colour(0xff2b2b2e));
        setColour(juce::Slider::trackColourId, juce::Colour(0xff4a9fd4));
        setColour(juce::Slider::thumbColourId, juce::Colour(0xff4a9fd4));
        setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff4a9fd4));
        setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff353539));
        setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff4a4a4e));
        setColour(juce::Slider::textBoxTextColourId, juce::Colours::lightgrey);

        setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff353539));
        setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff4a4a4e));
        setColour(juce::ComboBox::arrowColourId, juce::Colour(0xff4a9fd4));
        setColour(juce::ComboBox::textColourId, juce::Colours::lightgrey);
        setColour(juce::PopupMenu::backgroundColourId, juce::Colour(0xff353539));
        setColour(juce::PopupMenu::highlightedBackgroundColourId, juce::Colour(0xff4a9fd4));
        setColour(juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
        setColour(juce::PopupMenu::textColourId, juce::Colours::lightgrey);

        setColour(juce::TextButton::buttonColourId, juce::Colour(0xff3a3a3e));
        setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff4a9fd4));
        setColour(juce::TextButton::textColourOffId, juce::Colours::lightgrey);
        setColour(juce::TextButton::textColourOnId, juce::Colours::white);

        setColour(juce::ToggleButton::tickColourId, juce::Colour(0xff4a9fd4));
        setColour(juce::ToggleButton::tickDisabledColourId, juce::Colour(0xff4a4a4e));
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
        g.setColour(juce::Colour(0xff4a4a4e));
        g.strokePath(track, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));

        if (sliderPos > 0.0f) {
            juce::Path fill;
            fill.addCentredArc(centre.x, centre.y, radius, radius, 0.0f, rotaryStartAngle, angle,
                               true);
            g.setColour(juce::Colour(0xff4a9fd4));
            g.strokePath(fill, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved,
                                                    juce::PathStrokeType::rounded));
        }

        g.setColour(juce::Colour(0xff353539));
        g.fillEllipse(centre.x - radius * 0.55f, centre.y - radius * 0.55f, radius * 1.1f,
                      radius * 1.1f);
        g.setColour(juce::Colour(0xff4a4a4e));
        g.drawEllipse(centre.x - radius * 0.55f, centre.y - radius * 0.55f, radius * 1.1f,
                      radius * 1.1f, 1.0f);

        juce::Path pointer;
        pointer.startNewSubPath(centre.getPointOnCircumference(radius * 0.35f, angle));
        pointer.lineTo(centre.getPointOnCircumference(radius * 0.85f, angle));
        g.setColour(juce::Colour(0xff4a9fd4));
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
        g.setColour(juce::Colour(0xff4a4a4e));
        g.fillRoundedRectangle(track, 2.0f);

        g.setColour(juce::Colour(0xff4a9fd4));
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
        g.setColour(juce::Colour(0xff353539));
        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(juce::Colour(0xff4a4a4e));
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
        g.setColour(juce::Colour(0xff4a4a4e));
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
    }

    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button, bool highlighted,
                          bool down) override {
        auto       bounds = button.getLocalBounds().toFloat().reduced(0.5f);
        const bool on     = button.getToggleState();
        auto       base =
            on ? button.findColour(juce::ToggleButton::tickColourId) : juce::Colour(0xff3a3a3e);
        if (down)
            base = base.brighter(0.25f);
        else if (highlighted)
            base = base.brighter(0.12f);

        g.setColour(base);
        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(on ? base.brighter(0.2f) : juce::Colour(0xff4a4a4e));
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        g.setColour(on ? juce::Colours::white
                       : button.findColour(juce::ToggleButton::textColourId));
        g.setFont(juce::FontOptions(juce::jmin(13.0f, button.getHeight() * 0.6f)));
        g.drawText(button.getButtonText(), bounds, juce::Justification::centred);
    }
};

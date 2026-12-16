#pragma once

namespace tremolo::painters::rotary_slider {
namespace detail {
    constexpr auto knobStrokeThickness        = 1.33f;
    constexpr auto knobTopEdgeStrokeThickness = 1.0f;

    static void
    paintGradientKnob(juce::Graphics& g, const juce::Rectangle<float>& bounds, const juce::ColourGradient& gradient) {
        g.setGradientFill(gradient);
        g.fillEllipse(bounds);
    }

    static void paintArc(juce::Graphics& g,
                         const juce::Rectangle<float>& bounds,
                         const float sliderPosition,
                         const float rotaryStartAngle,
                         const float rotaryEndAngle) {
        juce::Path arcPath;
        const auto toAngle = rotaryStartAngle + (sliderPosition * (rotaryEndAngle - rotaryStartAngle));
        arcPath.addPieSegment(bounds, rotaryStartAngle, toAngle, 0.0f);
        g.setColour(style_tokens::colors::accent);
        g.fillPath(arcPath);
    }

    static void paintKnobCanal(juce::Graphics& g, const juce::Rectangle<float>& bounds) {
        g.setColour(style_tokens::colors::knobCanal);
        g.fillEllipse(bounds);
    }
}  // namespace detail

inline void paint(juce::Graphics& g,
                  const int x,
                  const int y,
                  const int width,
                  const int height,
                  const float sliderPos,
                  const float rotaryStartAngle,
                  const float rotaryEndAngle,
                  juce::Slider&) {
    const auto bounds = juce::Rectangle {x, y, width, height}.toFloat();
    // paintKnobCanal
    const auto knobCanalBounds = bounds.reduced(3.75f);
    detail::paintKnobCanal(g, knobCanalBounds);
    // paintArc
    const auto arcValueBounds = knobCanalBounds.reduced(0.25f);
    detail::paintArc(g, arcValueBounds, sliderPos, rotaryStartAngle, rotaryEndAngle);
    // paintKnob
    const auto knobBounds   = knobCanalBounds.reduced(4.0f);
    const auto knobGradient = style_tokens::gradients::knob(knobBounds);
    detail::paintGradientKnob(g, knobBounds, knobGradient);
    // paintKnobStroke
    const auto knobStrokeBounds = knobBounds.reduced(detail::knobStrokeThickness / 2.f);
    g.setColour(style_tokens::colors::knobStroke);
    g.setOpacity(0.25f);
    g.drawEllipse(knobStrokeBounds, detail::knobStrokeThickness);

    // paintKnobTop
    const auto knobTopBounds   = knobBounds.reduced(7.0f);
    const auto knobTopGradient = style_tokens::gradients::knobTop(knobTopBounds);
    detail::paintGradientKnob(g, knobTopBounds, knobTopGradient);
    // paintKnobTopEdge
    const auto knobTopEdgeGradient = style_tokens::gradients::knobTopEdge(knobTopBounds);
    g.setGradientFill(knobTopGradient);
    g.setOpacity(0.1f);
    g.drawEllipse(knobTopBounds, detail::knobTopEdgeStrokeThickness);
}
}  // namespace tremolo::painters::rotary_slider

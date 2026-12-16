#pragma once

#include "tremolo_plugin/include/Tremolo/gui/painters/ButtonPainter.h"

namespace tremolo::painters::combo_box {
namespace detail {
    inline constexpr auto arrowHeightFactor = 0.25f;  // controlHeight / 4
    inline constexpr auto arrowAspectRatio  = 4.0f / 3.0f;
    inline constexpr auto edgePaddingFactor = 1.0f / 3.0f;
    inline constexpr auto gapFactor         = 1.0f / 6.0f;
    inline constexpr auto popupBorderWidth  = button::buttonInsetWidth / 2.0f;
    // JUCE's Label default border adds 5px of horizontal padding to the ComboBox text.
    inline constexpr auto labelBorderWidth  = 5.0f;

    [[nodiscard]] inline juce::Rectangle<float> controlBounds(const juce::Rectangle<float> bounds) {
        return bounds.reduced(button::buttonInsetWidth);
    }

    [[nodiscard]] inline juce::Rectangle<float> arrowBounds(const juce::Rectangle<float> bounds) {
        const auto control     = controlBounds(bounds);
        const auto arrowHeight = control.getHeight() * arrowHeightFactor;
        const auto arrowWidth  = arrowHeight * arrowAspectRatio;
        const auto edgePadding = control.getHeight() * edgePaddingFactor;

        return {control.getRight() - edgePadding - arrowWidth,
                control.getCentreY() - (arrowHeight / 2.0f),
                arrowWidth,
                arrowHeight};
    }

    [[nodiscard]] inline juce::Rectangle<float> textBounds(const juce::Rectangle<float> bounds) {
        auto text             = controlBounds(bounds);
        const auto padding    = text.getHeight() * edgePaddingFactor;
        const auto gap        = text.getHeight() * gapFactor;
        const auto arrowWidth = arrowBounds(bounds).getWidth();

        text.removeFromLeft(padding);
        text.removeFromRight(padding + gap + arrowWidth);
        return text;
    }

    // Popup item bounds are face-sized rectangles (starting at the face edge), so the
    // text insets mirror the ComboBox label without applying controlBounds a second time.
    [[nodiscard]] inline juce::Rectangle<float> popupItemTextBounds(const juce::Rectangle<float> bounds) {
        auto text             = bounds;
        const auto padding    = text.getHeight() * edgePaddingFactor;
        const auto gap        = text.getHeight() * gapFactor;
        const auto arrowWidth = text.getHeight() * arrowHeightFactor * arrowAspectRatio;

        text.removeFromLeft(padding + labelBorderWidth);
        text.removeFromRight(padding + gap + arrowWidth + labelBorderWidth);
        return text;
    }

    inline void paintArrow(juce::Graphics& g, const juce::Rectangle<float> bounds) {
        const auto arrow = detail::arrowBounds(bounds);
        juce::Path arrowPath;
        arrowPath.startNewSubPath(arrow.getTopLeft());
        arrowPath.lineTo(arrow.getCentreX(), arrow.getBottom());
        arrowPath.lineTo(arrow.getTopRight());
        g.setColour(style_tokens::colors::text);
        g.fillPath(arrowPath);
    }
}  // namespace detail

inline void paint(juce::Graphics& g, const int width, const int height) {
    const auto bounds         = juce::Rectangle {0, 0, width, height}.toFloat();
    const auto comboBoxBounds = detail::controlBounds(bounds);

    painters::button::paintInsetButton(g, bounds);
    painters::button::paintPassiveButton(g, comboBoxBounds);
    detail::paintArrow(g, bounds);
}

inline void paintPopupBackground(juce::Graphics& g, const int width, const int height) {
    const auto bounds = juce::Rectangle {0, 0, width, height}.toFloat();
    g.setColour(style_tokens::colors::menuBorder);
    g.fillRect(bounds);
    const auto inner = detail::controlBounds(bounds);
    g.setColour(style_tokens::colors::surface);
    g.fillRect(inner);
}

}  // namespace tremolo::painters::combo_box

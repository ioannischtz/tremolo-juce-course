#pragma once

#include "tremolo_plugin/include/Tremolo/gui/painters/ButtonPainter.h"

namespace tremolo::painters::toggle_button {

inline void paint(juce::Graphics& g, const juce::ToggleButton& button, const bool shouldDrawButtonAsHighlighted) {
    const auto bounds       = button.getLocalBounds().toFloat();
    const auto insetBounds  = bounds;
    const auto buttonBounds = bounds.reduced(painters::button::buttonInsetWidth);

    painters::button::paintInsetButton(g, insetBounds);

    button.getToggleState() ? painters::button::paintActiveButton(g, buttonBounds)
                            : painters::button::paintPassiveButton(g, buttonBounds);

    const auto opacity = shouldDrawButtonAsHighlighted ? 0.7f : 1.0f;
    g.setOpacity(opacity);
    g.drawText(button.getButtonText(), bounds, juce::Justification::centred, false);
}
}  // namespace tremolo::painters::toggle_button

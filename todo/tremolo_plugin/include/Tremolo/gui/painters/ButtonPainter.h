#pragma once

namespace tremolo::painters::button {
inline constexpr auto buttonInsetWidth = 2.0f;

inline void paintGradientButton(juce::Graphics& g,
                                const juce::Rectangle<float>& bounds,
                                const juce::ColourGradient& gradient,
                                const float radius) {
    g.setGradientFill(gradient);
    g.fillRoundedRectangle(bounds, radius);
}

inline void paintInsetButton(juce::Graphics& g, const juce::Rectangle<float>& bounds) {
    const auto insetGradient   = style_tokens::gradients::inset(bounds);
    constexpr auto insetRadius = style_tokens::radii::medium;
    paintGradientButton(g, bounds, insetGradient, insetRadius);
}

inline void paintActiveButton(juce::Graphics& g, const juce::Rectangle<float>& bounds) {
    const auto activeGradient   = style_tokens::gradients::controlAccented(bounds);
    constexpr auto activeRadius = style_tokens::radii::small;
    paintGradientButton(g, bounds, activeGradient, activeRadius);
    // paint the button text
    const auto textColor = style_tokens::colors::textOnAccent;
    const auto font      = typography::control(typography::Size::medium, typography::Emphasis::strong);
    g.setColour(textColor);
    g.setFont(font);
}

inline void paintPassiveButton(juce::Graphics& g, const juce::Rectangle<float>& bounds) {
    const auto activeGradient   = style_tokens::gradients::control(bounds);
    constexpr auto activeRadius = style_tokens::radii::small;
    paintGradientButton(g, bounds, activeGradient, activeRadius);
    // paint the button text
    const auto textColor = style_tokens::colors::text;
    const auto font      = typography::control(typography::Size::medium, typography::Emphasis::normal);
    g.setColour(textColor);
    g.setFont(font);
}
}  // namespace tremolo::painters::button
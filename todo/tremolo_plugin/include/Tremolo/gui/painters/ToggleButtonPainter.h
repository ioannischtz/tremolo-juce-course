#pragma once

namespace tremolo::painters::toggle_button {
namespace detail {

    static constexpr auto buttonInsetWidth = 2.0f;

    static void paintGradientButton(juce::Graphics& g,
                                    const juce::Rectangle<float>& bounds,
                                    const juce::ColourGradient& gradient,
                                    const float radius) {
        g.setGradientFill(gradient);
        g.fillRoundedRectangle(bounds, radius);
    }

    static void paintInsetButton(juce::Graphics& g, const juce::Rectangle<float>& bounds) {
        const auto insetGradient   = style_tokens::gradients::inset(bounds);
        constexpr auto insetRadius = style_tokens::radii::medium;
        paintGradientButton(g, bounds, insetGradient, insetRadius);
    }

    static void paintActiveButton(juce::Graphics& g, const juce::Rectangle<float>& bounds) {
        const auto activeGradient   = style_tokens::gradients::controlAccented(bounds);
        constexpr auto activeRadius = style_tokens::radii::small;
        paintGradientButton(g, bounds, activeGradient, activeRadius);
        // paint the button text
        const auto textColor = style_tokens::colors::textOnAccent;
        const auto font      = typography::control(typography::Size::medium, typography::Emphasis::strong);
        g.setColour(textColor);
        g.setFont(font);
    }

    static void paintPassiveButton(juce::Graphics& g, const juce::Rectangle<float>& bounds) {
        const auto activeGradient   = style_tokens::gradients::control(bounds);
        constexpr auto activeRadius = style_tokens::radii::small;
        paintGradientButton(g, bounds, activeGradient, activeRadius);
        // paint the button text
        const auto textColor = style_tokens::colors::text;
        const auto font      = typography::control(typography::Size::medium, typography::Emphasis::normal);
        g.setColour(textColor);
        g.setFont(font);
    }

}  // namespace detail

static void paint(juce::Graphics& g, const juce::ToggleButton& button, const bool shouldDrawButtonAsHighlighted) {
    const auto bounds       = button.getLocalBounds().toFloat();
    const auto insetBounds  = bounds;
    const auto buttonBounds = bounds.reduced(detail::buttonInsetWidth);

    detail::paintInsetButton(g, insetBounds);

    button.getToggleState() ? detail::paintActiveButton(g, buttonBounds) : detail::paintPassiveButton(g, buttonBounds);

    const auto opacity = shouldDrawButtonAsHighlighted ? 0.7f : 1.0f;
    g.setOpacity(opacity);
    g.drawText(button.getButtonText(), bounds, juce::Justification::centred, false);
}
}  // namespace tremolo::painters::toggle_button

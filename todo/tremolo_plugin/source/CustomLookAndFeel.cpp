namespace tremolo {
void CustomLookAndFeel::drawToggleButton(juce::Graphics& g,
                                         juce::ToggleButton& button,
                                         const bool shouldDrawButtonAsHighlighted,
                                         bool /* shouldDrawButtonAsDown */) {
    painters::toggle_button::paint(g, button, shouldDrawButtonAsHighlighted);
}

void CustomLookAndFeel::drawRotarySlider(juce::Graphics& g,
                                         int x,
                                         int y,
                                         int width,
                                         int height,
                                         float sliderPosProportional,
                                         float rotaryStartAngle,
                                         float rotaryEndAngle,
                                         juce::Slider& slider) {
    painters::rotary_slider::paint(
        g, x, y, width, height, sliderPosProportional, rotaryStartAngle, rotaryEndAngle, slider);
}
}  // namespace tremolo

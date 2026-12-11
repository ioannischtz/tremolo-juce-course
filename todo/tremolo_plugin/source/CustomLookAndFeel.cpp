namespace tremolo {
void CustomLookAndFeel::drawToggleButton(juce::Graphics& g,
                                         juce::ToggleButton& button,
                                         const bool shouldDrawButtonAsHighlighted,
                                         bool /* shouldDrawButtonAsDown */) {
    painters::toggle_button::paint(g, button, shouldDrawButtonAsHighlighted);
}
}  // namespace tremolo

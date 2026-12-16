namespace tremolo {

CustomLookAndFeel::CustomLookAndFeel() {
    setColour(juce::ComboBox::textColourId, style_tokens::colors::text);
    setColour(juce::PopupMenu::textColourId, style_tokens::colors::text);
    setColour(juce::PopupMenu::backgroundColourId, style_tokens::colors::surface);
    setColour(juce::PopupMenu::highlightedTextColourId, style_tokens::colors::textOnAccent);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, style_tokens::colors::accent);
    setColour(juce::BubbleComponent::backgroundColourId, style_tokens::colors::surface);
    setColour(juce::BubbleComponent::outlineColourId, style_tokens::colors::menuBorder);
}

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

void CustomLookAndFeel::drawComboBox(juce::Graphics& g,
                                     const int width,
                                     const int height,
                                     bool /*isButtonDown*/,
                                     int /*buttonX*/,
                                     int /*buttonY*/,
                                     int /*buttonW*/,
                                     int /*buttonH*/,
                                     juce::ComboBox& /*comboBox*/) {
    painters::combo_box::paint(g, width, height);
}

void CustomLookAndFeel::positionComboBoxText(juce::ComboBox& comboBox, juce::Label& labelToPosition) {
    const auto comboBoxBounds = comboBox.getLocalBounds().toFloat();
    const auto textBounds     = painters::combo_box::detail::textBounds(comboBoxBounds).toNearestInt();
    labelToPosition.setBounds(textBounds);
    labelToPosition.setJustificationType(juce::Justification::centredLeft);
    labelToPosition.setFont(getComboBoxFont(comboBox));
}

juce::Font CustomLookAndFeel::getComboBoxFont(juce::ComboBox&) {
    return juce::Font {typography::control(typography::Size::large, typography::Emphasis::strong)};
}

juce::Font CustomLookAndFeel::getPopupMenuFont() {
    return juce::Font {typography::control(typography::Size::large, typography::Emphasis::strong)};
}

juce::PopupMenu::Options CustomLookAndFeel::getOptionsForComboBoxPopupMenu(juce::ComboBox& comboBox,
                                                                           juce::Label& label) {
    const auto bounds         = comboBox.getLocalBounds().toFloat();
    const auto menuBounds     = painters::combo_box::detail::controlBounds(bounds);
    const auto screenPosition = comboBox.getScreenPosition().toFloat();
    const auto menuScreen     = menuBounds.translated(screenPosition.x, screenPosition.y);

    const auto itemHeight = juce::roundToInt(menuBounds.getHeight());
    const auto itemWidth  = juce::roundToInt(menuBounds.getWidth());

    // Anchor to the bottom edge to prefer downward placement of the popup
    const auto targetScreenArea = juce::Rectangle<int> {juce::roundToInt(menuScreen.getX()),
                                                        juce::roundToInt(menuScreen.getBottom()),
                                                        juce::roundToInt(menuScreen.getWidth()),
                                                        1};

    return LookAndFeel_V4::getOptionsForComboBoxPopupMenu(comboBox, label)
        .withStandardItemHeight(itemHeight)
        .withMinimumWidth(itemWidth)
        .withTargetScreenArea(targetScreenArea);
}

void CustomLookAndFeel::drawPopupMenuBackground(juce::Graphics& g, int width, int height) {
    painters::combo_box::paintPopupBackground(g, width, height);
}

juce::Path CustomLookAndFeel::getTickShape(float) {
    return {};
}

}  // namespace tremolo

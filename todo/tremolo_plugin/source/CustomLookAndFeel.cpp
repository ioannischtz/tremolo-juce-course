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
    juce::ignoreUnused(label);

    const auto bounds         = comboBox.getLocalBounds().toFloat();
    const auto face           = painters::combo_box::detail::controlBounds(bounds);
    const auto screenPosition = comboBox.getScreenPosition().toFloat();
    const auto faceScreen     = face.translated(screenPosition.x, screenPosition.y).toNearestInt();

    const auto itemHeight = juce::roundToInt(face.getHeight());
    const auto itemWidth  = juce::roundToInt(face.getWidth());

    // Build options from scratch rather than chaining onto the base implementation:
    // its withItemThatMustBeVisible() makes JUCE overlay the selected row on the target
    // area, which shifts the popup upward for every selected item after the first.
    return juce::PopupMenu::Options()
        .withTargetComponent(&comboBox)
        .withInitiallySelectedItem(comboBox.getSelectedId())
        .withMinimumWidth(itemWidth)
        .withMaximumNumColumns(1)
        .withStandardItemHeight(itemHeight)
        .withTargetScreenArea(faceScreen);
}

void CustomLookAndFeel::getIdealPopupMenuItemSizeWithOptions(
    const juce::String& text,
    const bool isSeparator,
    const int standardMenuItemHeight,
    int& idealWidth,
    int& idealHeight,
    const juce::PopupMenu::Options& options) {
    LookAndFeel_V4::getIdealPopupMenuItemSize(text, isSeparator, standardMenuItemHeight, idealWidth, idealHeight);

    // LookAndFeel_V4 adds 2 * itemHeight to the text width, which can make the popup
    // wider than the ComboBox face even when a minimum width is set. Cap each column
    // to the configured minimum width minus the popup borders.
    if (const auto minimumWidth = options.getMinimumWidth(); !isSeparator && minimumWidth > 0) {
        const auto border = getPopupMenuBorderSize();
        idealWidth        = juce::jmin(idealWidth, juce::jmax(0, minimumWidth - (2 * border)));
    }
}

void CustomLookAndFeel::drawPopupMenuBackground(juce::Graphics& g, int width, int height) {
    painters::combo_box::paintPopupBackground(g, width, height);
}

void CustomLookAndFeel::drawPopupMenuItem(juce::Graphics& g,
                                          const juce::Rectangle<int>& area,
                                          const bool isSeparator,
                                          const bool isActive,
                                          const bool isHighlighted,
                                          const bool isTicked,
                                          const bool hasSubMenu,
                                          const juce::String& text,
                                          const juce::String& shortcutKeyText,
                                          const juce::Drawable* icon,
                                          const juce::Colour* const textColourToUse) {
    juce::ignoreUnused(isSeparator,
                       isTicked,
                       hasSubMenu,
                       shortcutKeyText,
                       icon,
                       textColourToUse);

    const auto bounds = area.toFloat();

    if (isHighlighted && isActive) {
        const auto inner = painters::combo_box::detail::controlBounds(bounds);
        g.setColour(findColour(juce::PopupMenu::highlightedBackgroundColourId));
        g.fillRect(inner);
        g.setColour(findColour(juce::PopupMenu::highlightedTextColourId));
    } else if (!isActive) {
        g.setColour(findColour(juce::PopupMenu::textColourId).withAlpha(0.5f));
    } else {
        g.setColour(findColour(juce::PopupMenu::textColourId));
    }

    const auto textArea = painters::combo_box::detail::popupItemTextBounds(bounds);
    g.setFont(getPopupMenuFont());
    g.drawText(text, textArea.toNearestInt(), juce::Justification::centredLeft, true);
}

juce::Path CustomLookAndFeel::getTickShape(float) {
    return {};
}

}  // namespace tremolo

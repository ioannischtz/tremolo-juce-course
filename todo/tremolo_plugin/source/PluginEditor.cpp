namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p) {
    background.setImage(juce::ImageCache::getFromMemory(assets::Background_png, assets::Background_pngSize));

    logo.setImage(juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

    rateSlider.setSliderStyle(juce::Slider::Rotary);
    rateSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    rateSlider.setPopupDisplayEnabled(true, true, nullptr);
    rateSlider.setRange(1.0, 30.0, 0.5);
    rateSlider.onValueChange = [this] { DBG("Rate slider value: " << rateSlider.getValue()); };
    rateSlider.setTextValueSuffix(" Hz");

    addAndMakeVisible(background);
    addAndMakeVisible(logo);
    addAndMakeVisible(rateSlider);
    addAndMakeVisible(lfoVisualizer);

    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize(540, 270);
}

void PluginEditor::resized() {
    const auto bounds = getLocalBounds();

    background.setBounds(bounds);

    constexpr auto marginPx = 16;
    constexpr auto logoW    = 105;
    constexpr auto logoH    = 24;

    logo.setBounds({marginPx, marginPx, logoW, logoH});

    const auto sliderWidth  = bounds.getWidth() / 6;
    const auto sliderHeight = bounds.getHeight() / 3;

    rateSlider.setBounds({
        bounds.getCentreX() - (sliderWidth / 2),
        marginPx + logoH,
        sliderWidth,
        sliderHeight,
    });

    lfoVisualizer.setBounds({18, 149, 504, 92});
}
}  // namespace tremolo

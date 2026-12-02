namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p) {
    background.setImage(juce::ImageCache::getFromMemory(assets::Background_png, assets::Background_pngSize));

    logo.setImage(juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

    addAndMakeVisible(background);
    addAndMakeVisible(logo);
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

    lfoVisualizer.setBounds({18, 149, 504, 92});
    lfoVisualizer.resized();
}
}  // namespace tremolo

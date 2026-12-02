namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p) {
    background.setImage(juce::ImageCache::getFromMemory(assets::Background_png, assets::Background_pngSize));

    logoL.setImage(juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));
    logoC.setImage(juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));
    logoR.setImage(juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

    addAndMakeVisible(background);
    addAndMakeVisible(logoL);
    addAndMakeVisible(logoC);
    addAndMakeVisible(logoR);

    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize(540, 270);
}

void PluginEditor::resized() {
    const auto bounds = getLocalBounds();

    DBG(bounds.toString());

    background.setBounds(bounds);

    constexpr auto marginPx = 16;
    constexpr auto logoW    = 105;
    constexpr auto logoH    = 24;

    logoL.setBounds({marginPx, marginPx, logoW, logoH});
    logoC.setBounds({bounds.getCentreX() - (logoW / 2), marginPx, logoW, logoH});
    logoR.setBounds({bounds.getRight() - logoW - marginPx, marginPx, logoW, logoH});
}
}  // namespace tremolo

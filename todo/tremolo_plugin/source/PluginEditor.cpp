namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p),
      inputGainAttachment {p.getParameterRefs().inputGainDB, inputGainSlider},
      rateAttachment {p.getParameterRefs().rateHz, rateSlider},
      depthAttachment {p.getParameterRefs().modulationDepth, depthSlider},
      outputGainAttachment {p.getParameterRefs().outputGainDB, outputGainSlider},
      bypassAttachment {p.getParameterRefs().isBypassed, bypassButton}

{
    background.setImage(juce::ImageCache::getFromMemory(assets::Background_png, assets::Background_pngSize));

    logo.setImage(juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

    inputGainSlider.setSliderStyle(juce::Slider::Rotary);
    inputGainSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    inputGainSlider.setPopupDisplayEnabled(true, true, nullptr);
    inputGainSlider.setTextValueSuffix(" dB");

    rateSlider.setSliderStyle(juce::Slider::Rotary);
    rateSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    rateSlider.setPopupDisplayEnabled(true, true, nullptr);
    rateSlider.setTextValueSuffix(" Hz");

    depthSlider.setSliderStyle(juce::Slider::Rotary);
    depthSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    depthSlider.setPopupDisplayEnabled(true, true, nullptr);

    outputGainSlider.setSliderStyle(juce::Slider::Rotary);
    outputGainSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    outputGainSlider.setPopupDisplayEnabled(true, true, nullptr);
    outputGainSlider.setTextValueSuffix(" dB");

    addAndMakeVisible(background);
    addAndMakeVisible(logo);

    addAndMakeVisible(inputGainSlider);
    addAndMakeVisible(rateSlider);
    addAndMakeVisible(depthSlider);
    addAndMakeVisible(outputGainSlider);

    addAndMakeVisible(bypassButton);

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

    const auto smallSliderWidth  = 2 * (sliderWidth / 3);
    const auto smallSliderHeight = 2 * (sliderHeight / 3);

    const auto sliderPositionY = marginPx + logoH;

    const auto bypassButtonWidth  = smallSliderWidth / 2;
    const auto bypassButtonHeight = smallSliderHeight / 2;

    inputGainSlider.setBounds({
        marginPx,
        sliderPositionY,
        smallSliderWidth,
        smallSliderHeight,
    });

    rateSlider.setBounds({
        bounds.getCentreX() - sliderWidth - marginPx,
        sliderPositionY,
        sliderWidth,
        sliderHeight,
    });

    depthSlider.setBounds({
        bounds.getCentreX() + marginPx,
        sliderPositionY,
        sliderWidth,
        sliderHeight,
    });

    outputGainSlider.setBounds({
        bounds.getWidth() - smallSliderWidth - marginPx,
        sliderPositionY,
        smallSliderWidth,
        smallSliderHeight,
    });

    bypassButton.setBounds({
        bounds.getWidth() - bypassButtonWidth - marginPx,
        marginPx,
        bypassButtonWidth,
        bypassButtonHeight,
    });

    lfoVisualizer.setBounds({18, 149, 504, 92});
}
}  // namespace tremolo

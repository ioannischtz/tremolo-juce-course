#include "tremolo_plugin/include/Tremolo/PluginEditor.h"

#include "tremolo_plugin/include/Tremolo/LabelFor.h"

namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p),
      inputGainAttachment {p.getParameterRefs().inputGainDB, inputGainSlider},
      inputGainLabel {inputGainSlider, "IN", {.placement = LabelFor::Placement::center, .widthPx = 48}},
      rateAttachment {p.getParameterRefs().rateHz, rateSlider},
      rateLabel {rateSlider, "RATE", {.placement = LabelFor::Placement::center, .widthPx = 72}},
      depthAttachment {p.getParameterRefs().modulationDepth, depthSlider},
      depthLabel {depthSlider, "DEPTH", {.placement = LabelFor::Placement::center, .widthPx = 72}},
      outputGainAttachment {p.getParameterRefs().outputGainDB, outputGainSlider},
      outputGainLabel {outputGainSlider, "OUT", {.placement = LabelFor::Placement::center, .widthPx = 64}},
      bypassAttachment {p.getParameterRefs().isBypassed, bypassButton.getToggleButton()}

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

    const auto syncBypassLabel = [this]() {
        const auto isBypassed = bypassButton.getToggleButton().getToggleState();
        bypassButton.setLabelText(isBypassed ? "BYPASSED" : "OFF");
    };

    bypassButton.getToggleButton().onStateChange = syncBypassLabel;
    syncBypassLabel();  // sync label with the restored parameter state
    addAndMakeVisible(bypassButton);

    addAndMakeVisible(lfoVisualizer);

    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize(bgFullWidthPx / bgScaleFactor, bgFullHeightPx / bgScaleFactor);
}

void PluginEditor::resized() {
    const auto bounds = getLocalBounds();

    background.setBounds(bounds);

    constexpr auto marginPx = 18;
    constexpr auto logoW    = 105;
    constexpr auto logoH    = 24;

    logo.setBounds({marginPx, marginPx, logoW, logoH});

    const auto sliderWidth  = bounds.getWidth() / 6;
    const auto sliderHeight = bounds.getHeight() / 3;

    const auto smallSliderWidth  = 2 * (sliderWidth / 3);
    const auto smallSliderHeight = 2 * (sliderHeight / 3);

    constexpr auto sliderPositionY = marginPx + logoH;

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

    const auto bypassButtonHeight = smallSliderHeight / 2;
    bypassButton.setSize(0, bypassButtonHeight);
    bypassButton.changeWidthToFitText("BYPASSED");  // size for the widest label
    bypassButton.setTopRightPosition(bounds.getWidth() - marginPx, marginPx);

    constexpr auto lfoBoxHeight         = bgLfoBoxFullHeightPx / bgScaleFactor;
    constexpr auto lfoBoxOutlineWidthPx = 6;

    lfoVisualizer.setBounds({
        marginPx + lfoBoxOutlineWidthPx,
        bounds.getBottom() - lfoBoxHeight - (2 * marginPx),
        (bgFullWidthPx / bgScaleFactor) - (2 * marginPx) - (2 * lfoBoxOutlineWidthPx),
        lfoBoxHeight,
    });
}
}  // namespace tremolo

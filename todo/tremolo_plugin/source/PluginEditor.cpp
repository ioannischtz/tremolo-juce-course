#include "tremolo_plugin/include/Tremolo/PluginEditor.h"

#include "tremolo_plugin/include/Tremolo/LabelFor.h"

namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p),
      inputGainAttachment {p.getParameterRefs().inputGainDB, inputGainSlider},
      inputGainLabel {inputGainSlider, "IN", {.placement = LabelFor::Placement::right, .widthPx = 24, .gapPx = 0}},
      rateAttachment {p.getParameterRefs().rateHz, rateSlider},
      rateLabel {rateSlider, "RATE", {.placement = LabelFor::Placement::center, .widthPx = 72}},
      depthAttachment {p.getParameterRefs().modulationDepth, depthSlider},
      depthLabel {depthSlider, "DEPTH", {.placement = LabelFor::Placement::center, .widthPx = 72}},
      outputGainAttachment {p.getParameterRefs().outputGainDB, outputGainSlider},
      outputGainLabel {outputGainSlider, "OUT", {.placement = LabelFor::Placement::left, .widthPx = 32, .gapPx = 0}},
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

    const auto syncBypassLabel = [this]() {
        const auto isBypassed = bypassButton.getToggleState();
        bypassButton.setButtonText(isBypassed ? "Bypassed" : "Off");
    };

    bypassButton.onStateChange = syncBypassLabel;
    syncBypassLabel();  // sync label with the restored parameter state
    addAndMakeVisible(bypassButton);

    addAndMakeVisible(lfoVisualizer);

    setLookAndFeel(&lookAndFeel);

    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize(bgFullWidthPx / bgScaleFactor, bgFullHeightPx / bgScaleFactor);
}

PluginEditor::~PluginEditor() {
    setLookAndFeel(nullptr);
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

    const auto smallSliderWidth  = (sliderWidth / 3);
    const auto smallSliderHeight = (sliderHeight / 3);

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

    constexpr auto bypassButtonHeight = logoH;
    constexpr auto bypassButtonWidth  = logoW;
    bypassButton.setSize(bypassButtonWidth, bypassButtonHeight);
    bypassButton.setTopRightPosition(bounds.getWidth() - marginPx,
                                     sliderPositionY + (sliderHeight / 2) - (bypassButtonHeight / 2));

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

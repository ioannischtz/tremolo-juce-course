#include "tremolo_plugin/include/Tremolo/PluginEditor.h"

#include "tremolo_plugin/include/Tremolo/gui/LabelFor.h"
#include "tremolo_plugin/include/Tremolo/gui/Typography.h"

namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p),
      waveformAttachment {p.getParameterRefs().waveformShape, waveformComboBox},
      waveformLabel {waveformComboBox, "WAVEFORM"},
      inputGainAttachment {p.getParameterRefs().inputGainDB, inputGainSlider},
      inputGainLabel {inputGainSlider, "IN", {.placement = LabelFor::Placement::left, .gapPx = 0}},
      rateAttachment {p.getParameterRefs().rateHz, rateSlider},
      rateLabel {rateSlider, "RATE", {.placement = LabelFor::Placement::center}},
      depthAttachment {p.getParameterRefs().modulationDepth, depthSlider},
      depthLabel {depthSlider, "DEPTH", {.placement = LabelFor::Placement::center}},
      outputGainAttachment {p.getParameterRefs().outputGainDB, outputGainSlider},
      outputGainLabel {outputGainSlider, "OUT", {.placement = LabelFor::Placement::right, .gapPx = 0}},
      bypassAttachment {p.getParameterRefs().isBypassed, bypassButton},
      bypassLabel {bypassButton, "BYPASS"}

{
    background.setImage(juce::ImageCache::getFromMemory(assets::Background_png, assets::Background_pngSize));

    logo.setImage(juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

    waveformComboBox.addItemList(p.getParameterRefs().waveformShape.choices, 1);
    waveformAttachment.sendInitialUpdate();

    inputGainSlider.setSliderStyle(juce::Slider::Rotary);
    inputGainSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    inputGainSlider.setPopupDisplayEnabled(true, true, nullptr);
    inputGainSlider.setTextValueSuffix(" dB");

    rateSlider.setSliderStyle(juce::Slider::Rotary);
    rateSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    rateSlider.setPopupDisplayEnabled(true, true, nullptr);
    rateSlider.setTextValueSuffix(" Hz");
    rateLabel.setFontAndResize(typography::label(typography::Size::large, typography::Emphasis::strong));

    depthSlider.setSliderStyle(juce::Slider::Rotary);
    depthSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    depthSlider.setPopupDisplayEnabled(true, true, nullptr);
    depthLabel.setFontAndResize(typography::label(typography::Size::large, typography::Emphasis::strong));

    outputGainSlider.setSliderStyle(juce::Slider::Rotary);
    outputGainSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    outputGainSlider.setPopupDisplayEnabled(true, true, nullptr);
    outputGainSlider.setTextValueSuffix(" dB");

    bypassLabel.setFontAndResize(typography::label(typography::Size::medium, typography::Emphasis::strong));

    addAndMakeVisible(background);
    addAndMakeVisible(logo);

    addAndMakeVisible(inputGainSlider);
    addAndMakeVisible(waveformComboBox);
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
    const auto sliderCenterY       = sliderPositionY + (sliderHeight / 2);

    inputGainSlider.setBounds({
        bounds.getCentreX() - sliderWidth - smallSliderWidth - marginPx,
        sliderCenterY - (smallSliderHeight / 2),
        smallSliderWidth,
        smallSliderHeight,
    });

    constexpr auto waveformComboBoxH = logoH + 4;
    constexpr auto waveformComboBoxW = logoW;
    waveformComboBox.setSize(waveformComboBoxW, waveformComboBoxH);
    waveformComboBox.setTopLeftPosition(bounds.getX() + marginPx, sliderCenterY - (waveformComboBoxH / 2));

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
        bounds.getCentreX() + sliderWidth + marginPx,
        sliderCenterY - (smallSliderHeight / 2),
        smallSliderWidth,
        smallSliderHeight,
    });

    constexpr auto bypassButtonHeight = logoH + 4;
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

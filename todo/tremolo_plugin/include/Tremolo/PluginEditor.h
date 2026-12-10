#pragma once

#include "juce_audio_processors/juce_audio_processors.h"
#include "juce_audio_processors_headless/juce_audio_processors_headless.h"
#include "juce_gui_basics/juce_gui_basics.h"
#include "tremolo_plugin/include/Tremolo/LabeledToggleRow.h"

namespace tremolo {
class PluginEditor: public juce::AudioProcessorEditor {
  public:
    explicit PluginEditor(PluginProcessor&);
    ~PluginEditor() override;

    void resized() override;

  private:
    static constexpr auto bgFullWidthPx        = 2160;
    static constexpr auto bgFullHeightPx       = 1080;
    static constexpr auto bgScaleFactor        = 3;
    static constexpr auto bgLfoBoxFullHeightPx = 368;

    juce::ImageComponent background;
    juce::ImageComponent logo;

    juce::ComboBox waveformComboBox;
    juce::ComboBoxParameterAttachment waveformAttachment;
    LabelFor waveformLabel;

    juce::Slider inputGainSlider;
    juce::SliderParameterAttachment inputGainAttachment;
    LabelFor inputGainLabel;

    juce::Slider rateSlider;
    juce::SliderParameterAttachment rateAttachment;
    LabelFor rateLabel;

    juce::Slider depthSlider;
    juce::SliderParameterAttachment depthAttachment;
    LabelFor depthLabel;

    juce::Slider outputGainSlider;
    juce::SliderParameterAttachment outputGainAttachment;
    LabelFor outputGainLabel;

    juce::ToggleButton bypassButton {"Bypassed"};
    juce::ButtonParameterAttachment bypassAttachment;
    LabelFor bypassLabel;

    LfoVisualizer lfoVisualizer;

    CustomLookAndFeel lookAndFeel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
}  // namespace tremolo

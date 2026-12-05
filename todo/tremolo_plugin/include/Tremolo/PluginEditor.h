#pragma once

#include "juce_audio_processors/juce_audio_processors.h"
#include "juce_audio_processors_headless/juce_audio_processors_headless.h"
#include "juce_gui_basics/juce_gui_basics.h"

namespace tremolo {
class PluginEditor: public juce::AudioProcessorEditor {
  public:
    explicit PluginEditor(PluginProcessor&);

    void resized() override;

  private:
    juce::ImageComponent background;
    juce::ImageComponent logo;

    juce::Slider inputGainSlider;
    juce::SliderParameterAttachment inputGainAttachment;

    juce::Slider rateSlider;
    juce::SliderParameterAttachment rateAttachment;

    juce::Slider depthSlider;
    juce::SliderParameterAttachment depthAttachment;

    juce::Slider outputGainSlider;
    juce::SliderParameterAttachment outputGainAttachment;

    juce::ToggleButton bypassButton;
    juce::ButtonParameterAttachment bypassAttachment;

    LfoVisualizer lfoVisualizer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
}  // namespace tremolo

#pragma once

namespace tremolo {
class CustomLookAndFeel: public juce::LookAndFeel_V4 {
  public:
    void drawToggleButton(juce::Graphics&,
                          juce::ToggleButton&,
                          bool shouldDrawButtonAsHighlighted,
                          bool shouldDrawButtonAsDown) override;

    static juce::FontOptions getInterMediumFont(const float fontSize) {
        return interMedium().withPointHeight(fontSize);
    }

    static juce::FontOptions getInterBoldFont(const float fontSize) {
        return interBold().withPointHeight(fontSize);
    }

  private:
    static juce::FontOptions interMedium();
    static juce::FontOptions interBold();
};
}  // namespace tremolo

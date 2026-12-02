#pragma once

namespace tremolo {
class LfoVisualizer: public juce::Component {
  public:
    void paint(juce::Graphics& g) override {
        juce::Path sine;

        constexpr auto strokeThickness = 4.0f;
        const auto halfHeight          = getHeight() / 2;
        const auto amplitude           = halfHeight - (strokeThickness / 2);

        sine.startNewSubPath(0.0f, halfHeight + (amplitude * std::sin(0.0f)));

        for (const auto x : std::views::iota(1, getWidth())) {
            sine.lineTo(x, halfHeight + (amplitude * std::sin(0.1f * x)));
        }

        g.setColour(juce::Colours::orange);
        g.strokePath(sine, juce::PathStrokeType {strokeThickness});
    }
};
}  // namespace tremolo
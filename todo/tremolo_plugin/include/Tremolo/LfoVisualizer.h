#pragma once

namespace tremolo {
class LfoVisualizer: public juce::Component {
  public:
    void paint(juce::Graphics& g) override {
        juce::Path sine;

        constexpr auto strokeThickness = 4.0f;
        const auto halfHeight          = static_cast<float>(getHeight()) / 2;
        const auto amplitude           = halfHeight - (strokeThickness / 2);

        const auto scaledSine = [&](const float x) { return halfHeight + (amplitude * std::sin(0.1f * x)); };

        // start & end off-screen so the sine-wave feels more "continuous"
        constexpr auto startX = -10;
        const auto endX       = getWidth() + 10;

        //sine.startNewSubPath(0.0f, halfHeight + (amplitude * std::sin(0.0f)));
        sine.startNewSubPath(startX, scaledSine(startX));

        for (const auto x : std::views::iota(startX, endX)) {
            sine.lineTo(x, scaledSine(x));
        }

        g.setColour(juce::Colours::orange);
        g.strokePath(sine, juce::PathStrokeType {strokeThickness});
    }
};
}  // namespace tremolo
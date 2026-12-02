#pragma once

namespace tremolo {
class LfoVisualizer: public juce::Component {
  public:
    void paint(juce::Graphics& g) override {
        g.setColour(juce::Colours::orange);
        g.strokePath(sine, juce::PathStrokeType {strokeThickness});
    }

    void resized() override {
        sine.clear();

        const auto halfHeight = static_cast<float>(getHeight()) / 2;
        const auto amplitude  = halfHeight - (strokeThickness / 2);

        const auto scaledSine = [&](const float x) { return halfHeight + (amplitude * std::sin(0.1f * x)); };

        // start & end off-screen so the sine-wave feels more "continuous"
        constexpr auto startX = -10;
        const auto endX       = getWidth() + 10;

        //sine.startNewSubPath(0.0f, halfHeight + (amplitude * std::sin(0.0f)));
        sine.startNewSubPath(static_cast<float>(startX), scaledSine(startX));

        for (const auto x : std::views::iota(startX, endX)) {
            const auto xPosition = static_cast<float>(x);
            sine.lineTo(xPosition, scaledSine(xPosition));
        }
    }

  private:
    static constexpr auto strokeThickness = 4.0f;
    juce::Path sine;
};
}  // namespace tremolo
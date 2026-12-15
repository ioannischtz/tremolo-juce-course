#pragma once

#include "tremolo_plugin/include/Tremolo/LfoWaveform.h"
#include "juce_gui_basics/juce_gui_basics.h"
#include <cmath>
#include <ranges>

namespace tremolo {
class LfoVisualizer: public juce::Component {
  public:
    void paint(juce::Graphics& g) override {
        g.setColour(style_tokens::colors::accent);
        g.strokePath(waveformPath, juce::PathStrokeType {strokeThickness});
    }

    void resized() override {
        updatePath();
    }

    void setWaveform(const LfoWaveformShape newWaveform) {
        jassert(newWaveform != LfoWaveformShape::count);

        if (newWaveform == currentWaveform) {
            return;
        }
        currentWaveform = newWaveform;
        updatePath();
        repaint();
    }

  private:
    void updatePath() {
        waveformPath.clear();

        const auto halfHeight = static_cast<float>(getHeight()) / 2;
        const auto amplitude  = halfHeight - (strokeThickness / 2);

        const auto toScreenY = [&](const float xPixel) {
            constexpr auto radsPerPixel = 0.1f;
            const auto phase            = (radsPerPixel * xPixel) / twoPi;
            const auto value            = evaluateWaveformShape(currentWaveform, phase);
            return halfHeight - (amplitude * value);
        };

        // start & end off-screen so the sine-wave feels more "continuous"
        constexpr auto startX = -10;
        const auto endX       = getWidth() + 10;

        waveformPath.startNewSubPath(static_cast<float>(startX), toScreenY(startX));

        for (const auto x : std::views::iota(startX, endX)) {
            const auto xPosition = static_cast<float>(x);
            waveformPath.lineTo(xPosition, toScreenY(xPosition));
        }
    }

    static constexpr auto strokeThickness = 4.0f;
    juce::Path waveformPath;
    LfoWaveformShape currentWaveform = LfoWaveformShape::softSquare;
};
}  // namespace tremolo

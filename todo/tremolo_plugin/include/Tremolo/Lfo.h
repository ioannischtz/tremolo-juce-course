#pragma once

#include "CrossfadeSwitcher.h"
#include "LfoWaveform.h"

#include "juce_dsp/juce_dsp.h"

namespace tremolo {

class Lfo {
  public:
    Lfo(const float waveformFadeSeconds, const LfoWaveformShape initialWaveformShape, const float initialRateHz)
        : rateHz {initialRateHz},
          waveformSwitcher {waveformFadeSeconds, initialWaveformShape} {}

    // ========
    // Public Methods
    // ========

    void prepare(const double sampleRateHzArg) noexcept {
        jassert(sampleRateHzArg > 0.0);
        sampleRateHz = static_cast<float>(sampleRateHzArg);
        phase.reset();
        rateHz.reset(sampleRateHz, rateSmoothingSeconds);
        waveformSwitcher.prepare(sampleRateHz);
    }

    void setModulationRate(const float newRateHz) noexcept {
        jassert(newRateHz > 0.0f);
        rateHz.setTargetValue(newRateHz);
    }

    void setModulationRateImmediately(const float newRateHz) noexcept {
        jassert(newRateHz > 0.0f);
        rateHz.setCurrentAndTargetValue(newRateHz);
    }

    void snapModulationRateToTarget() noexcept {
        rateHz.setCurrentAndTargetValue(rateHz.getTargetValue());
    }

    void switchWaveformShape(const LfoWaveformShape shape) noexcept {
        waveformSwitcher.switchTo(shape);
    }

    void switchWaveformShapeImmediately(LfoWaveformShape shape) noexcept {
        waveformSwitcher.switchImmediatelyTo(shape);
    }

    void reset() noexcept {
        phase.reset();
        snapModulationRateToTarget();
    }

    [[nodiscard]] float getNextValue() noexcept {
        jassert(sampleRateHz > 0.0f);
        const auto increment  = twoPi * rateHz.getNextValue() / sampleRateHz;
        const auto phaseTurns = phase.advance(increment) / twoPi;

        float value = 0.0f;
        for (const auto& [shape, weight] : waveformSwitcher.nextActive()) {
            if (weight > 0.0f) {
                value += weight * evaluateWaveformShape(shape, phaseTurns);
            }
        }
        return value;
    }

  private:
    static constexpr double rateSmoothingSeconds = 0.05;

    // ========
    // State
    // ========
    juce::dsp::Phase<float> phase;
    juce::SmoothedValue<float> rateHz;
    float sampleRateHz = 0.0f;
    CrossfadeSwitcher<LfoWaveformShape> waveformSwitcher;
};

}  // namespace tremolo
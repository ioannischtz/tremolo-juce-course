#pragma once

#include "juce_core/juce_core.h"
#include <array>
#include <cmath>
#include <cstddef>
#include <utility>

namespace tremolo {

inline constexpr auto twoPi = juce::MathConstants<float>::twoPi;

enum class LfoWaveformShape : std::size_t {
    sine,
    triangle,
    softSquare,
    count,
};

using WaveformShapeFunction = float (*)(float phaseTurns) noexcept;

inline float sineShape(float p) noexcept {
    return std::sin(twoPi * p);
}

// https://en.wikipedia.org/wiki/Triangle_wave general definition:
// x(t) = 4 |t - floor(t + 3/4) + 1/4| - 1
inline float triangleShape(float p) noexcept {
    return (4.0f * std::abs(p - std::floor(p + 0.75f) + 0.25f)) - 1.0f;
}

inline float softSquareShape(float p) noexcept {
    return std::tanh(3.0f * std::sin(twoPi * p));
}

inline constexpr auto waveformTable = std::to_array<WaveformShapeFunction>({
    &sineShape,
    &triangleShape,
    &softSquareShape,
});

static_assert(waveformTable.size() == std::to_underlying(LfoWaveformShape::count));

inline float evaluateWaveformShape(LfoWaveformShape shape, float p) noexcept {
    const auto index = std::to_underlying(shape);
    jassert(index < waveformTable.size());
    return waveformTable[index](p);
}

}  // namespace tremolo

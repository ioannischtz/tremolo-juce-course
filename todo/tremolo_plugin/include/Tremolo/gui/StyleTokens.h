#pragma once

namespace tremolo::style_tokens::colors {

inline const juce::Colour surface {0xFF153245};
inline const juce::Colour accent {0xFFFFAA00};
inline const juce::Colour text {0xFFDDECFF};
inline const juce::Colour textOnAccent {0xFF501A0B};
inline const juce::Colour textMuted {0xFF6EA0C7};
inline const juce::Colour knobCanal {0xFF2A3A3B};
inline const juce::Colour knobStroke {0xFF0B1E3A};
inline const juce::Colour menuBorder {0xFF0C0E16};

}  // namespace tremolo::style_tokens::colors

namespace tremolo::style_tokens::gradients {
[[nodiscard]] inline juce::ColourGradient inset(const juce::Rectangle<float>& bounds) {
    auto insetGradient = juce::ColourGradient::vertical(juce::Colour {0xFF22232C}, juce::Colour {0xFF263235}, bounds);
    insetGradient.addColour(0.35, juce::Colour {0xFF303538});
    return insetGradient;
}

[[nodiscard]] inline juce::ColourGradient control(const juce::Rectangle<float>& bounds) {
    auto insetGradient = juce::ColourGradient::vertical(juce::Colour {0xFF4A7090}, juce::Colour {0xFF324258}, bounds);
    insetGradient.addColour(0.73, juce::Colour {0xFF315160});
    return insetGradient;
}

[[nodiscard]] inline juce::ColourGradient controlAccented(const juce::Rectangle<float>& bounds) {
    return juce::ColourGradient::vertical(juce::Colour {0xFFFF901A}, juce::Colour {0xFFFFC300}, bounds);
}

[[nodiscard]] inline juce::ColourGradient knobTop(const juce::Rectangle<float>& bounds) {
    auto knobTopGradient = juce::ColourGradient {juce::Colour {0xFF6697CB},
                                                 bounds.getCentreX(),
                                                 bounds.getY() - 7.f,
                                                 juce::Colour {0xFF1B1E48},
                                                 bounds.getCentreX(),
                                                 bounds.getBottom() + 41.f,
                                                 true};
    knobTopGradient.addColour(0.66, juce::Colour {0xFF0C2338});
    return knobTopGradient;
}

[[nodiscard]] inline juce::ColourGradient knobTopEdge(const juce::Rectangle<float>& bounds) {
    auto knobTopEdgeGradient = juce::ColourGradient {juce::Colour {0xFF8FFFFF},
                                                     bounds.getCentreX(),
                                                     bounds.getY(),
                                                     juce::Colour {0xFF1A0F4E},
                                                     bounds.getCentreX(),
                                                     bounds.getBottom() + 6.f,
                                                     true};
    knobTopEdgeGradient.addColour(0.55, juce::Colour {0xFF8078F4});
    return knobTopEdgeGradient;
}

[[nodiscard]] inline juce::ColourGradient knob(const juce::Rectangle<float>& bounds) {
    auto knobGradient = juce::ColourGradient::vertical(juce::Colour {0xFF4A7090}, juce::Colour {0xFF060F1C}, bounds);
    knobGradient.addColour(0.29, juce::Colour {0xFF396086});
    knobGradient.addColour(0.75, juce::Colour {0xFF2C3648});
    return knobGradient;
}

}  // namespace tremolo::style_tokens::gradients

namespace tremolo::style_tokens::radii {
inline constexpr float small  = 4.0f;
inline constexpr float medium = 6.0f;
inline constexpr float large  = 8.0f;
}  // namespace tremolo::style_tokens::radii

namespace tremolo::style_tokens::gap {
inline constexpr float small  = 4.0f;
inline constexpr float medium = 8.0f;
inline constexpr float large  = 18.0f;
}  // namespace tremolo::style_tokens::gap

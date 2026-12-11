#pragma once

#include "TremoloPluginAssets.h"

#include <juce_graphics/juce_graphics.h>

namespace tremolo::typography {
enum class Size : std::uint8_t {
    small  = 10,
    medium = 12,
    large  = 14,
};

enum class Emphasis : std::uint8_t {
    normal,
    strong,
};

namespace detail {
    [[nodiscard]] inline juce::Typeface::Ptr interMediumTypeface() {
        static const auto typeface = juce::Typeface::createSystemTypefaceFor(tremolo::assets::InterMedium_ttf,
                                                                             tremolo::assets::InterMedium_ttfSize);
        return typeface;
    }

    [[nodiscard]] inline juce::Typeface::Ptr interBoldTypeface() {
        static const auto typeface =
            juce::Typeface::createSystemTypefaceFor(tremolo::assets::InterBold_ttf, tremolo::assets::InterBold_ttfSize);
        return typeface;
    }

    [[nodiscard]] inline juce::FontOptions makeFontOptions(Size size, const Emphasis emphasis) {
        const auto typeface = emphasis == Emphasis::normal ? interMediumTypeface() : interBoldTypeface();

        return juce::FontOptions {typeface}.withPointHeight(static_cast<float>(size));
    }
}  // namespace detail

[[nodiscard]] inline juce::FontOptions label(const Size size         = Size::medium,
                                             const Emphasis emphasis = Emphasis::normal) {
    return detail::makeFontOptions(size, emphasis);
}

[[nodiscard]] inline juce::FontOptions control(const Size size         = Size::medium,
                                               const Emphasis emphasis = Emphasis::normal) {
    return detail::makeFontOptions(size, emphasis);
}

[[nodiscard]] inline juce::FontOptions readout(const Size size         = Size::medium,
                                               const Emphasis emphasis = Emphasis::normal) {
    return detail::makeFontOptions(size, emphasis);
}
}  // namespace tremolo::typography
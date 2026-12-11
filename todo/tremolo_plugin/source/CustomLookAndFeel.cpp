#include "tremolo_plugin/include/Tremolo/gui/Typography.h"

namespace tremolo {
void CustomLookAndFeel::drawToggleButton(juce::Graphics& g,
                                         juce::ToggleButton& button,
                                         const bool shouldDrawButtonAsHighlighted,
                                         bool /* shouldDrawButtonAsDown */) {
    const auto bounds   = button.getLocalBounds().reduced(2);
    const auto bgBounds = button.getLocalBounds();

    auto bgGradient = juce::ColourGradient::vertical(juce::Colour {0xFF22232C}, juce::Colour {0xFF303538}, bgBounds);
    bgGradient.addColour(0.35, juce::Colour {0xFF263235});
    g.setGradientFill(bgGradient);
    g.fillRoundedRectangle(bgBounds.toFloat(), 6.0f);

    if (button.getToggleState()) {
        const auto buttonGradient =
            juce::ColourGradient::vertical(juce::Colour {0xFFFF901A}, juce::Colour {0xFFFFC300}, bounds);
        g.setGradientFill(buttonGradient);
        g.fillRoundedRectangle(bounds.toFloat(), 4.0f);

        g.setColour(juce::Colour {0xFF501A0B});
    } else {
        auto buttonGradient =
            juce::ColourGradient::vertical(juce::Colour {0xFF4A7090}, juce::Colour {0xFF324358}, bounds);
        buttonGradient.addColour(0.73, juce::Colour {0xFF315160});
        g.setGradientFill(buttonGradient);
        g.fillRoundedRectangle(bounds.toFloat(), 4.0f);

        g.setColour(juce::Colour {0xFFDDECFF});
    }
    const auto opacity = shouldDrawButtonAsHighlighted ? 0.7f : 1.0f;
    g.setOpacity(opacity);
    g.setFont(juce::Font {typography::control(typography::Size::medium, typography::Emphasis::strong)});
    g.drawText(button.getButtonText(), bounds, juce::Justification::centred, false);
}
}  // namespace tremolo

#pragma once

#include <optional>

#include "juce_gui_basics/juce_gui_basics.h"

#include "Typography.h"

namespace tremolo {
class LabelFor final: public juce::Label {
  public:
    enum class Placement : std::uint8_t {
        left,
        right,
        top,
        bottom,
        center,
    };

    // TODO: std::optional to denote optional spec args feels like a code-smell
    // We are essentially using "null as state". Obvious, common anti-pattern..
    // Potential Refactor: Just offer overloads with all possible spec options
    struct Spec {
        Placement placement         = Placement::top;
        std::optional<int> widthPx  = std::nullopt;  // nullopt: fit text; otherwise > 0
        std::optional<int> heightPx = std::nullopt;  // nullopt: fit font; otherwise > 0
        int gapPx                   = 4;             // ignored for Placement::center
    };

    LabelFor(juce::Component& target, const juce::String& textArg)
        : LabelFor {target, textArg, Spec {}} {}

    LabelFor(juce::Component& target, const juce::String& textArg, const Spec& specArg)
        : juce::Label({}, textArg),
          placement(specArg.placement),
          fixedWidthPx(specArg.widthPx),
          fixedHeightPx(specArg.heightPx),
          gapPx(specArg.gapPx) {
        jassert(!fixedWidthPx.has_value() || *fixedWidthPx > 0);
        jassert(!fixedHeightPx.has_value() || *fixedHeightPx > 0);

        setInterceptsMouseClicks(false, false);
        juce::Label::attachToComponent(&target, placement == Placement::left);
        setFontAndResize(typography::label());
    }

    // ========
    // Public Methods
    // ========
    void setFontAndResize(const juce::FontOptions& options) {
        juce::Label::setFont(juce::Font {options});
        updateBounds();
    }

    void setBorderSizeAndResize(const juce::BorderSize<int> newBorderSize) {
        juce::Label::setBorderSize(newBorderSize);
        updateBounds();
    }

  private:
    // Disable these methods
    using juce::Label::attachToComponent;
    using juce::Label::isAttachedOnLeft;

    // ========
    // Methods
    // ========
    [[nodiscard]] juce::Rectangle<int> boundsForTarget(const juce::Rectangle<int> targetBounds) {
        if (placement == Placement::center) {
            return targetBounds;
        }

        const auto labelWidth  = fixedWidthPx.has_value() ? *fixedWidthPx : calculateFittedWidthPx();
        const auto labelHeight = fixedHeightPx.has_value() ? *fixedHeightPx : calculateFittedHeightPx();

        switch (placement) {
        case Placement::left:
            return {
                targetBounds.getX() - gapPx - labelWidth,
                targetBounds.getCentreY() - (labelHeight / 2),
                labelWidth,
                labelHeight,
            };
        case Placement::right:
            return {
                targetBounds.getRight() + gapPx,
                targetBounds.getCentreY() - (labelHeight / 2),
                labelWidth,
                labelHeight,
            };
        case Placement::top:
            return {
                targetBounds.getX(),
                targetBounds.getY() - gapPx - labelHeight,
                labelWidth,
                labelHeight,
            };
        case Placement::bottom:
            return {
                targetBounds.getX(),
                targetBounds.getBottom() + gapPx,
                labelWidth,
                labelHeight,
            };
        case Placement::center:
            return targetBounds;
        }
        return targetBounds;
    }

    int calculateFittedWidthPx() {
        auto& lf               = getLookAndFeel();
        const auto labelFont   = lf.getLabelFont(*this);
        const auto labelBorder = lf.getLabelBorderSize(*this);

        return juce::GlyphArrangement::getStringWidthInt(labelFont, getText()) + labelBorder.getLeftAndRight();
    }

    int calculateFittedHeightPx() {
        auto& lf               = getLookAndFeel();
        const auto labelFont   = lf.getLabelFont(*this);
        const auto labelBorder = lf.getLabelBorderSize(*this);

        return labelBorder.getTopAndBottom() + juce::roundToInt(labelFont.getHeight() + 0.5f);
    }

    void updateBounds() {
        if (const auto* target = getAttachedComponent()) {
            setBounds(boundsForTarget(target->getBounds()));
        }
    }

    // TODO: we are overriding an @internal method
    // seems fishy
    // Perhaps should refactor to composition instead of inheritance?
    void componentMovedOrResized(Component& /*component*/, bool /*wasMoved*/, bool /*wasResized*/) override {
        if (placement == Placement::center) {
            setJustificationType(juce::Justification::centred);
        }
        updateBounds();
    }

    void lookAndFeelChanged() override {
        juce::Label::lookAndFeelChanged();
        updateBounds();
    }

    // ========
    // State
    // ========
    Placement placement;
    std::optional<int> fixedWidthPx;
    std::optional<int> fixedHeightPx;
    int gapPx;
};
}  // namespace tremolo

#pragma once
#include "juce_gui_basics/juce_gui_basics.h"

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

    struct Spec {
        Placement placement;
        int widthPx;
        int gapPx = 4;
    };

    LabelFor(juce::Component& target, const juce::String& textArg, const Spec specArg)
        : juce::Label({}, textArg),
          spec(specArg) {
        setInterceptsMouseClicks(false, false);
        juce::Label::attachToComponent(&target, specArg.placement == Placement::left);
    }

    // ========
    // Public Methods
    // ========
    static juce::Rectangle<int>
    boundsFor(const juce::Rectangle<int> targetBounds, const Spec spec, int labelHeightPx) noexcept {
        switch (spec.placement) {
        case Placement::left:
            return {
                targetBounds.getX() - spec.gapPx - spec.widthPx,
                targetBounds.getCentreY() - (labelHeightPx / 2),
                spec.widthPx,
                labelHeightPx,
            };
        case Placement::right:
            return {
                targetBounds.getRight() + spec.gapPx,
                targetBounds.getCentreY() - (labelHeightPx / 2),
                spec.widthPx,
                labelHeightPx,
            };
        case Placement::top:
            return {
                targetBounds.getCentreX() - (spec.widthPx / 2),
                targetBounds.getY() - spec.gapPx - labelHeightPx,
                spec.widthPx,
                labelHeightPx,
            };
        case Placement::bottom:
            return {
                targetBounds.getCentreX() - (spec.widthPx / 2),
                targetBounds.getBottom() + spec.gapPx,
                spec.widthPx,
                labelHeightPx,
            };
        case Placement::center: {
            return targetBounds;
        }
        }
        return targetBounds;
    }

    void setFont(const juce::Font& newFont) {
        juce::Label::setFont(newFont);
        updateBounds();
    }

    void setBorderSize(juce::BorderSize<int> newBorderSize) {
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
    int labelHeightPx() {
        auto& lf               = getLookAndFeel();
        const auto labelFont   = lf.getLabelFont(*this);
        const auto labelBorder = lf.getLabelBorderSize(*this);

        return labelBorder.getTopAndBottom() + juce::roundToInt(labelFont.getHeight() + 0.5f);
    }

    void updateBounds() {
        if (const auto* target = getAttachedComponent()) {
            setBounds(boundsFor(target->getBounds(), spec, labelHeightPx()));
        }
    }

    // TODO: we are overriding an @internal method
    // seems fishy
    // Perhaps should refactor to composition instead of inheritance?
    void componentMovedOrResized(Component& /*component*/, bool /*wasMoved*/, bool /*wasResized*/) override {
        if (spec.placement == Placement::center) {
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
    Spec spec;
};
}  // namespace tremolo
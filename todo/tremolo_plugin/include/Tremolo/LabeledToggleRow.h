#pragma once

#include "juce_gui_basics/juce_gui_basics.h"

namespace tremolo {
class LabeledToggleRow: public juce::Component {
  public:
    enum class LabelPosition {
        left,
        right,
    };

    static constexpr int maxBoxSizePx = 24;
    static constexpr int gapPx        = 6;

    LabeledToggleRow(const juce::String& initialLabelText = {}, LabelPosition initialPosition = LabelPosition::left)
        : labelPosition {initialPosition} {
        label.setText(initialLabelText, juce::dontSendNotification);
        label.setInterceptsMouseClicks(false, false);
        updateLabelJustification();

        toggleButton.setButtonText({});
        addAndMakeVisible(label);
        addAndMakeVisible(toggleButton);
    }

    void resized() override {
        auto area          = getLocalBounds();
        const auto boxSize = juce::jmin(maxBoxSizePx, area.getHeight());

        switch (labelPosition) {
        case LabelPosition::left: {
            toggleButton.setBounds(area.removeFromRight(boxSize).withSizeKeepingCentre(boxSize, boxSize));
            area.removeFromRight(gapPx);
            label.setBounds(area);
            break;
        }
        case LabelPosition::right: {
            toggleButton.setBounds(area.removeFromLeft(boxSize).withSizeKeepingCentre(boxSize, boxSize));
            area.removeFromLeft(gapPx);
            label.setBounds(area);
            break;
        }
        }
    }

    void changeWidthToFitText() {
        changeWidthToFitText(label.getText());
    }

    void changeWidthToFitText(const juce::String& text) {
        const auto font              = label.getLookAndFeel().getLabelFont(label);
        const auto textWidthPx       = juce::GlyphArrangement::getStringWidthInt(font, text);
        const auto boxSize           = juce::jmin(maxBoxSizePx, getHeight());
        constexpr auto textPaddingPx = 8;  // small buffer to avoid ellipsis

        setSize(textWidthPx + gapPx + boxSize + textPaddingPx, getHeight());
    }

    void setLabelText(const juce::String& newText) {
        label.setText(newText, juce::dontSendNotification);
    }

    void setLabelPosition(LabelPosition newPosition) {
        if (labelPosition == newPosition) {
            return;
        }

        labelPosition = newPosition;
        updateLabelJustification();
        resized();
    }

    void mouseUp(const juce::MouseEvent&) override {
        toggleButton.triggerClick();
    }

    juce::ToggleButton& getToggleButton() {
        return toggleButton;
    }

    juce::Label& getLabel() {
        return label;
    }

  private:
    void updateLabelJustification() {
        label.setJustificationType(labelPosition == LabelPosition::left ? juce::Justification::centredRight
                                                                        : juce::Justification::centredLeft);
    }

    LabelPosition labelPosition;
    juce::Label label;
    juce::ToggleButton toggleButton;
};
}  // namespace tremolo

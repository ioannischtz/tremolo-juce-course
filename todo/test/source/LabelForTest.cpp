#include <gtest/gtest.h>
#include <tremolo_plugin/include/Tremolo/LabelFor.h>

#include <array>

namespace tremolo {
namespace {
    const auto targetBounds = juce::Rectangle<int> {100, 100, 80, 40};

    struct PlacementCase {
        LabelFor::Placement placement;
        juce::Rectangle<int> expectedBounds;
    };
}  // namespace

class LabelForTest: public ::testing::Test {
  protected:
    juce::ScopedJuceInitialiser_GUI juceInitialiser;
};

TEST_F(LabelForTest, DefaultsToTopWithGapAndFittedSize) {
    juce::Component target;
    LabelFor label {target, "GAIN"};
    target.setBounds(targetBounds);

    auto& lf            = label.getLookAndFeel();
    const auto font     = lf.getLabelFont(label);
    const auto border   = lf.getLabelBorderSize(label);
    const auto widthPx  = juce::GlyphArrangement::getStringWidthInt(font, label.getText()) + border.getLeftAndRight();
    const auto heightPx = border.getTopAndBottom() + juce::roundToInt(font.getHeight() + 0.5f);

    EXPECT_EQ(widthPx, label.getWidth());
    EXPECT_EQ(heightPx, label.getHeight());
    EXPECT_EQ(targetBounds.getCentreX() - (widthPx / 2), label.getX());
    EXPECT_EQ(targetBounds.getY() - 4 - heightPx, label.getY());
}

TEST_F(LabelForTest, UsesExplicitSizeAndGapForEveryPlacement) {
    constexpr auto widthPx  = 24;
    constexpr auto heightPx = 20;
    constexpr auto gapPx    = 3;

    const auto cases = std::array {
        PlacementCase {
            LabelFor::Placement::left,
            {targetBounds.getX() - gapPx - widthPx, targetBounds.getCentreY() - (heightPx / 2), widthPx, heightPx},
        },
        PlacementCase {
            LabelFor::Placement::right,
            {targetBounds.getRight() + gapPx, targetBounds.getCentreY() - (heightPx / 2), widthPx, heightPx},
        },
        PlacementCase {
            LabelFor::Placement::top,
            {targetBounds.getCentreX() - (widthPx / 2), targetBounds.getY() - gapPx - heightPx, widthPx, heightPx},
        },
        PlacementCase {
            LabelFor::Placement::bottom,
            {targetBounds.getCentreX() - (widthPx / 2), targetBounds.getBottom() + gapPx, widthPx, heightPx},
        },
        PlacementCase {
            LabelFor::Placement::center,
            targetBounds,
        },
    };

    for (const auto& testCase : cases) {
        SCOPED_TRACE(testing::Message() << "placement " << static_cast<int>(testCase.placement));

        juce::Component target;
        target.setBounds(targetBounds);

        LabelFor label {
            target,
            "LABEL",
            {
                .placement = testCase.placement,
                .widthPx   = widthPx,
                .heightPx  = heightPx,
                .gapPx     = gapPx,
            },
        };

        EXPECT_EQ(testCase.expectedBounds, label.getBounds());
    }
}

TEST_F(LabelForTest, FittedWidthTracksTextChanges) {
    juce::Component target;
    target.setBounds(targetBounds);

    LabelFor label {target, "SHORT"};
    const auto shortWidthPx = label.getWidth();

    label.setText("A MUCH LONGER LABEL", juce::dontSendNotification);

    EXPECT_GT(label.getWidth(), shortWidthPx);
}

TEST_F(LabelForTest, ExplicitSizeDoesNotChangeWithText) {
    juce::Component target;
    target.setBounds(targetBounds);

    LabelFor label {
        target,
        "SHORT",
        {
            .placement = LabelFor::Placement::right,
            .widthPx   = 24,
            .heightPx  = 20,
            .gapPx     = 0,
        },
    };

    label.setText("A MUCH LONGER LABEL", juce::dontSendNotification);

    EXPECT_EQ(24, label.getWidth());
    EXPECT_EQ(20, label.getHeight());
}

TEST_F(LabelForTest, CenterIgnoresSizeAndGap) {
    juce::Component target;
    target.setBounds(targetBounds);

    LabelFor label {
        target,
        "CENTER",
        {
            .placement = LabelFor::Placement::center,
            .widthPx   = 24,
            .heightPx  = 20,
            .gapPx     = 3,
        },
    };

    EXPECT_EQ(targetBounds, label.getBounds());
    EXPECT_EQ(juce::Justification {juce::Justification::centred}, label.getJustificationType());
}
}  // namespace tremolo

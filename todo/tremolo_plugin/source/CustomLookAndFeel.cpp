#include "tremolo_plugin/include/Tremolo/gui/Typography.h"

namespace tremolo {
void CustomLookAndFeel::drawToggleButton(juce::Graphics& g,
                                         juce::ToggleButton& button,
                                         const bool shouldDrawButtonAsHighlighted,
                                         bool /* shouldDrawButtonAsDown */) {
    ToggleButtonPainter::paint(g, button, shouldDrawButtonAsHighlighted);
}
}  // namespace tremolo

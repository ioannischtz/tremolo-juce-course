#include <algorithm>
#include <tremolo_plugin/tremolo_plugin.h>
#include <gtest/gtest.h>

namespace tremolo {
namespace {
    juce::MemoryBlock makeState(float inputGainDB, float modulationDepth) {
        PluginProcessor processor;
        auto& parameters = processor.getParameterRefs();

        parameters.rateHz          = 10.f;
        parameters.modulationDepth = modulationDepth;
        parameters.inputGainDB     = inputGainDB;
        parameters.outputGainDB    = 0.f;
        parameters.isBypassed      = false;
        parameters.waveformShape   = 0;

        juce::MemoryBlock state;
        processor.getStateInformation(state);
        return state;
    }
}  // namespace

/** This test doesn't test anything but shows that you can instantiate and use a
 * plugin processor in test */
TEST(PluginProcessor, PlaceholderTest) {
    PluginProcessor const processor {};
}

TEST(PluginProcessor, StateRestoredBeforePrepareIsAppliedImmediately) {
    const auto state = makeState(6.f, 0.f);

    PluginProcessor processor;
    processor.setStateInformation(state.getData(), static_cast<int>(state.getSize()));
    processor.setPlayConfigDetails(2, 2, 48000.0, 512);
    processor.prepareToPlay(48000.0, 512);

    juce::AudioBuffer<float> buffer {2, 512};
    std::fill_n(buffer.getWritePointer(0), buffer.getNumSamples(), 0.25f);
    std::fill_n(buffer.getWritePointer(1), buffer.getNumSamples(), 0.25f);
    juce::MidiBuffer midi;

    processor.processBlock(buffer, midi);

    const auto expected = 0.25f * juce::Decibels::decibelsToGain(6.0f);
    EXPECT_NEAR(expected, buffer.getSample(0, 0), 1e-6f);
    EXPECT_NEAR(expected, buffer.getSample(1, 511), 1e-6f);
}

TEST(PluginProcessor, StateRestoredDuringPlaybackIsAppliedAtNextBlock) {
    PluginProcessor processor;
    processor.setPlayConfigDetails(2, 2, 48000.0, 512);
    processor.prepareToPlay(48000.0, 512);

    juce::AudioBuffer<float> buffer {2, 512};
    juce::MidiBuffer midi;

    std::fill_n(buffer.getWritePointer(0), buffer.getNumSamples(), 0.25f);
    std::fill_n(buffer.getWritePointer(1), buffer.getNumSamples(), 0.25f);
    processor.processBlock(buffer, midi);

    const auto state = makeState(-6.f, 0.f);
    processor.setStateInformation(state.getData(), static_cast<int>(state.getSize()));

    std::fill_n(buffer.getWritePointer(0), buffer.getNumSamples(), 0.25f);
    std::fill_n(buffer.getWritePointer(1), buffer.getNumSamples(), 0.25f);
    processor.processBlock(buffer, midi);

    const auto expected = 0.25f * juce::Decibels::decibelsToGain(-6.0f);
    EXPECT_NEAR(expected, buffer.getSample(0, 0), 1e-6f);
}
}  // namespace tremolo

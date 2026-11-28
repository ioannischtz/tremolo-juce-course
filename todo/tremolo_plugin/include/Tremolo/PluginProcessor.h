#pragma once

#include <atomic>
#include "tremolo_plugin/include/Tremolo/BypassTransitionSmoother.h"
#include "tremolo_plugin/include/Tremolo/Gain.h"
#include "tremolo_plugin/include/Tremolo/Parameters.h"

namespace tremolo {
class PluginProcessor: public juce::AudioProcessor {
  public:
    PluginProcessor();

    enum class ProcessorIndex : int {
        inputGainIndex = 0,
        tremoloIndex,
        outputGainIndex,
    };

    void prepareToPlay(double sampleRate, int expectedMaxFramesPerBlock) override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    void releaseResources() override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorParameter* getBypassParameter() const override;

    Parameters& getParameterRefs() noexcept {
        return parameters;
    }

  private:
    void applyForcedStateFromParameters() noexcept;

    Parameters parameters {*this};

    juce::dsp::ProcessorChain<Gain, Tremolo, Gain> processorChain;
    BypassTransitionSmoother bypassTransitionSmoother;
    std::atomic<bool> stateRestorePending {false};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginProcessor)
};
}  // namespace tremolo

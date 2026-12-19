#pragma once
#include "LargestPrimeNumberTask.h"

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_events/juce_events.h>

class LongRunningTask: public juce::Component {
    using safeThis = juce::Component::SafePointer<LongRunningTask>;

  public:
    LongRunningTask()
        : task {
              [safeThis {this}](const double newProgress) {
                  if (safeThis == nullptr) {
                      return;
                  }
                  safeThis->progress = newProgress;
              },
              [safeThis {this}](const int largestPrimeNumberFound) {
                  if (safeThis == nullptr) {
                      return;
                  }
                  safeThis->progress = 0.0;
                  safeThis->resultLabel.setText("Largest prime number < " + juce::String {LargestPrimeNumberTask::limit}
                                                    + " found: " + juce::String {largestPrimeNumberFound},
                                                juce::dontSendNotification);
              },
          } {
        startButton.onClick = [this]() {
            if (!task.start()) {
                return;
            }
            progress = 0.0;
        };

        addAndMakeVisible(startButton);
        addAndMakeVisible(progressBar);

        resultLabel.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(resultLabel);

        setSize(500, 300);
    }

    void resized() override {
        auto bounds = getLocalBounds();

        startButton.setBounds(bounds.removeFromTop(100).reduced(20));
        progressBar.setBounds(bounds.removeFromTop(100).reduced(20));
        resultLabel.setBounds(bounds.removeFromTop(100).reduced(20));
    }

  private:
    juce::TextButton startButton {"Click to start looking for prime numbers"};
    double progress {0.0};
    juce::ProgressBar progressBar {progress, juce::ProgressBar::Style::linear};
    juce::Label resultLabel {"result label", "The result should appear here"};

    LargestPrimeNumberTask task;
};

using MainComponent = LongRunningTask;

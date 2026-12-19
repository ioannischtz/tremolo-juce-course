#pragma once

#include <juce_events/juce_events.h>

class LargestPrimeNumberTask final: private juce::Thread {
    using ProgressCallback  = std::function<void(double)>;
    using CompletedCallback = std::function<void(int)>;

  public:
    explicit LargestPrimeNumberTask(ProgressCallback onProgressCb, CompletedCallback onCompletedCb)
        : juce::Thread {"LargestPrimeNumberTask"},
          onProgress {std::move(onProgressCb)},
          onCompleted {std::move(onCompletedCb)} {}

    ~LargestPrimeNumberTask() override {
        stop();
    }

    bool start() {
        if (isThreadRunning()) {
            return false;
        }
        return startThread();
    }

    void stop() {
        stopThread(1000);
    }

    void run() override {
        findLargestPrimeNumberWithinLimit();
    }

    static constexpr auto limit = 10'000'000;

  private:
    void findLargestPrimeNumberWithinLimit() {
        auto progressPercent              = 0;
        constexpr auto progressMultiplier = 100.0 / limit;

        auto largestPrimeNumberFound = 2;

        for (int currentExaminedNumber = 3; currentExaminedNumber < limit; currentExaminedNumber += 2) {
            if (threadShouldExit()) {
                return;
            }

            auto isPrime = true;

            for (long i = 3; i <= std::sqrt(currentExaminedNumber); i++) {
                if (currentExaminedNumber % i == 0) {
                    isPrime = false;
                    break;
                }
            }

            if (isPrime) {
                largestPrimeNumberFound = currentExaminedNumber;
            }

            const auto newProgressPercent = static_cast<int>(currentExaminedNumber * progressMultiplier);
            if (progressPercent < newProgressPercent) {
                progressPercent        = newProgressPercent;
                const auto newProgress = juce::jmap(static_cast<double>(progressPercent), 0.0, 100.0, 0.0, 1.0);
                onProgressCallAsync(newProgress);
            }
        }

        onCompletedCallAsync(largestPrimeNumberFound);
    }

    void onProgressCallAsync(double newProgress) {
        if (onProgress == nullptr) {
            return;
        }

        juce::MessageManager::callAsync([callback = onProgress, newProgress] { callback(newProgress); });
    }

    void onCompletedCallAsync(int largestPrimeNumberFound) {
        if (onCompleted == nullptr) {
            return;
        }
        juce::MessageManager::callAsync(
            [callback = onCompleted, largestPrimeNumberFound] { callback(largestPrimeNumberFound); });
    }

    ProgressCallback onProgress;
    CompletedCallback onCompleted;
};
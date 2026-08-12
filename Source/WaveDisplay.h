#pragma once
#include <JuceHeader.h>
#include "AudioEngine.h"

class WaveDisplay : public juce::Component, public juce::Timer
{
public:
    WaveDisplay(juce::String name, juce::AbstractFifo& fifoSrc, std::vector<float>& bufferSrc);
    ~WaveDisplay() override;

    void paint(juce::Graphics& g) override;
    void timerCallback() override;

private:
    juce::String label;
    juce::AbstractFifo& fifo;
    std::vector<float>& srcBuffer;
    std::vector<float> displayWave;
};
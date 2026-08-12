#pragma once
#include <JuceHeader.h>
#include "AudioEngine.h"
#include "WaveDisplay.h"
#include "FftDisplay.h"

class MainComponent : public juce::Component
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics&) override {}
    void resized() override;

private:
    AudioEngine engine;
    juce::AudioDeviceManager audioDeviceManager;
    std::unique_ptr<juce::AudioSourcePlayer> audioPlayer;

    WaveDisplay dispPulse1;
    WaveDisplay dispPulse2;
    WaveDisplay dispTri;
    WaveDisplay dispNoise;
    // fft
    std::unique_ptr<FftDisplay> fftDisplay;

    juce::Slider freq1, freq2, freq3, freq4;
    juce::Slider dutySlider;
};
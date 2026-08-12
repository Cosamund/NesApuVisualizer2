#pragma once
#include <JuceHeader.h>
#include "NesChannels/PulseChannel.h"
#include "NesChannels/TriangleChannel.h"
#include "NesChannels/NoiseChannel.h"

class AudioEngine : public juce::AudioSource
{
public:
    AudioEngine();
    ~AudioEngine() override = default;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void releaseResources() override {}
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;

    PulseChannel pulse1, pulse2;
    TriangleChannel triangle;
    NoiseChannel noise;

    static constexpr int WaveBufferSize = 512;
    // FIFO容量 >= 显示缓冲区，推荐 ×2
    juce::AbstractFifo fifoPulse1{WaveBufferSize * 2};
    juce::AbstractFifo fifoPulse2{WaveBufferSize * 2};
    juce::AbstractFifo fifoTriangle{WaveBufferSize * 2};
    juce::AbstractFifo fifoNoise{WaveBufferSize * 2};

    std::vector<float> waveBufPulse1;
    std::vector<float> waveBufPulse2;
    std::vector<float> waveBufTriangle;
    std::vector<float> waveBufNoise;

    static constexpr int FftOrder = 9;     // 2^9 = 512点FFT
    static constexpr int FftSize = 1 << FftOrder;
    juce::AbstractFifo fifoForFft{FftSize};
    std::vector<float> fftInputBuffer;    // 收集混合采样，凑满一帧送给FFT

    double sampleRate = 44100.0;
private:
    double fs = 44100.0;
};
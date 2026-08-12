#include "AudioEngine.h"

float PulseChannel::nextSample()
{
    if (!enabled) return 0.f;
    phase += phaseDelta;
    while (phase > juce::MathConstants<float>::twoPi)
        phase -= juce::MathConstants<float>::twoPi;

    float wave = (std::fmod(phase, juce::MathConstants<float>::twoPi) < duty * juce::MathConstants<float>::twoPi) ? 1.f : -1.f;
    return wave * volume;
}

void PulseChannel::setFrequency(float freq)
{
    phaseDelta = juce::MathConstants<float>::twoPi * freq / sampleRate;
}

void PulseChannel::setDuty(float dutyRatio)
{
    duty = juce::jlimit(0.05f, 0.95f, dutyRatio);
}

//----------------------------------------

float TriangleChannel::nextSample()
{
    if (!enabled) return 0.f;
    phase += phaseDelta;
    while (phase > juce::MathConstants<float>::twoPi)
        phase -= juce::MathConstants<float>::twoPi;

    float val = 2.f * std::fabs(2.f * (phase / juce::MathConstants<float>::twoPi) - 1.f) - 1.f;
    return val * volume;
}

void TriangleChannel::setFrequency(float freq)
{
    phaseDelta = juce::MathConstants<float>::twoPi * freq / sampleRate;
}

//----------------------------------------

float NoiseChannel::nextSample()
{
    if (!enabled) return 0.f;
    phase += phaseDelta;
    while (phase > 1.f)
    {
        phase -= 1.f;
        uint16_t bit = (lfsr ^ (lfsr >> 1)) & 1;
        lfsr >>= 1;
        lfsr |= (bit << 14);
    }
    float out = (lfsr & 1) ? 1.f : -1.f;
    return out * volume;
}

void NoiseChannel::setFrequency(float freq)
{
    phaseDelta = freq / sampleRate;
}

//----------------------------------------

AudioEngine::AudioEngine()
{
    waveBufPulse1.resize(WaveBufferSize);
    waveBufPulse2.resize(WaveBufferSize);
    waveBufTriangle.resize(WaveBufferSize);
    waveBufNoise.resize(WaveBufferSize);

    fftInputBuffer.resize(FftSize);
}

void AudioEngine::prepareToPlay(int /*samplesPerBlockExpected*/, double sr)
{
    sampleRate = sr;
}

void AudioEngine::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    auto* left = bufferToFill.buffer->getWritePointer(0, bufferToFill.startSample);
    auto* right = bufferToFill.buffer->getWritePointer(1, bufferToFill.startSample);
    auto numSamples = bufferToFill.numSamples;

    std::vector<float> temp1(numSamples), temp2(numSamples), temp3(numSamples), temp4(numSamples);

    for (int i = 0; i < numSamples; i++)
    {
        float s1 = pulse1.nextSample();
        float s2 = pulse2.nextSample();
        float s3 = triangle.nextSample();
        float s4 = noise.nextSample();
        float mix = (s1 + s2 + s3 + s4) * 0.25f;

        left[i] = mix;
        right[i] = mix;

        temp1[i] = s1;
        temp2[i] = s2;
        temp3[i] = s3;
        temp4[i] = s4;

        // 将混合样本推入FFT采集缓冲区
        auto fftScope = fifoForFft.write(1);
        for(int b = 0; b < fftScope.blockSize1; b++)
            fftInputBuffer[fftScope.startIndex1 + b] = mix;
    }

    // 写入四路时域示波器FIFO
    auto writeFifo = [](juce::AbstractFifo& fifo, std::vector<float>& destBuf, const std::vector<float>& src, int num)
    {
        auto scope = fifo.write(num);
        int ptr = 0;
        for (int i = 0; i < scope.blockSize1; ++i)
            destBuf[scope.startIndex1 + i] = src[ptr++];
        for (int i = 0; i < scope.blockSize2; ++i)
            destBuf[scope.startIndex2 + i] = src[ptr++];
        fifo.finishedWrite(num);
    };

    writeFifo(fifoPulse1, waveBufPulse1, temp1, numSamples);
    writeFifo(fifoPulse2, waveBufPulse2, temp2, numSamples);
    writeFifo(fifoTriangle, waveBufTriangle, temp3, numSamples);
    writeFifo(fifoNoise, waveBufNoise, temp4, numSamples);
}
#pragma once
#include <JuceHeader.h>
#include <juce_dsp/juce_dsp.h>
#include "AudioEngine.h"

class FftDisplay : public juce::Component, public juce::Timer
{
public:
    FftDisplay(juce::String name_, AudioEngine& engine_)
        : name(name_), engine(engine_), fft(engine.FftOrder)
    {
        startTimerHz(40);
        fftData.resize(engine.FftSize * 2);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colours::black);
        g.setColour(juce::Colours::grey);
        g.drawText(name, getLocalBounds().reduced(8), juce::Justification::topLeft);

        auto area = getLocalBounds().reduced(10,24);
        auto w = (float)area.getWidth();
        auto h = (float)area.getHeight();

        g.setColour(juce::Colours::orange);
        juce::Path spectrumPath;
        bool first = true;

        int halfSize = engine.FftSize / 2;

        for (int bin = 0; bin < halfSize; bin++)
        {
            float mag = juce::Decibels::gainToDecibels(fftData[bin], -80.0f);
            mag = juce::jlimit(-80.0f, 0.0f, mag);

            float x = area.getX() + (float)bin / halfSize * w;
            float y = area.getBottom() + mag / 80.0f * h;

            if (first)
            {
                spectrumPath.startNewSubPath(x, y);
                first = false;
            }
            else
            {
                spectrumPath.lineTo(x, y);
            }
        }
        spectrumPath.lineTo(area.getBottomRight().toFloat());
        spectrumPath.lineTo(area.getBottomLeft().toFloat());
        spectrumPath.closeSubPath();
        g.fillPath(spectrumPath);
    }

    void timerCallback() override
    {
        if (engine.fifoForFft.getNumReady() < engine.FftSize)
            return;

        auto readScope = engine.fifoForFft.read(engine.FftSize);
        int ptr = 0;
        for(int i=0; i < readScope.blockSize1; i++)
            fftData[ptr++] = engine.fftInputBuffer[readScope.startIndex1 + i];
        for(int i=0; i < readScope.blockSize2; i++)
            fftData[ptr++] = engine.fftInputBuffer[readScope.startIndex2 + i];

        // 在timer内部创建窗函数，避开成员初始化报错
        juce::dsp::WindowingFunction<float> window(engine.FftSize, juce::dsp::WindowingFunction<float>::hann);
        window.multiplyWithWindowingTable(fftData.data(), engine.FftSize);
        fft.performFrequencyOnlyForwardTransform(fftData.data());
        repaint();
    }

private:
    juce::String name;
    AudioEngine& engine;
    juce::dsp::FFT fft;
    std::vector<float> fftData;
};
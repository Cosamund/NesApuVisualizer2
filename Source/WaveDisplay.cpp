#include "WaveDisplay.h"

WaveDisplay::WaveDisplay(juce::String name, juce::AbstractFifo& fifoSrc, std::vector<float>& bufferSrc)
    : label(name), fifo(fifoSrc), srcBuffer(bufferSrc)
{
    displayWave.resize(AudioEngine::WaveBufferSize);
    startTimerHz(60);
}

WaveDisplay::~WaveDisplay()
{
    stopTimer();
}

void WaveDisplay::timerCallback()
{
    const int maxRead = 128;
    auto avail = fifo.getNumReady();
    if (avail <= 0)
        return;

    int toRead = juce::jmin(avail, maxRead);
    auto readScope = fifo.read(toRead);

    int dst = (int)displayWave.size() - toRead;
    // 环形回填尾部
    for (int i = 0; i < readScope.blockSize1; ++i)
    {
        if (dst < (int)displayWave.size())
            displayWave[dst++] = srcBuffer[readScope.startIndex1 + i];
    }
    for (int i = 0; i < readScope.blockSize2; ++i)
    {
        if (dst < (int)displayWave.size())
            displayWave[dst++] = srcBuffer[readScope.startIndex2 + i];
    }

    fifo.finishedRead(toRead);
    repaint();
}

void WaveDisplay::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);
    g.setColour(juce::Colours::darkgrey);
    g.drawText(label, getLocalBounds().reduced(8), juce::Justification::topLeft);

    auto area = getLocalBounds().reduced(10, 24);
    auto w = (float)area.getWidth();
    auto h = (float)area.getHeight() / 2.f;
    auto midY = area.getY() + area.getHeight() * 0.5f;

    if (label.contains("MIXED"))
        g.setColour(juce::Colours::orange);
    else
        g.setColour(juce::Colours::limegreen);
    juce::Path path;
    bool first = true;

    for (int i = 0; i < (int)displayWave.size(); i++)
    {
        float x = area.getX() + (float)i / displayWave.size() * w;
        float y = midY - displayWave[i] * h;
        if (first)
        {
            path.startNewSubPath(x, y);
            first = false;
        }
        else
        {
            path.lineTo(x, y);
        }
    }
    g.strokePath(path, juce::PathStrokeType(1.8f));
}
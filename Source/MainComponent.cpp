#include "MainComponent.h"

MainComponent::MainComponent()
    : dispPulse1("Pulse 1", engine.fifoPulse1, engine.waveBufPulse1),
      dispPulse2("Pulse 2", engine.fifoPulse2, engine.waveBufPulse2),
      dispTri("Triangle", engine.fifoTriangle, engine.waveBufTriangle),
      dispNoise("Noise", engine.fifoNoise, engine.waveBufNoise)
{
    audioPlayer = std::make_unique<juce::AudioSourcePlayer>();
    audioPlayer->setSource(&engine);
    audioDeviceManager.initialise(0, 2, nullptr, true);
    audioDeviceManager.addAudioCallback(audioPlayer.get());

    fftDisplay = std::make_unique<FftDisplay>("FFT Spectrum（四路合成频谱）", engine);

    addAndMakeVisible(dispPulse1);
    addAndMakeVisible(dispPulse2);
    addAndMakeVisible(dispTri);
    addAndMakeVisible(dispNoise);
    addAndMakeVisible(*fftDisplay);

    // 频率旋钮
    auto setupSlider = [&](juce::Slider& s, float min, float max, float init)
    {
        addAndMakeVisible(s);
        s.setRange(min, max);
        s.setValue(init);
        s.onValueChange = [&]()
        {
            engine.pulse1.setFrequency((float)freq1.getValue());
            engine.pulse2.setFrequency((float)freq2.getValue());
            engine.triangle.setFrequency((float)freq3.getValue());
            engine.noise.setFrequency((float)freq4.getValue());
            engine.pulse1.setDuty((float)dutySlider.getValue());
            engine.pulse2.setDuty((float)dutySlider.getValue());
        };
    };

    setupSlider(freq1, 20.f, 2000.f, 220.f);
    setupSlider(freq2, 20.f, 2000.f, 330.f);
    setupSlider(freq3, 20.f, 1200.f, 440.f);
    setupSlider(freq4, 100.f, 8000.f, 1200.f);
    setupSlider(dutySlider, 0.125f, 0.75f, 0.25f);

    engine.pulse1.setFrequency(220);
    engine.pulse2.setFrequency(330);
    engine.triangle.setFrequency(440);
    engine.noise.setFrequency(1200);

    setSize(1100, 800);
}

MainComponent::~MainComponent()
{
    audioDeviceManager.removeAudioCallback(audioPlayer.get());
    audioPlayer->setSource(nullptr);
}

void MainComponent::resized()
{
    auto r = getLocalBounds().reduced(10);
    int sliderHeight = 60;

    auto sliderArea = r.removeFromTop(sliderHeight);
    freq1.setBounds(sliderArea.removeFromLeft(200).reduced(5));
    freq2.setBounds(sliderArea.removeFromLeft(200).reduced(5));
    freq3.setBounds(sliderArea.removeFromLeft(200).reduced(5));
    freq4.setBounds(sliderArea.removeFromLeft(200).reduced(5));
    dutySlider.setBounds(sliderArea.reduced(5));

    int upperTotal = r.getHeight() * 0.65;
    int singleUpperH = upperTotal / 4;

    dispPulse1.setBounds(r.removeFromTop(singleUpperH).reduced(0,5));
    dispPulse2.setBounds(r.removeFromTop(singleUpperH).reduced(0,5));
    dispTri.setBounds(r.removeFromTop(singleUpperH).reduced(0,5));
    dispNoise.setBounds(r.removeFromTop(singleUpperH).reduced(0,5));

    // 剩余全部高度给FFT频谱窗口
    fftDisplay->setBounds(r.reduced(0,5));
}
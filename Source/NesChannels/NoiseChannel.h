#pragma once
#include "NesChannelBase.h"

class NoiseChannel : public NesChannelBase
{
public:
    float nextSample() override;
    void setFrequency(float freq) override;

private:
    uint16_t lfsr = 0x7FFF;
    float phase = 0.f;
    float phaseDelta = 0.f;
    float sampleRate = 44100.f;

    friend class AudioEngine;
    void setSampleRate(float sr) { sampleRate = sr; }
};
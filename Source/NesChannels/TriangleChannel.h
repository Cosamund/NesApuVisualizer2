#pragma once
#include "NesChannelBase.h"

class TriangleChannel : public NesChannelBase
{
public:
    float nextSample() override;
    void setFrequency(float freq) override;

private:
    float phase = 0.f;
    float phaseDelta = 0.f;
    float sampleRate = 44100.f;

    friend class AudioEngine;
    void setSampleRate(float sr) { sampleRate = sr; }
};
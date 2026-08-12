#pragma once
#include "NesChannelBase.h"

class PulseChannel : public NesChannelBase
{
public:
    float nextSample() override;
    void setFrequency(float freq) override;
    void setDuty(float dutyRatio);

private:
    float phase = 0.f;
    float phaseDelta = 0.f;
    float duty = 0.25f;
    float sampleRate = 44100.f;

    friend class AudioEngine;
    void setSampleRate(float sr) { sampleRate = sr; }
};
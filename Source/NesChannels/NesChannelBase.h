#pragma once
#include <JuceHeader.h>

class NesChannelBase
{
public:
    virtual ~NesChannelBase() = default;
    virtual float nextSample() = 0;
    virtual void setFrequency(float freq) = 0;

    float volume = 0.2f;
    bool enabled = true;
};
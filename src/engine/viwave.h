// VIWave: a sound in the format of the sound processor (ADPCM), one or two channels.
#ifndef VIWAVE_H
#define VIWAVE_H

#include "visounddevice.h"

class VIWave : public VISound {
public:
    VIWave();
    virtual ~VIWave();          // the table is at 0x0C
    virtual float Volume() const;
    virtual void SetVolume(float newVolume);
    virtual float Pan() const;
    virtual void SetPan(float newPan);
    virtual int IsCached();

    int Create(VISoundDevice &newDevice, int newChannels, int unused, int newFrames, int newLoopStart);
    int Destroy();
    int Allocate(VISoundDevice &newDevice);
    int Deallocate();
    int Format() const;
    int ChannelCount() const;
    int SampleSize() const;
    int SampleFrameCount() const;
    int SampleRate() const;
    void SetSampleRate(int newRate);
    int LockBuffer(unsigned char **out);
    int UnlockBuffer();
    int Loops() const { return loopStart != 0; }        // ours

    int format;                 // 0x10
    int channels;               // 0x14: 1 or 2
    int sampleSize;             // 0x18
    int samples;                // 0x1C: of each channel
    int rate;                   // 0x20
    int loopStart;              // 0x24: 0 if it does not repeat
    int cached;                 // 0x28
    float volume;               // 0x2C
    float pan;                  // 0x30
    unsigned char *buffer;      // 0x34
    int size;                   // 0x38
    unsigned int spuAddress;    // 0x3C
    int unknown40;
    int unknown44;              // 0x44: set to 0 by Allocate, as 0x4C and 0x50
    int unknown48;
    int unknown4C;
    int unknown50;
    int unknown54;              // 0x54: set to 1 by Allocate
    VISoundDevice *device;      // 0x58
};

#endif

// VISoundDevice::Play. The classes are partial.

enum VISOUNDCLASS { VISOUNDCLASS_NONE };

class VIWave;
class VIXm;

class VISound {
public:
    enum TYPE { WAVE, XM };

    int Type() const;
    VIWave *AsWave();
    VIXm *AsXm();

    int unknown0[3];
    virtual ~VISound();             // vtable at 0x0C
    virtual float Volume() const;
    virtual void SetVolume(float volume);
    virtual float Pan() const;
    virtual void SetPan(float pan);
    virtual int IsLoaded() const;
};

class VIWave : public VISound {
public:
    int ChannelCount() const;

    int unknown10[4];
    int rate;                       // 0x20
    int unknown24[5];
    int size;                       // 0x38: of all channels
    int address;                    // 0x3C: in the memory of the sound processors

    int SecondAddress(int channel) const { if (channel == -1) return 0; return address + (size >> 1); }
};

class VIXm : public VISound {
public:
    int ChannelCount() const;

    int unknown10[2];
    int song;                       // 0x18
    int unknown1C[6];
    int samples;                    // 0x34
};

class VIPlayback {
public:
    int unknown0[4];
    unsigned long channels;         // 0x10
    int priority;                   // 0x18
    int sound;                      // 0x1C
    int handle;                     // 0x20
    int pitch;                      // 0x24
    float volume;                   // 0x28
    float pan;                      // 0x2C
    int started;                    // 0x30
    VISOUNDCLASS soundClass;        // 0x34

    float Level(float scale) const { return volume * scale; }
};

class VISoundDevice {
public:
    int Play(int sound, int priority, VISOUNDCLASS soundClass);
    unsigned long AllocateChannels(int count, int priority);
    int FirstChannel(unsigned long channels);
    int NextChannel(unsigned long channels, int channel);
    VIPlayback *NewPlayback();
    unsigned int Loudness(float a, float volume, VISOUNDCLASS c, float scale) const { return (unsigned int)(a * scale * ClassVolume(c, volume)); }
    float ClassVolume(VISOUNDCLASS soundClass, float volume) const { return classVolumes[soundClass] * volume; }
    unsigned int Level(VIPlayback *p, float volume, float scale) const { return (unsigned int)(p->volume * scale * ClassVolume(p->soundClass, volume)); }
    unsigned int Level(float a, float volume, float scale) const { return (unsigned int)(a * scale * volume); }
    int NewHandle(VIPlayback *&playback)
    {
        for (int i = 0; i < 46; i++) {
            if (!byHandle[i]) {
                int handle = i | (nextHandle++ << 8 & 0x7FFFFF00);
                playback = NewPlayback();
                byHandle[i] = playback;
                return handle;
            }
        }
        return -1;
    }

    int unknown0[646];
    VISound *sounds[128];           // 0x0A18
    int time;                       // 0x0C18
    VIPlayback *byHandle[46];       // 0x0C1C
    int unknownCD4[6];
    int nextHandle;                 // 0x0CEC
    int unknownCF0[28];
    float classVolumes[2];          // 0x0D60
    int stereo;                     // 0x0D68
};

extern int sIopFunctionData[];

void SetIopFunction(unsigned int function, int size);

int VISoundDevice::Play(int sound, int priority, VISOUNDCLASS soundClass)
{
    if (soundClass >= 2)
        return -1;
    if (sound == -1)
        return -1;
    VISound *source = sounds[sound];
    if (!source)
        return -1;
    if (!source->IsLoaded())
        return -2;
    int count;
    if (source->Type() == VISound::WAVE)
        count = source->AsWave()->ChannelCount();
    else
        count = source->AsXm()->ChannelCount();
    unsigned long channels = AllocateChannels(count, priority);
    if (!channels)
        return -1;

    VIPlayback *playback;
    int handle = -1;
    int i;
    for (i = 0; i < 46; i++) {
        if (!byHandle[i]) {
            handle = i | (nextHandle++ << 8 & 0x7FFFFF00);
            byHandle[i] = playback = NewPlayback();
            break;
        }
    }
    if (handle < 0)
        return -1;
    playback->priority = priority;
    playback->sound = sound;
    playback->handle = handle;
    playback->channels = channels;
    playback->started = time;
    playback->soundClass = soundClass;
    if (source->Type() == VISound::WAVE) {
        VIWave *wave = source->AsWave();
        int left = FirstChannel(channels);
        int right = NextChannel(channels, left);
        playback->pitch = 4096;
        playback->volume = 1.0f;
        playback->pan = wave->Pan();
        int pan = (int)(playback->pan * 16383.0f);
        sIopFunctionData[0] = left;
        sIopFunctionData[1] = wave->address;
        sIopFunctionData[2] = right;
        sIopFunctionData[3] = right != -1 ? wave->address + (wave->size >> 1) : 0;
        sIopFunctionData[4] = (int)(((long)wave->rate << 12) / 48000);
        float level = wave->Volume();
        sIopFunctionData[5] = (unsigned int)(playback->volume * 16383.0f * ClassVolume(soundClass, level));
        sIopFunctionData[6] = stereo ? pan : 0;
        SetIopFunction(2, 7);
    } else if (source->Type() == VISound::XM) {
        VIXm *xm = source->AsXm();
        playback->pitch = 4096;
        playback->volume = 1.0f;
        playback->pan = xm->Pan();
        int pan = (int)((playback->pan * 0.5f + 0.5f) * 255.0f);
        sIopFunctionData[0] = channels & 0xFFFFFF;
        sIopFunctionData[1] = channels >> 24;
        sIopFunctionData[2] = xm->song;
        sIopFunctionData[3] = xm->samples;
        sIopFunctionData[4] = playback->pitch;
        float level = xm->Volume();
        sIopFunctionData[5] = (unsigned int)(playback->volume * 255.0f * ClassVolume(soundClass, level));
        sIopFunctionData[6] = stereo ? pan : 0;
        SetIopFunction(8, 7);
    } else {
        return -1;
    }
    return handle;
}

// VISoundDevice: what plays, and the samples and the music on their way to the sound memory. The classes are partial.

extern "C" {
int printf(const char *format, ...);
char *strcpy(char *to, const char *from);
int strcmp(const char *a, const char *b);
void FlushCache(int operation);
int sceSifDmaStat(unsigned int id);
unsigned int sceSifSetDma(struct sceSifDmaData *data, int count);
}

struct sceSifDmaData {
    void *data;                 // 0x00
    void *address;              // 0x04
    int size;                   // 0x08
    int mode;                   // 0x0C
};

extern int sIopFunctionData[];
extern int sRecv[] __asm__("sRecv_011EDD00");

void SetIopFunction(unsigned int function, int size);
void FlushIopCommand(bool wait);

class VIWave;
class VIXm;

class VISound {
public:
    int Type() const;
    VIWave *AsWave();
    VIXm *AsXm();

    int unknown0[3];

    virtual ~VISound();
    virtual float Volume() const;
};

class VIWave : public VISound {
public:
    int SampleRate() const;

    int unknown10[6];
    int cached;                 // 0x28
    int unknown2C[2];
    void *data;                 // 0x34
    int spuSize;                // 0x38
    unsigned int spuAddress;    // 0x3C
};

class VIXm : public VISound {
public:
    int unknown10;
    unsigned int spuAddress;    // 0x14
    unsigned int xmAddress;     // 0x18
    int xmCached;               // 0x1C
    int samplesCached;          // 0x20
    void *data;                 // 0x24
    int size;                   // 0x28
    void *samples;              // 0x2C
    int samplesSize;            // 0x30
};

class VILNode {
public:
    VILNode();

    VILNode *next;
    VILNode *previous;
    void *owner;
};

class VILList {
public:
    VILList();
    void Init();
    void AddTail(VILNode *node);

    VILNode *nodes[3];
};

class VIPlayback : public VILNode {
public:
    unsigned long channels;     // 0x10
    int priority;               // 0x18
    int sound;                  // 0x1C: -1 for none
    int handle;                 // 0x20
    int pitch;                  // 0x24: 4096 is that of the sound
    float volume;               // 0x28
    float pan;                  // 0x2C
    int unknown30;
    int soundClass;             // 0x34
};

class VISoundDevice {
public:
    VISoundDevice();
    int Reset();
    int StreamBgm();
    int Stop(int handle);
    void SetPitch(int handle, int pitch);
    void SetVolume(int handle, float volume);
    void SetPan(int handle, float pan);
    int Flush();
    unsigned long AllocateChannels(int count, int priority);
    int IdleTransfer();
    VISound *Sound(int index);
    int StopAllBgm();
    int BgmBufferSize();
    int ChannelCount(unsigned long channels);
    int FirstChannel(unsigned long channels);
    int NextChannel(unsigned long channels, int channel);
    VIPlayback *Playback(int handle);
    VIPlayback *FirstPlayback();
    VIPlayback *NextPlayback(VIPlayback *playback);
    int FreeSpuMem(unsigned int address, int size);
    int BeginAdpcmTransfer(void **from, unsigned int address, int size, int *done);
    int BeginXmTransfer(void **from, unsigned int xm, unsigned int samples, int size, int *done);

    unsigned long channels;     // 0x0000: those in use
    VIPlayback playbacks[46];   // 0x0008
    VISound *sounds[128];       // 0x0A18
    int f0C18;
    VIPlayback *playing[46];    // 0x0C1C
    VILList used;               // 0x0CD4
    VILList free;               // 0x0CE0
    int spuStart;               // 0x0CEC
    VILList spuFree;            // 0x0CF0
    VILList spuUsed;            // 0x0CFC
    int unknown0D08;
    VILList xmFree;             // 0x0D0C
    VILList xmUsed;             // 0x0D18
    int unknown0D24;
    void *iopBuffer;            // 0x0D28
    int unknown0D2C[2];
    char *source;               // 0x0D34: what is on its way
    int remaining;              // 0x0D38
    int spuAddress;             // 0x0D3C: -1 for none
    int xmAddress;              // 0x0D40: -1 for none
    int xmStart;                // 0x0D44
    int xmSamples;              // 0x0D48
    int chunk;                  // 0x0D4C
    unsigned int dma;           // 0x0D50
    int idle;                   // 0x0D54
    int *done;                  // 0x0D58
    void *data;                 // 0x0D5C
    float classVolume[2];       // 0x0D60: 1 is the music's
    int outputMode;             // 0x0D68
    char bgmNames[2][256];      // 0x0D6C
    char bgmPlaying[256];       // 0x0F6C
    char bgmWanted[256];        // 0x106C
    int bgmFade;                // 0x116C: -1 out, 1 in
    float bgmLevel;             // 0x1170
    float bgmVolume;            // 0x1174
    int bgmBuffer;              // 0x1178
};

VISoundDevice::VISoundDevice()
{
    int i;
    for (i = 0; i < 128; i++)
        sounds[i] = 0;
    for (i = 0; i < 46; i++)
        playing[i] = 0;
    free.Init();
    for (i = 0; i < 46; i++)
        free.AddTail(&playbacks[i]);
    channels = 0;
    f0C18 = 0;
    remaining = 0;
    dma = 0;
    chunk = 0;
    idle = 1;
    spuStart = 0x16062;
    bgmBuffer = 0;
    bgmPlaying[0] = 0;
    data = 0;
}

int VISoundDevice::Reset()
{
    int i;
    printf("qaw!\n");
    if (data) {
        delete data;
        data = 0;
    }
    printf("qaw!1\n");
    VIPlayback *playback = FirstPlayback();
    while (playback) {
        VIPlayback *next = NextPlayback(playback);
        if (Sound(playback->sound)->Type() == 1)
            Stop(playback->handle);
        playback = next;
    }
    printf("qaw!2\n");
    StopAllBgm();
    printf("qaw!3\n");
    for (i = 0; i < 128; i++)
        delete sounds[i];
    printf("qaw!4\n");
    if (bgmBuffer) {
        FreeSpuMem(bgmBuffer, BgmBufferSize() * 2);
        bgmBuffer = 0;
    }
    printf("qaw!5\n");
    printf("qaw!6\n");
    used.Init();
    free.Init();
    for (i = 0; i < 128; i++)
        sounds[i] = 0;
    for (i = 0; i < 46; i++)
        playing[i] = 0;
    for (i = 0; i < 46; i++)
        free.AddTail(&playbacks[i]);
    printf("qaw!7\n");
    channels = 0;
    f0C18 = 0;
    remaining = 0;
    dma = 0;
    chunk = 0;
    idle = 1;
    outputMode = 1;
    bgmBuffer = 0;
    bgmNames[0][0] = 0;
    bgmNames[1][0] = 0;
    bgmPlaying[0] = 0;
    bgmWanted[0] = 0;
    bgmVolume = 1.0f;
    bgmFade = 0;
    bgmLevel = 0.0f;
    printf("qaw!8\n");
    for (i = 0; i < 2; i++)
        classVolume[i] = 1.0f;
    printf("qaw!9\n");
    return 0;
}

int VISoundDevice::StreamBgm()
{
    if (bgmPlaying[0] && bgmFade) {
        switch (bgmFade) {
        case -1:
            bgmLevel -= 0.05f;
            if (bgmLevel <= 0.0f) {
                bgmFade = 0;
                bgmLevel = 0.0f;
                sIopFunctionData[0] = 0;
                SetIopFunction(14, 1);
                bgmPlaying[0] = 0;
                return 0;
            }
            break;
        case 1:
            bgmLevel += 0.05f;
            if (bgmLevel >= 1.0f) {
                bgmLevel = 1.0f;
                bgmFade = 0;
            }
            break;
        }
    }
    bgmWanted[0] = 0;
    if (bgmNames[0][0])
        strcpy(bgmWanted, bgmNames[0]);
    else if (bgmNames[1][0])
        strcpy(bgmWanted, bgmNames[1]);
    if (strcmp(bgmWanted, bgmPlaying)) {
        if (bgmPlaying[0]) {
            bgmFade = -1;
        } else {
            strcpy(bgmPlaying, bgmWanted);
            strcpy((char *)sIopFunctionData, bgmPlaying);
            sIopFunctionData[8] = bgmBuffer;
            SetIopFunction(13, 9);
            FlushIopCommand(false);
            bgmFade = 0;
            bgmLevel = 1.0f;
        }
    }
    float volume = bgmVolume * 16383.0f;
    float level = classVolume[1] * bgmLevel;
    sIopFunctionData[0] = (int)(volume * level);
    SetIopFunction(15, 1);
    return 0;
}

void VISoundDevice::SetPitch(int handle, int pitch)
{
    VIPlayback *playback = Playback(handle);
    if (!playback)
        return;
    playback->pitch = pitch;
    VISound *sound = 0;
    if (playback->sound != -1)
        sound = sounds[playback->sound];
    if (!sound)
        return;
    if (sound->Type() == 0) {
        VIWave *wave = sound->AsWave();
        int rate = (wave->SampleRate() << 12) / 48000 * playback->pitch / 4096;
        sIopFunctionData[0] = FirstChannel(playback->channels);
        sIopFunctionData[1] = NextChannel(playback->channels, sIopFunctionData[0]);
        sIopFunctionData[2] = rate;
        SetIopFunction(5, 3);
    }
    if (sound->Type() == 1) {
        VIXm *xm = sound->AsXm();
        sIopFunctionData[0] = playback->channels & 0xffffff;
        sIopFunctionData[1] = playback->channels >> 24;
        sIopFunctionData[2] = pitch;
        SetIopFunction(11, 3);
    }
}

void VISoundDevice::SetVolume(int handle, float volume)
{
    VIPlayback *playback = Playback(handle);
    volume = volume > 0.0f ? volume : 0.0f;
    volume = volume < 1.0f ? volume : 1.0f;
    if (!playback)
        return;
    playback->volume = volume;
    VISound *sound = 0;
    if (playback->sound != -1)
        sound = sounds[playback->sound];
    if (!sound)
        return;
    if (sound->Type() == 0) {
        VIWave *wave = sound->AsWave();
        float level = wave->Volume() * volume * classVolume[playback->soundClass];
        int pan = (int)(playback->pan * 16383.0f);
        sIopFunctionData[0] = FirstChannel(playback->channels);
        sIopFunctionData[1] = NextChannel(playback->channels, sIopFunctionData[0]);
        sIopFunctionData[2] = (unsigned int)(level * 16383.0f);
        sIopFunctionData[3] = outputMode ? pan : 0;
        SetIopFunction(6, 4);
    }
    if (sound->Type() == 1) {
        VIXm *xm = sound->AsXm();
        float level = xm->Volume() * volume * classVolume[playback->soundClass];
        int pan = (int)((playback->pan * 0.5f + 0.5f) * 255.0f);
        sIopFunctionData[0] = playback->channels & 0xffffff;
        sIopFunctionData[1] = playback->channels >> 24;
        sIopFunctionData[2] = (unsigned int)(level * 255.0f);
        sIopFunctionData[3] = outputMode ? pan : 0;
        SetIopFunction(10, 4);
    }
}

void VISoundDevice::SetPan(int handle, float pan)
{
    VIPlayback *playback = Playback(handle);
    pan = pan > -1.0f ? pan : -1.0f;
    pan = pan < 1.0f ? pan : 1.0f;
    if (!playback)
        return;
    playback->pan = pan;
    VISound *sound = 0;
    if (playback->sound != -1)
        sound = sounds[playback->sound];
    if (!sound)
        return;
    if (sound->Type() == 0) {
        VIWave *wave = sound->AsWave();
        float level = wave->Volume() * playback->volume * classVolume[playback->soundClass];
        int place = (int)(playback->pan * 16383.0f);
        sIopFunctionData[0] = FirstChannel(playback->channels);
        sIopFunctionData[1] = NextChannel(playback->channels, sIopFunctionData[0]);
        sIopFunctionData[2] = (unsigned int)(level * 16383.0f);
        sIopFunctionData[3] = outputMode ? place : 0;
        SetIopFunction(6, 4);
    }
    if (sound->Type() == 1) {
        VIXm *xm = sound->AsXm();
        float level = xm->Volume() * playback->volume * classVolume[playback->soundClass];
        int place = (int)((playback->pan * 0.5f + 0.5f) * 255.0f);
        sIopFunctionData[0] = playback->channels & 0xffffff;
        sIopFunctionData[1] = playback->channels >> 24;
        sIopFunctionData[2] = (unsigned int)(level * 255.0f);
        sIopFunctionData[3] = outputMode ? place : 0;
        SetIopFunction(10, 4);
    }
}

int VISoundDevice::Flush()
{
    int complete = 0;
    do {
        if (!idle) {
            IdleTransfer();
            SetIopFunction(3, 0);
            FlushIopCommand(false);
        } else {
            complete = 1;
            for (int i = 0; i < 128; i++) {
                VISound *sound = sounds[i];
                if (sound) {
                    switch (sound->Type()) {
                    case 0:
                        if (!sound->AsWave()->cached) {
                            VIWave *wave = sound->AsWave();
                            complete = 0;
                            BeginAdpcmTransfer(&wave->data, wave->spuAddress, wave->spuSize, &wave->cached);
                        }
                        break;
                    case 1:
                        if (!sound->AsXm()->samplesCached) {
                            VIXm *xm = sound->AsXm();
                            complete = 0;
                            BeginAdpcmTransfer(&xm->samples, xm->spuAddress, xm->samplesSize, &xm->samplesCached);
                        } else if (!sound->AsXm()->xmCached) {
                            VIXm *xm = sound->AsXm();
                            complete = 0;
                            BeginXmTransfer(&xm->data, xm->xmAddress, xm->spuAddress, xm->size, &xm->xmCached);
                        }
                        break;
                    }
                }
                if (!complete)
                    break;
            }
        }
    } while (!complete);
    return 0;
}

// Stops what matters less if there are not enough. 0 for none.
unsigned long VISoundDevice::AllocateChannels(int count, int priority)
{
    unsigned long taken = 0;
    int unused = 46 - ChannelCount(channels);
    VIPlayback *playback;
    VIPlayback *next;
    if (unused < count) {
        int left = count - unused;
        for (playback = FirstPlayback(); playback; playback = NextPlayback(playback)) {
            if (playback->priority <= priority) {
                left -= ChannelCount(playback->channels);
                if (left <= 0)
                    break;
            }
        }
        if (left > 0)
            return 0;
    }
    if (unused < count) {
        int left = count - unused;
        for (playback = FirstPlayback(); playback; playback = next) {
            next = NextPlayback(playback);
            if (playback->priority <= priority) {
                left -= ChannelCount(playback->channels);
                Stop(playback->handle);
                if (left <= 0)
                    break;
            }
        }
    }
    int found = 0;
    for (int i = 0; i < 46; i++) {
        unsigned long channel = 1UL << i;
        if (!(channels & channel)) {
            taken |= channel;
            if (++found == count)
                break;
        }
    }
    channels |= taken;
    return taken;
}

int VISoundDevice::IdleTransfer()
{
    if (dma) {
        if (sceSifDmaStat(dma) >= 0)
            return 0;
        dma = 0;
        if (spuAddress != -1) {
            sIopFunctionData[0] = chunk;
            sIopFunctionData[1] = spuAddress;
            spuAddress += chunk;
            SetIopFunction(1, 2);
        }
        if (!remaining) {
            idle = 1;
            if (data) {
                delete data;
                data = 0;
            }
            if (xmAddress != -1) {
                sIopFunctionData[0] = xmStart;
                sIopFunctionData[1] = xmSamples;
                SetIopFunction(7, 2);
            }
            if (done)
                *done = 1;
        }
        return 0;
    }
    if (remaining > 0) {
        if (sRecv[1] == 1)
            return 0;
        int size;
        if (remaining > 0xFFFF) {
            size = 0x10000;
        } else {
            size = remaining + 63;
            size &= ~63;
        }
        FlushCache(0);
        sceSifDmaData transfer;
        transfer.data = source;
        transfer.address = spuAddress == -1 ? (void *)xmAddress : iopBuffer;
        transfer.size = size;
        transfer.mode = 0;
        FlushCache(0);
        dma = sceSifSetDma(&transfer, 1);
        if (!dma) {
            printf("Sample data transfer failed..\n");
            return -1;
        }
        chunk = size;
        remaining -= size;
        source += size;
        if (spuAddress == -1)
            xmAddress += size;
    }
    if (remaining < 0)
        remaining = 0;
    return 0;
}

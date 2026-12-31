// VISoundDevice: plays the sounds that are loaded, each on its own channels, and streams the background music.
#ifndef VISOUNDDEVICE_H
#define VISOUNDDEVICE_H

#include "vilist.h"
#include "vidictionary.h"

class VIWave;
class VIXm;

enum VISOUNDCLASS { VISOUNDCLASS_EFFECT, VISOUNDCLASS_MUSIC };

class VISound : public VIResource {
public:
    enum TYPE { WAVE, XM };

    int Type() const;
    VIWave *AsWave();
    VIXm *AsXm();

    int type;                   // 0x08: TYPE

    virtual ~VISound() = 0;     // the table is at 0x0C
    virtual float Volume() const = 0;
    virtual void SetVolume(float volume) = 0;
    virtual float Pan() const = 0;
    virtual void SetPan(float pan) = 0;
    virtual int IsCached() = 0;
};

// a sound that is playing
class VIPlayback : public VILNode {
public:
    unsigned long channels;     // 0x10
    int priority;               // 0x18
    int sound;                  // 0x1C
    int handle;                 // 0x20
    int pitch;                  // 0x24: 0x1000 as it was recorded
    float volume;               // 0x28
    float pan;                  // 0x2C
    int started;                // 0x30
    VISOUNDCLASS soundClass;    // 0x34
};

struct VIMemoryBlock : public VILNode {
    unsigned int address;       // 0x10
    int size;                   // 0x14
};

class VISoundDevice {
public:
    VISoundDevice();
    ~VISoundDevice();
    int Init();
    int Close();
    int Reset();
    int Process();
    int CreateDevice();
    int ReleaseDevice();
    int Flush();
    int DebugResources();
    void SetOutputMode(int mode);

    int CreateSound(VISound::TYPE type, int hold);
    VISound *Sound(int index);
    int ShareSound(int index);
    int ReleaseSound(int index, VIDictionary &dictionary);

    int Play(int sound, int priority, VISOUNDCLASS soundClass);     // returns a handle
    int Stop(int handle);
    int IsPlaying(int handle);
    int Pitch(int handle);
    void SetPitch(int handle, int pitch);
    float Volume(int handle);
    void SetVolume(int handle, float volume);
    float Pan(int handle);
    void SetPan(int handle, float pan);
    void SetSoundClassVolume(VISOUNDCLASS soundClass, float volume);

    int PlayBgm(int stream, const char *name);
    void StopBgm(int stream);
    void StopAllBgm();
    int StreamBgm();
    int IsBgmPlaying(int stream);
    void SetBgmVolume(int stream, float volume);
    void EnableBgmFading(int enable);
    int BgmBufferSize();
    static void SetBgmVersion(int version);
    static int BgmVersion();

    unsigned long AllocateChannels(int count, int priority);
    void DeallocateChannels(unsigned long mask);
    int ChannelCount(unsigned long mask);
    void StopChannels(unsigned long mask);
    int FirstChannel(unsigned long mask);
    int NextChannel(unsigned long mask, int channel);
    VIPlayback *NewPlayback();
    void DeletePlayback(VIPlayback *playback);
    VIPlayback *Playback(int handle);
    VIPlayback *FirstPlayback();
    VIPlayback *NextPlayback(VIPlayback *playback);

    int InitSpuMem();
    void CloseSpuMem();
    unsigned int AllocSpuMem(int size);
    void FreeSpuMem(unsigned int address, int size);
    void MergeFreeSpuMem();
    int InitXmMem(unsigned int address, int size);
    void CloseXmMem();
    unsigned int AllocXmMem(int size);
    void FreeXmMem(unsigned int address, int size);
    void MergeFreeXmMem();
    int BeginAdpcmTransfer(void **from, unsigned int address, int size, int *done);
    int BeginXmTransfer(void **from, unsigned int xm, unsigned int samples, int size, int *done);
    int IdleTransfer();

    static int sBgmVersion;

    unsigned long usedChannels; // 0x0000
    VIPlayback playbacks[46];   // 0x0008
    VISound *sounds[128];       // 0x0A18
    int time;                   // 0x0C18
    VIPlayback *byHandle[46];   // 0x0C1C
    VILList active;             // 0x0CD4: playbacks
    VILList free;               // 0x0CE0
    int nextHandle;             // 0x0CEC
    VILList spuFree;            // 0x0CF0: of the memory of the sound processor
    VILList spuUnused;          // 0x0CFC: blocks that describe nothing
    VIMemoryBlock *spuBlocks;   // 0x0D08
    VILList xmFree;             // 0x0D0C: of the memory for modules
    VILList xmUnused;           // 0x0D18
    VIMemoryBlock *xmBlocks;    // 0x0D24
    void *iopBuffer;            // 0x0D28
    int unknownD2C[2];
    char *source;               // 0x0D34: the transfer that goes on
    int remaining;              // 0x0D38
    int spuAddress;             // 0x0D3C: -1 for a module
    int xmAddress;              // 0x0D40: -1 for a wave
    int xmStart;                // 0x0D44
    int xmSamples;              // 0x0D48
    int chunk;                  // 0x0D4C
    unsigned int dma;           // 0x0D50
    int idle;                   // 0x0D54
    int *done;                  // 0x0D58
    void *data;                 // 0x0D5C
    float classVolumes[2];      // 0x0D60: by VISOUNDCLASS
    int outputMode;             // 0x0D68
    char bgmNames[2][256];      // 0x0D6C
    char bgmPlaying[256];       // 0x0F6C
    char bgmWanted[256];        // 0x106C
    int bgmFade;                // 0x116C
    float bgmLevel;             // 0x1170
    float bgmVolume;            // 0x1174
    int bgmBuffer;              // 0x1178
};

#endif

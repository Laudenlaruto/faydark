// Small members of srs/VISoundDevice*. The class is partial: only the members these functions touch are placed.
#include "vilist.h"

extern "C" char *strcpy(char *, const char *);
void SetIopFunction(unsigned int function, int arg);
extern int sIopFunctionData[];

class VIPlayback : public VILNode {
public:
    int unknown10[4];
    int handle;             // 0x20
    int pitch;              // 0x24
    float volume;           // 0x28
    float pan;              // 0x2C
};

struct VISoundData {
    int unknown0;
    int refCount;           // 0x04
};

class VISoundDevice {
public:
    static int sBgmVersion[];           // unsized: not in small data in retail
    static void SetBgmVersion(int version);
    static int BgmVersion();

    int Process();
    void SetBgmVolume(int a0, float a1);
    void EnableBgmFading(int a0);
    int CreateDevice();
    int ReleaseDevice();
    int Close();
    void Reset();
    VISoundData *Sound(int i);
    int ShareSound(int i);
    int PlayBgm(int stream, const char *name);
    void StopAllBgm();
    int IsBgmPlaying(int stream);
    int BgmBufferSize();
    VIPlayback *Playback(int handle);
    int IsPlaying(int handle);
    int Pitch(int handle);
    float Volume(int handle);
    float Pan(int handle);
    void DeallocateChannels(unsigned long mask);
    int ChannelCount(unsigned long mask);
    int FirstChannel(unsigned long mask);
    int NextChannel(unsigned long mask, int channel);
    VIPlayback *NewPlayback();
    void DeletePlayback(VIPlayback *p);
    VIPlayback *FirstPlayback();
    VIPlayback *NextPlayback(VIPlayback *p);
    void CloseSpuMem();
    void CloseXmMem();
    int BeginAdpcmTransfer(void **buffer, unsigned int size, int flags, int *status);
    int BeginXmTransfer(void **buffer, unsigned int size, unsigned int total, int flags, int *status);

    unsigned long channels;             // 0x0000
    char pad8[0xA18 - 0x8];
    VISoundData *sounds[129];           // 0x0A18
    VIPlayback *playbacks[46];          // 0x0C1C
    VILList active;                     // 0x0CD4
    VILList free;                       // 0x0CE0
    int unknownCEC;
    VILList spuFree;                    // 0x0CF0
    VILList spuUsed;                    // 0x0CFC
    char *spuBlocks;                    // 0x0D08
    VILList xmFree;                     // 0x0D0C
    VILList xmUsed;                     // 0x0D18
    char *xmBlocks;                     // 0x0D24
    char padD28[0xD34 - 0xD28];
    unsigned int transferSource;        // 0x0D34
    int transferD38;
    unsigned int transferD3C;
    int transferD40;
    unsigned int transferD44;
    unsigned int transferD48;
    int unknownD4C;
    int unknownD50;
    int transferD54;
    int *transferStatus;                // 0x0D58
    void *transferD5C;
    char padD60[0xD6C - 0xD60];
    char bgm[3][256];                   // 0x0D6C
    char pad106C[0x1174 - 0x106C];
    float f1174;
};

int VISoundDevice::Process()
{
    return 0;
}

void VISoundDevice::SetBgmVolume(int a0, float a1)
{
    f1174 = a1;
}

void VISoundDevice::EnableBgmFading(int a0)
{
}

int VISoundDevice::CreateDevice()
{
    return 0;
}

int VISoundDevice::ReleaseDevice()
{
    return 0;
}

void VISoundDevice::SetBgmVersion(int version)
{
    sBgmVersion[0] = version;
}

int VISoundDevice::BgmVersion()
{
    return sBgmVersion[0];
}

int VISoundDevice::Close()
{
    Reset();
    return 0;
}

VISoundData *VISoundDevice::Sound(int i)
{
    if (i == -1)
        return 0;
    return sounds[i];
}

int VISoundDevice::ShareSound(int i)
{
    VISoundData *s = sounds[i];
    if (!s)
        return -1;
    s->refCount++;
    return 0;
}

int VISoundDevice::PlayBgm(int stream, const char *name)
{
    strcpy(bgm[stream], name);
    return 0;
}

void VISoundDevice::StopAllBgm()
{
    bgm[0][0] = 0;
    bgm[1][0] = 0;
    if (bgm[2][0]) {
        sIopFunctionData[0] = 0;
        SetIopFunction(14, 1);
        bgm[2][0] = 0;
    }
}

int VISoundDevice::IsBgmPlaying(int stream)
{
    return bgm[2][0] != 0;
}

int VISoundDevice::BgmBufferSize()
{
    int size = 0x4000;
    if (sBgmVersion[0]) {
        if (sBgmVersion[0] == 1)
            size = 0x10000;
    }
    return size * 2;
}

int VISoundDevice::IsPlaying(int handle)
{
    return Playback(handle) != 0;
}

int VISoundDevice::Pitch(int handle)
{
    VIPlayback *p = Playback(handle);
    if (!p)
        return 0x1000;
    return p->pitch;
}

float VISoundDevice::Volume(int handle)
{
    VIPlayback *p = Playback(handle);
    return p ? p->volume : 0.0f;
}

float VISoundDevice::Pan(int handle)
{
    VIPlayback *p = Playback(handle);
    return p ? p->pan : 0.0f;
}

void VISoundDevice::DeallocateChannels(unsigned long mask)
{
    channels &= ~mask;
}

int VISoundDevice::ChannelCount(unsigned long mask)
{
    int count = 0;
    for (int i = 0; i < 46; i++)
        count += (mask >> i) & 1;
    return count;
}

int VISoundDevice::FirstChannel(unsigned long mask)
{
    for (int i = 0; i < 46; i++)
        if ((mask >> i) & 1)
            return i;
    return -1;
}

int VISoundDevice::NextChannel(unsigned long mask, int channel)
{
    for (int i = channel + 1; i < 46; i++)
        if ((mask >> i) & 1)
            return i;
    return -1;
}

#ifdef NONMATCHING
// Retail calls VILList::AddTail and VILNode::Remove out of line here; vilist.h inlines them.
VIPlayback *VISoundDevice::NewPlayback()
{
    VILNode *n = free.RemHead();
    if (n)
        active.AddTail(n);
    return (VIPlayback *)n;
}

void VISoundDevice::DeletePlayback(VIPlayback *p)
{
    p->Remove();
    free.AddTail(p);
}
#endif

VIPlayback *VISoundDevice::Playback(int handle)
{
    VIPlayback *p = playbacks[(handle & 0xFF) % 46];
    if (p && p->handle == handle)
        return p;
    return 0;
}

VIPlayback *VISoundDevice::FirstPlayback()
{
    VILNode *n = active.head;
    return n->next ? (VIPlayback *)n : 0;
}

VIPlayback *VISoundDevice::NextPlayback(VIPlayback *p)
{
    VILNode *n = p->next;
    return n->next ? (VIPlayback *)n : 0;
}

void VISoundDevice::CloseSpuMem()
{
    if (spuBlocks)
        delete[] spuBlocks;
    spuFree.Init();
    spuUsed.Init();
}

void VISoundDevice::CloseXmMem()
{
    if (xmBlocks)
        delete[] xmBlocks;
    xmBlocks = 0;
    xmFree.Init();
    xmUsed.Init();
}

// Hands *buffer over to the device, which transfers it to sound memory.
int VISoundDevice::BeginAdpcmTransfer(void **buffer, unsigned int size, int flags, int *status)
{
    void *source = *buffer;
    transferD38 = flags;
    transferD3C = size;
    transferD40 = -1;
    transferStatus = status;
    transferSource = (unsigned int)source;
    transferD54 = 0;
    transferD5C = source;
    *buffer = 0;
    return 0;
}

int VISoundDevice::BeginXmTransfer(void **buffer, unsigned int size, unsigned int total, int flags, int *status)
{
    void *source = *buffer;
    transferD5C = 0;
    transferD40 = size;
    transferD54 = 0;
    transferSource = (unsigned int)source;
    transferD3C = -1;
    transferD44 = size;
    transferD48 = total;
    transferStatus = status;
    transferD38 = flags;
    return 0;
}

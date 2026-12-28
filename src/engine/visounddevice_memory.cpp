// srs/VISoundDevice: its sounds, the memory of the sound processors, and the calls that go there. The class is partial.

extern "C" {
int printf(const char *format, ...);
int sceSifCheckStatRpc(void *client);
int sceSifCallRpc(void *client, int number, int mode, void *send, int sendSize, void *receive, int receiveSize, void (*end)(void *), void *endParam);
}
void *operator new(unsigned int size) throw();
void *operator new[](unsigned int size) throw();

class VILNode {
public:
    VILNode();
    void Remove();
    void InsertAfter(VILNode *node);

    VILNode *next, *previous;
    int unknown8[2];
};

class VILList {
public:
    void Init();
    void AddTail(VILNode *node);
    VILNode *RemHead();

    VILNode *head, *tail, *last;
};

// A free piece of the memory of a sound processor.
struct VIMemoryBlock : public VILNode {
    unsigned int address;       // 0x10
    int size;                   // 0x14
};

class VISound {
public:
    enum TYPE { WAVE, XM };

    int Type() const;

    int f0;
    int users;                  // 0x04
    int f8;
    virtual ~VISound();         // vtable at 0x0C
};

class VIWave : public VISound {
public:
    VIWave();

    int unknown10[9];
    int data;                   // 0x34
    int dataSize;               // 0x38
    int unknown3C[8];
};

class VIXm : public VISound {
public:
    VIXm();

    int unknown10[5];
    int song;                   // 0x24
    int songSize;               // 0x28
    int samples;                // 0x2C
    int samplesSize;            // 0x30
    int unknown34[3];
};

struct VIPlayback : public VILNode {
    unsigned long channels;     // 0x10
    int f18;
    int sound;                  // 0x1C: -1 for none
    int id;                     // 0x20
    int unknown24[5];
};

class VISoundDevice {
public:
    int Init();
    int CreateSound(VISound::TYPE type, int hold);
    void Stop(int id);
    int InitSpuMem();
    unsigned int AllocSpuMem(int size);
    void FreeSpuMem(unsigned int address, int size);
    void MergeFreeSpuMem();
    int InitXmMem(unsigned int address, int size);
    unsigned int AllocXmMem(int size);
    void FreeXmMem(unsigned int address, int size);
    void MergeFreeXmMem();
    int DebugResources();
    VIPlayback *Playback(int id);
    void StopChannels(unsigned long channels);
    void DeallocateChannels(unsigned long channels);
    void DeletePlayback(VIPlayback *playback);

    static int sBgmVersion;

    unsigned long usedChannels;     // 0x0000
    VIPlayback playbacks[46];       // 0x0008
    VISound *sounds[128];           // 0x0A18
    int fC18;
    VIPlayback *byID[46];           // 0x0C1C
    VILList active;                 // 0x0CD4
    VILList free;                   // 0x0CE0
    int fCEC;
    VILList spuFree;                // 0x0CF0
    VILList spuUnused;              // 0x0CFC
    VIMemoryBlock *spuBlocks;       // 0x0D08
    VILList xmFree;                 // 0x0D0C
    VILList xmUnused;               // 0x0D18
    VIMemoryBlock *xmBlocks;        // 0x0D24
    int unknownD28[4];
    int fD38;
    int unknownD3C[4];
    int fD4C;
    int fD50;
    int fD54;
    int fD58;
    int fD5C;
    float volumes[2];               // 0x0D60
    int outputMode;                 // 0x0D68
    char names[4][256];             // 0x0D6C
    int f116C;
    int f1170;
    float f1174;
    int f1178;
};

struct IopFunctions {
    int count;                  // 0x00
    int data[127];              // 0x04: for each its number, the size of its data, and the data
};
extern IopFunctions sSend __asm__("sSend_011EDB00");
extern int sRecv[] __asm__("sRecv_011EDD00");
extern char sSifClient[] __asm__("sSifClient_011EE108");
extern int sIopFunctionData[];
extern int sFunctionIndex;
void SetIopFunction(unsigned int function, int size);

inline int RoundUp64(int size)
{
    return (size + 63) / 64 * 64;
}

int VISoundDevice::Init()
{
    active.Init();
    free.Init();
    int i;
    for (i = 0; i < 128; i++)
        sounds[i] = 0;
    for (i = 0; i < 46; i++)
        byID[i] = 0;
    for (i = 0; i < 46; i++)
        free.AddTail(&playbacks[i]);
    usedChannels = 0;
    fC18 = 0;
    fCEC = 0x16062;
    fD38 = 0;
    fD50 = 0;
    fD4C = 0;
    fD54 = 1;
    f1178 = 0;
    names[0][0] = 0;
    names[1][0] = 0;
    names[2][0] = 0;
    names[3][0] = 0;
    f1174 = 1.0f;
    f116C = 0;
    f1170 = 0;
    outputMode = 1;
    for (i = 0; i < 2; i++)
        volumes[i] = 1.0f;
    fD5C = 0;
    return 0;
}

int VISoundDevice::CreateSound(VISound::TYPE type, int hold)
{
    VISound *sound;
    switch (type) {
    case VISound::WAVE:
        sound = new VIWave;
        break;
    case VISound::XM:
        sound = new VIXm;
        break;
    default:
        return -1;
    }
    if (!sound)
        return -1;
    int i;
    for (i = 0; i < 128; i++) {
        if (!sounds[i]) {
            sounds[i] = sound;
            break;
        }
    }
    if (i == 128) {
        delete sound;
        return -1;
    }
    if (hold)
        sound->users++;
    return i;
}

void VISoundDevice::Stop(int id)
{
    VIPlayback *playback = Playback(id);
    if (playback) {
        VISound *sound = 0;
        if (playback->sound != -1)
            sound = sounds[playback->sound];
        if (sound && sound->Type() != VISound::WAVE) {
            if (sound->Type() == VISound::XM) {
                sIopFunctionData[0] = playback->channels & 0xFFFFFF;
                sIopFunctionData[1] = playback->channels >> 24;
                SetIopFunction(9, 2);
            }
        }
        StopChannels(playback->channels);
        DeallocateChannels(playback->channels);
        byID[(playback->id & 0xFF) % 46] = 0;
        DeletePlayback(playback);
    }
}

int VISoundDevice::InitSpuMem()
{
    spuBlocks = new VIMemoryBlock[128];
    for (int i = 0; i < 128; i++)
        spuUnused.AddTail(&spuBlocks[i]);
    VIMemoryBlock *block = (VIMemoryBlock *)spuUnused.RemHead();
    block->address = 0x5040;
    block->size = 0x1F9FC0;
    spuFree.AddTail(block);
    return 0;
}

// 0 if there is no piece that is large enough.
unsigned int VISoundDevice::AllocXmMem(int size)
{
    int wanted = RoundUp64(size);
    if (sBgmVersion == 1 && wanted < 0xC000)
        wanted = 0xC000;
    printf("Allocating %d bytes for XM\n", size);
    for (VIMemoryBlock *block = (VIMemoryBlock *)xmFree.head; block->next; block = (VIMemoryBlock *)block->next) {
        if (block->size >= wanted) {
            unsigned int address = block->address;
            block->size -= wanted;
            block->address += wanted;
            if (block->size == 0) {
                block->Remove();
                xmUnused.AddTail(block);
            }
            int total = 0;
            for (VIMemoryBlock *left = (VIMemoryBlock *)xmFree.head; left->next; left = (VIMemoryBlock *)left->next)
                total += left->size;
            printf("Total remaining: %d\n", total);
            return address;
        }
    }
    printf("AllocXmMem() FAILED\n");
    return 0;
}

int VISoundDevice::DebugResources()
{
    int total = 0;
    int waves = 0;
    int xms = 0;
    for (int i = 0; i < 128; i++) {
        if (sounds[i]) {
            int type = sounds[i]->Type();
            if (type == VISound::WAVE) {
                VIWave *wave = (VIWave *)sounds[i];
                waves++;
                if (wave->data)
                    total += wave->dataSize + sizeof(VIWave);
                else
                    total += sizeof(VIWave);
            } else {
                VIXm *xm = (VIXm *)sounds[i];
                xms++;
                total += (xm->song ? xm->songSize + sizeof(VIXm) : sizeof(VIXm)) + (xm->samples ? xm->samplesSize : 0);
            }
        }
    }
    printf("Sound Device Memory Usage\n");
    printf("---------------------------------------------\n");
    printf("Waves             : %d\n", waves);
    printf("XMs               : %d\n", xms);
    printf("Total Mem         : %d Bytes\n", total);
    printf("Sound Device Ovhd : %d Bytes\n", 6016);
    printf("---------------------------------------------\n");
    return 0;
}

unsigned int VISoundDevice::AllocSpuMem(int size)
{
    int wanted = RoundUp64(size);
    for (VIMemoryBlock *block = (VIMemoryBlock *)spuFree.head; block->next; block = (VIMemoryBlock *)block->next) {
        if (block->size >= wanted) {
            unsigned int address = block->address;
            block->size -= wanted;
            block->address += wanted;
            if (block->size == 0) {
                block->Remove();
                spuUnused.AddTail(block);
            }
            return address;
        }
    }
    printf("AllocSpuMem( %d ) request failed.\n", size);
    return 0;
}

// The free pieces are in the order of their addresses.
void VISoundDevice::FreeSpuMem(unsigned int address, int size)
{
    int rounded = RoundUp64(size);
    VIMemoryBlock *block = (VIMemoryBlock *)spuUnused.RemHead();
    block->address = address;
    block->size = rounded;
    int placed = 0;
    for (VIMemoryBlock *other = (VIMemoryBlock *)spuFree.head; other->next; other = (VIMemoryBlock *)other->next) {
        if (block->address < other->address) {
            block->InsertAfter(other->previous);
            placed = 1;
            break;
        }
    }
    if (!placed)
        spuFree.AddTail(block);
    MergeFreeSpuMem();
}

void VISoundDevice::MergeFreeSpuMem()
{
    VIMemoryBlock *block = (VIMemoryBlock *)spuFree.head;
    while (block->next) {
        VIMemoryBlock *next = (VIMemoryBlock *)block->next;
        if (next->next && block->address + block->size == next->address) {
            next->address = block->address;
            next->size += block->size;
            block->Remove();
            spuUnused.AddTail(block);
        }
        block = next;
    }
}

#ifdef NONMATCHING
// 44/63: the two rounded numbers are in other registers.
int VISoundDevice::InitXmMem(unsigned int address, int size)
{
    size = RoundUp64(size - 128);
    address = (address + 63) / 64 * 64;
    xmBlocks = new VIMemoryBlock[128];
    for (int i = 0; i < 128; i++)
        xmUnused.AddTail(&xmBlocks[i]);
    VIMemoryBlock *block = (VIMemoryBlock *)xmUnused.RemHead();
    block->address = address;
    block->size = size;
    xmFree.AddTail(block);
    return 0;
}
#endif

void VISoundDevice::FreeXmMem(unsigned int address, int size)
{
    int rounded = RoundUp64(size);
    if (sBgmVersion == 1 && rounded < 0xC000)
        rounded = 0xC000;
    VIMemoryBlock *block = (VIMemoryBlock *)xmUnused.RemHead();
    block->address = address;
    block->size = rounded;
    int placed = 0;
    for (VIMemoryBlock *other = (VIMemoryBlock *)xmFree.head; other->next; other = (VIMemoryBlock *)other->next) {
        if (block->address < other->address) {
            block->InsertAfter(other->previous);
            placed = 1;
            break;
        }
    }
    if (!placed)
        xmFree.AddTail(block);
    MergeFreeXmMem();
}

void VISoundDevice::MergeFreeXmMem()
{
    VIMemoryBlock *block = (VIMemoryBlock *)xmFree.head;
    while (block->next) {
        VIMemoryBlock *next = (VIMemoryBlock *)block->next;
        if (next->next && block->address + block->size == next->address) {
            next->address = block->address;
            next->size += block->size;
            block->Remove();
            xmUnused.AddTail(block);
        }
        block = next;
    }
}

#ifdef NONMATCHING
// 40/41: a store and a lui are the other way round.
// -1: the last call is still under way, -2: there is nothing to send.
int FlushIopCommand(bool async)
{
    if (sceSifCheckStatRpc(sSifClient))
        return -1;
    if (sSend.count == 0)
        return -2;
    sceSifCallRpc(sSifClient, 0x80F0, async != 0, &sSend, 512, sRecv, 512, 0, 0);
    sSend.count = 0;
    int size = sFunctionIndex;
    sFunctionIndex = 0;
    return size;
}
#endif

#ifdef NONMATCHING
// Addresses and registers.
// Adds a call; its data is in sIopFunctionData.
void SetIopFunction(unsigned int function, int size)
{
    if (sFunctionIndex + size + 3 < 128) {
        int *p = (int *)&sSend + sFunctionIndex;
        p[1] = function;
        p[2] = size;
        for (int i = 0; i < size; i++)
            p[3 + i] = sIopFunctionData[i];
        sFunctionIndex += size + 2;
        sSend.count++;
    }
}
#endif

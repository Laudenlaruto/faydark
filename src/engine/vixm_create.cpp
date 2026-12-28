// VIXm: a piece of music in the memory of the sound processor. The classes are partial.

class VISoundDevice {
public:
    unsigned int AllocSpuMem(int size);
    unsigned int AllocXmMem(int size);
    void FreeSpuMem(unsigned int address, int size);
    void FreeXmMem(unsigned int address, int size);
};

class VIXm {
public:
    int Create(VISoundDevice &newDevice, void *header, int headerSize, void *samples, int samplesSize);
    void Destroy();

    int unknown[4];
    VISoundDevice *device;      // 0x10
    unsigned int spu;           // 0x14
    unsigned int iop;           // 0x18
    int f1C;                    // 0x1C
    int f20;                    // 0x20
    char *data;                 // 0x24
    int size;                   // 0x28
    char *sampleData;           // 0x2C
    int sampleSize;             // 0x30
};

int VIXm::Create(VISoundDevice &newDevice, void *header, int headerSize, void *samples, int samplesSize)
{
    device = &newDevice;
    data = (char *)header;
    size = headerSize;
    sampleData = (char *)samples;
    sampleSize = samplesSize;
    spu = device->AllocSpuMem(sampleSize);
    if (!spu) {
        Destroy();
        return -1;
    }
    iop = device->AllocXmMem(size);
    if (!iop) {
        Destroy();
        return -1;
    }
    f20 = 0;
    f1C = 0;
    return 0;
}

void VIXm::Destroy()
{
    if (data)
        delete[] data;
    if (sampleData)
        delete[] sampleData;
    if (iop)
        device->FreeXmMem(iop, size);
    if (spu)
        device->FreeSpuMem(spu, sampleSize);
}

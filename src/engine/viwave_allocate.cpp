// srs/VIWave: reserving sound processor memory and the stream buffer.

class VISoundDevice {
public:
    int AllocSpuMem(int size);
};

class VIWave {
public:
    int Allocate(VISoundDevice &device);
    int Loops() const { return loopStart != 0; }

    char pad0[0x14];
    int channels;                   // 0x14
    int unknown18;
    int samples;                    // 0x1C
    int unknown20;
    int loopStart;                  // 0x24
    char pad28[0x34 - 0x28];
    char *buffer;                   // 0x34
    int size;                       // 0x38
    int spuAddress;                 // 0x3C
    int unknown40;
    int unknown44;                  // 0x44
    int unknown48;
    int unknown4C;                  // 0x4C
    int unknown50;                  // 0x50
    int unknown54;                  // 0x54
};

int VIWave::Allocate(VISoundDevice &device)
{
    int blocks = (samples + 27) / 28 + 1;
    blocks += Loops();
    size = blocks * channels * 16;
    spuAddress = device.AllocSpuMem(size);
    if (!spuAddress)
        return -1;
    buffer = new char[size];
    unknown44 = 0;
    unknown4C = 0;
    unknown54 = 1;
    unknown50 = 0;
    return 0;
}

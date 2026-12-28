// VIWave: Create. The class is partial.

class VISoundDevice;

class VISound {
public:
    int f0;
    int users;                  // 0x04
    int f8;
    virtual ~VISound();         // vtable at 0x0C
    virtual void v2();
    virtual void SetVolume(float volume);
    virtual void v4();
    virtual void SetPan(float pan);
};

class VIWave : public VISound {
public:
    int Create(VISoundDevice &newDevice, int newChannels, int unused, int newRate, int newSize);
    int Allocate(VISoundDevice &device);

    int f10;
    int channels;               // 0x14: 1 or 2
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int unknown2C[11];
    VISoundDevice *device;      // 0x58
};

int VIWave::Create(VISoundDevice &newDevice, int newChannels, int unused, int newRate, int newSize)
{
    channels = newChannels >= 2 ? 2 : newChannels > 0 ? newChannels : 1;
    f18 = 4;
    f10 = 1;
    f1C = newRate;
    f24 = newSize;
    device = &newDevice;
    SetVolume(1.0f);
    SetPan(0.0f);
    if (Allocate(newDevice) < 0)
        return -1;
    f28 = 0;
    return 0;
}

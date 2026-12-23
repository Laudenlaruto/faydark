// Small accessors of srs/VISoundDevice. The classes are partial: only the members these functions touch.

class VISoundDevice {
public:
    int Process();
    void SetBgmVolume(int a0, float a1);
    void EnableBgmFading(int a0);
    int CreateDevice();
    int ReleaseDevice();

    char pad0[0x1174 - 0x0];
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

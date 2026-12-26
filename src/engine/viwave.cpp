// Small accessors of srs/VIWave. The classes are partial: only the members these functions touch.

class VIWave {
public:
    int LockBuffer(unsigned char **out);
    int UnlockBuffer();
    int Format() const;
    int ChannelCount() const;
    int SampleSize() const;
    int SampleFrameCount() const;
    float Volume() const;
    void SetVolume(float a0);
    float Pan() const;
    void SetPan(float a0);
    int IsCached();
    int SampleRate() const;
    void SetSampleRate(int a0);

    char pad0[0x10 - 0x0];
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    char pad24[0x28 - 0x24];
    int f28;
    float f2C;
    float f30;
    unsigned char *buffer;
};

int VIWave::Format() const
{
    return f10;
}

int VIWave::ChannelCount() const
{
    return f14;
}

int VIWave::SampleSize() const
{
    return f18;
}

int VIWave::SampleFrameCount() const
{
    return f1C;
}

float VIWave::Volume() const
{
    return f2C;
}

void VIWave::SetVolume(float a0)
{
    f2C = a0;
}

float VIWave::Pan() const
{
    return f30;
}

void VIWave::SetPan(float a0)
{
    f30 = a0;
}

int VIWave::IsCached()
{
    return f28 != 0;
}

int VIWave::SampleRate() const
{
    return f20;
}

void VIWave::SetSampleRate(int a0)
{
    f20 = a0;
}

int VIWave::LockBuffer(unsigned char **out)
{
    if (!buffer)
        return -1;
    *out = buffer;
    return 0;
}

int VIWave::UnlockBuffer()
{
    if (!buffer)
        return -1;
    f28 = 0;
    return 0;
}

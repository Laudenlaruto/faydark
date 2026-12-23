// Small accessors of srs/VIXm. The classes are partial: only the members these functions touch.

class VIXm {
public:
    float Volume() const;
    void SetVolume(float a0);
    float Pan() const;
    void SetPan(float a0);
    void SetRepeat(int a0);

    char pad0[0x34 - 0x0];
    int f34;
    float f38;
    float f3C;
};

float VIXm::Volume() const
{
    return f38;
}

void VIXm::SetVolume(float a0)
{
    f38 = a0;
}

float VIXm::Pan() const
{
    return f3C;
}

void VIXm::SetPan(float a0)
{
    f3C = a0;
}

void VIXm::SetRepeat(int a0)
{
    f34 = a0;
}

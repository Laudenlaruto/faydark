// Small accessors of srs/VIEffectVolume. The classes are partial: only the members these functions touch.

class VIEffectVolume {
public:
    ~VIEffectVolume();
    int Type() const;
    float Density() const;
    int Flags() const;

    char pad0[0x24 - 0x0];
    int f24;
    char pad28[0x2C - 0x28];
    float f2C;
    char pad30[0x3C - 0x30];
    int f3C;
};

int VIEffectVolume::Type() const
{
    return f24;
}

float VIEffectVolume::Density() const
{
    return f2C;
}

int VIEffectVolume::Flags() const
{
    return f3C;
}

VIEffectVolume::~VIEffectVolume()
{
}

// Small accessors of srs/VICameraEffect. The classes are partial: only the members these functions touch.

class VICameraEffect {
public:
    ~VICameraEffect();
    const char *ManualXyz() const;
    const char *ManualHpr() const;
    float ManualTerp() const;

    char pad0[0x14 - 0x0];
    char f14;
    char pad15[0x20 - 0x15];
    char f20;
    char pad21[0x2C - 0x21];
    float f2C;
};

VICameraEffect::~VICameraEffect()
{
}

const char *VICameraEffect::ManualXyz() const
{
    return &f14;
}

const char *VICameraEffect::ManualHpr() const
{
    return &f20;
}

float VICameraEffect::ManualTerp() const
{
    return f2C;
}

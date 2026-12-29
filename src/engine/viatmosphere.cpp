// Small accessors of srs/VIAtmosphere. The classes are partial: only the members these functions touch.
#define VISCENEFILTER_TABLE
#include "viscenefilter.h"

class WeatherFilter : public VISceneFilter {
public:
    virtual int FilterActor(VIScene & a0, int a1);
};

class VIAtmosphere {
public:
    int SetPlaneOfSky(int a0);
    float LavastormIntensity() const;
    float EffectMix() const;
    void SetEffectMix(float a0);
    float Intensity() const;
    float ParticleScale() const;
    void SetParticleScale(float a0);

    char pad0[0x10 - 0x0];
    float f10;
    char pad14[0x48 - 0x14];
    float f48;
    float f4C;
    char pad50[0x80 - 0x50];
    float f80;
    char pad84[0x4E0 - 0x84];
    int f4E0;
    int f4E4[1];
    int f4E8;
    char pad4EC[0x618 - 0x4EC];
    int f618;
    char pad61C[0x1180 - 0x61C];
    int f1180;
    int f1184;
};

int WeatherFilter::FilterActor(VIScene & a0, int a1)
{
    return 0;
}

float VIAtmosphere::EffectMix() const
{
    return f80;
}

void VIAtmosphere::SetEffectMix(float a0)
{
    f80 = a0;
}

float VIAtmosphere::Intensity() const
{
    return f48;
}

float VIAtmosphere::ParticleScale() const
{
    return f10;
}

void VIAtmosphere::SetParticleScale(float a0)
{
    f10 = a0;
}

int VIAtmosphere::SetPlaneOfSky(int a0)
{
    if (f4E8 == -1)
        return 0;
    f618 = a0;
    f4E0 = f4E4[a0];
    return 0;
}

float VIAtmosphere::LavastormIntensity() const
{
    if (f1180 == -1 || f1184 == -1)
        return 0.0f;
    return f4C;
}

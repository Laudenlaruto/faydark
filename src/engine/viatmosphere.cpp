// Small accessors of srs/VIAtmosphere. The classes are partial: only the members these functions touch.
class VIScene;

class WeatherFilter {
public:
    int FilterActor(VIScene & a0, int a1);
};

class VIAtmosphere {
public:
    float EffectMix() const;
    void SetEffectMix(float a0);
    float Intensity() const;
    float ParticleScale() const;
    void SetParticleScale(float a0);

    char pad0[0x10 - 0x0];
    float f10;
    char pad14[0x48 - 0x14];
    float f48;
    char pad4C[0x80 - 0x4C];
    float f80;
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

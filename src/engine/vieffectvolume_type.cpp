// srs/VIEffectVolume: changing the effect type.

enum VIEffectVolumeType { VIEFFECTVOLUME_NONE };

class VIEffectVolume {
public:
    void SetType(VIEffectVolumeType newType, float newDensity);
    void DetachAllResources();
    void FreeParticles();

    char pad0[0x24];
    VIEffectVolumeType type;        // 0x24
    char pad28[0x2C - 0x28];
    float density;                  // 0x2C
    char pad30[0x48 - 0x30];
    int dirty;                      // 0x48
};

void VIEffectVolume::SetType(VIEffectVolumeType newType, float newDensity)
{
    DetachAllResources();
    FreeParticles();
    type = newType;
    if (newDensity >= 0.0f)
        density = newDensity;
    dirty = 1;
}

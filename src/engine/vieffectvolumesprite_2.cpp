// Small accessors of srs/VIEffectVolumeSprite_2. The classes are partial: only the members these functions touch.

class VIEffectVolumeSprite {
public:
    char *EffectVolume();

    char pad0[0x58 - 0x0];
    char f58;
};

char *VIEffectVolumeSprite::EffectVolume()
{
    return &f58;
}

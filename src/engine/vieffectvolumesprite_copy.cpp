// VIEffectVolumeSprite::Copy: another one with the same volume. The classes are partial.
#include "vimath.h"

class VIRaster;
class VISoundDevice;
class VICollide;

enum VISpriteType { VISPRITE_EFFECTVOLUME = 14 };
enum VIEffectVolumeType { VIEFFECTVOLUME_NONE };

class VIEffectVolume {
public:
    int Init(const VIBBox &box);
    int AttachSurface(int layer, int surface);
    void SetType(VIEffectVolumeType newType, float newDensity);
    void SetFlags(unsigned int newFlags);
    VIEffectVolumeType Type() const;
    float Density() const;
    unsigned int Flags() const;
    int Surface(int layer) const;

    int unknown0[10];
    float f28;                  // 0x28
    float density;              // 0x2C
    float range;                // 0x30: how far it is seen
    float from;                 // 0x34: hour of the day
    float until;                // 0x38
    int unknown3C[10];
};

class VIScene {
public:
    int CreateSprite(VISpriteType type, int hold);
    class VIEffectVolumeSprite *Sprite(int index);
};

class VIEffectVolumeSprite {
public:
    int Init(const VIBBox &box);
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);

    int unknown0[2];
    VIBBox bounds;              // 0x08
    float sphere[4];            // 0x20
    float lodOffDistance;       // 0x30
    VISpriteType type;          // 0x34
    int unknown38[8];
    VIEffectVolume volume;      // 0x58
};

int VIEffectVolumeSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VIEffectVolumeSprite *copy = scene.Sprite(index);
    copy->Init(bounds);
    copy->type = type;
    copy->lodOffDistance = lodOffDistance;
    VIEffectVolume &to = copy->volume;
    to.Init(bounds);
    VIEffectVolume &source = volume;
    to.SetType(source.Type(), source.Density());
    to.from = source.from;
    to.until = source.until;
    to.SetFlags(source.Flags());
    to.range = source.range;
    to.f28 = source.f28;
    to.AttachSurface(0, source.Surface(0));
    to.AttachSurface(1, source.Surface(1));
    return index;
}

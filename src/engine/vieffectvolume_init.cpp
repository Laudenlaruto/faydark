// srs/VIEffectVolume: initialisation in a box.
#include "vimath.h"

enum VIEffectVolumeType { VIEFFECTVOLUME_NONE };

class VIEffectVolume {
public:
    int Init(const VIBBox &newBox);
    void SetType(VIEffectVolumeType newType, float newDensity);

    long flags;                     // 0x00
    VIBBox box;                     // 0x08
    int unknown20;                  // 0x20
    int type;                       // 0x24
    float unknown28;                // 0x28
    float density;                  // 0x2C
    float unknown30;                // 0x30
    int unknown34;                  // 0x34
    int unknown38;                  // 0x38
    int unknown3C;                  // 0x3C
    char pad40[0x48 - 0x40];
    int dirty;                      // 0x48
};

int VIEffectVolume::Init(const VIBBox &newBox)
{
    box.min = newBox.min;
    box.max = newBox.max;
    unknown20 = 1;
    SetType(VIEFFECTVOLUME_NONE, -1.0f);
    unknown28 = 1.0f;
    dirty = 1;
    density = 1.0f;
    unknown30 = 20.0f;
    unknown34 = 0;
    unknown38 = 0;
    unknown3C = 0;
    flags = 0;
    return 0;
}

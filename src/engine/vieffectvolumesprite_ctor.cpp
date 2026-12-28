// VIEffectVolumeSprite: the constructor, Init and Release. The classes are partial.
#include "vimath.h"

class VIScene;
class VIRaster;
class VISoundDevice;
class VICollide;

class VIResource {
public:
    int users;                  // 0x00
    unsigned int id;            // 0x04
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

struct VIBox {
    VIBox() { min.Set(0, 0, 0); max.Set(0, 0, 0); }
    VIBox &operator=(const VIBBox &box) { min = box.min; max = box.max; return *this; }

    VIVect3 min, max;
};

class VIEffectVolume {
public:
    VIEffectVolume();
    ~VIEffectVolume();
    int Init(const VIBBox &box);
    void Free();

    char pad0[0x5C];
};

class VISprite : public VIResource {
public:
    VISprite();

    VIBox bounds;               // 0x08
    float sphere[4];            // 0x20
    float lodOffDistance;       // 0x30
    int type;                   // 0x34
    int f38;
    virtual ~VISprite();        // vtable at 0x3C
};

class VIEffectVolumeSprite : public VISprite {
public:
    VIEffectVolumeSprite();
    virtual ~VIEffectVolumeSprite();
    int Init(const VIBBox &newBox);
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);

    VIBox box;                  // 0x40
    VIEffectVolume volume;      // 0x58
};

VIEffectVolumeSprite::VIEffectVolumeSprite()
{
    type = 14;
}

int VIEffectVolumeSprite::Init(const VIBBox &newBox)
{
    bounds = newBox;
    ((VISphere *)sphere)->Init(*(VIBBox *)&bounds);
    box = newBox;
    volume.Init(newBox);
    return 0;
}

int VIEffectVolumeSprite::Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide)
{
    volume.Free();
    if (users) {
        if (dictionary.Remove(*this) < 0)
            return -1;
    }
    return 0;
}

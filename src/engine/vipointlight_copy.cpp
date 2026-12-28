// VIPointLight and VIPointSprite: Copy. The classes are partial.
#include "vimath.h"

struct VIColor32F {
    float r, g, b, a;
};

enum VISpriteType {};

class VIRaster;
class VISoundDevice;
class VICollide;
class VISprite;

class VIScene {
public:
    int CreateSprite(VISpriteType type, int hold);
    VISprite *Sprite(int index);
};

class VISprite {
public:
    void CopyBounds(const VISprite &sprite)
    {
        bounds = sprite.bounds;
        sphere = sprite.sphere;
        f30 = sprite.f30;
        type = sprite.type;
    }

    int unknown0[2];
    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    float f30;                  // 0x30
    VISpriteType type;          // 0x34
    int unknown38[2];
};

class VIPointSprite : public VISprite {
public:
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);
};

class VIPointLight : public VISprite {
public:
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);

    VIColor32F color;           // 0x40
};

int VIPointSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VIPointSprite *copy = (VIPointSprite *)scene.Sprite(index);
    copy->CopyBounds(*this);
    return index;
}

int VIPointLight::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VIPointLight *copy = (VIPointLight *)scene.Sprite(index);
    copy->CopyBounds(*this);
    copy->color = color;
    return index;
}

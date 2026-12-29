// VISkinSprite, VISoundSprite, VISimpleSprite: copying them and letting go of what they hold. The classes are partial.
#include "vimath.h"

enum VISpriteType {};

class VISprite;

class VIResource {
public:
    int id;                     // 0x00
    int users;                  // 0x04
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

class VIRaster {
public:
    int ShareMaterialPal(int pal);
    int SharePrimBuffer(int buffer);
    int ReleaseMaterialPal(int pal, VIDictionary &dictionary);
    int ReleasePrimBuffer(int buffer, VIDictionary &dictionary);
};

class VISoundDevice {
public:
    int ShareSound(int sound);
    int ReleaseSound(int sound, VIDictionary &dictionary);
    int IsPlaying(int handle);
    int Stop(int handle);
};

class VICollide {
public:
    int ReleaseCollBuffer(int buffer);
};

class VIScene {
public:
    int CreateSprite(VISpriteType type, int hold);
    VISprite *Sprite(int index);
};

class VISprite : public VIResource {
public:
    void CopyBounds(const VISprite &sprite)
    {
        bounds = sprite.bounds;
        sphere = sprite.sphere;
        f30 = sprite.f30;
        type = sprite.type;
    }

    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    float f30;                  // 0x30
    VISpriteType type;          // 0x34
    int shared;                 // 0x38

    virtual ~VISprite();
    virtual int NeedsCopy(VIScene &scene);
};

class VISkinSprite : public VISprite {
public:
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);

    int skeleton;               // 0x40
    int primBuffer;             // 0x44
    int materialPal;            // 0x48
};

class VISoundSprite : public VISprite {
public:
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *device, VICollide &collide, int hold);
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *device, VICollide &collide);

    int sound;                  // 0x40
    int handle;                 // 0x44: -1 while it does not play
    int unknown48[3];
    float volume;               // 0x54
};

class VISimpleSprite : public VISprite {
public:
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);

    int primBuffer;             // 0x40
    int collBuffer;             // 0x44
    int materialPal;            // 0x48
};

int VISkinSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VISkinSprite *copy = (VISkinSprite *)scene.Sprite(index);
    copy->CopyBounds(*this);
    copy->skeleton = skeleton;
    copy->materialPal = materialPal;
    copy->primBuffer = primBuffer;
    if (raster && (raster->ShareMaterialPal(materialPal) < 0 || raster->SharePrimBuffer(primBuffer) < 0))
        return -1;
    return index;
}

int VISoundSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *device, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VISoundSprite *copy = (VISoundSprite *)scene.Sprite(index);
    copy->CopyBounds(*this);
    copy->sound = sound;
    copy->volume = volume;
    if (device)
        device->ShareSound(sound);
    return index;
}

int VISoundSprite::Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *device, VICollide &collide)
{
    if (id && dictionary.Remove(*this) < 0)
        return -1;
    if (handle != -1 && device->IsPlaying(handle)) {
        device->Stop(handle);
        handle = -1;
    }
    if (device)
        device->ReleaseSound(sound, dictionary);
    return 0;
}

int VISimpleSprite::Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide)
{
    if (id && dictionary.Remove(*this) < 0)
        return -1;
    if (raster) {
        raster->ReleasePrimBuffer(primBuffer, dictionary);
        raster->ReleaseMaterialPal(materialPal, dictionary);
    }
    collide.ReleaseCollBuffer(collBuffer);
    return 0;
}

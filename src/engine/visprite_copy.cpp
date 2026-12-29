// Copy of some sprites. The classes are partial.
#include "vimath.h"

struct VIColor32F {
    float r, g, b, a;
};

enum VISpriteType {};

class VISoundDevice;
class VISprite;

class VIRaster {
public:
    int ShareFont(int font);
    int ShareMaterialPal(int pal);
    int SharePrimBuffer(int buffer);
};

class VICollide {
public:
    int ShareCollBuffer(int buffer);
};

class VIParticleDefinition;

class VIParticleSystem {
public:
    int ShareParticleDefinition(int index);

    int unknown0[24];
};

class VIString {
public:
    static char *strcpy8(char *to, unsigned int size, const char *from);
};

class VIScene {
public:
    int CreateSprite(VISpriteType type, int hold);
    VISprite *Sprite(int index);
    int ShareSprite(int index);
    int CopySprite(int index, int hold);

    char pad0[1352];
    VIParticleSystem particles; // 0x548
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
    int shared;                 // 0x38

    virtual ~VISprite();
    virtual int NeedsCopy(VIScene &scene);
};

class VINameSprite : public VISprite {
public:
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);

    int font;                   // 0x40
    char name[32];              // 0x44
    VIColor32F color;           // 0x64
};

class VISimpleSprite : public VISprite {
public:
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);

    int primBuffer;             // 0x40
    int collBuffer;             // 0x44
    int materialPal;            // 0x48
};

class VILODSprite : public VISprite {
public:
    struct Level {
        float distance;
        int sprite;             // 0x04
    };
    struct Levels {
        Level level[5];
    };

    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);

    int f40;
    int count;                  // 0x44
    Levels levels;              // 0x48
};

class VIGroupSprite : public VISprite {
public:
    struct Member {
        int sprite;             // 0x00
        float place[7];         // 0x04
    };
    struct Members {
        Member member[5];
    };

    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);

    int count;                  // 0x40
    Members members;            // 0x44
};

class VIStreamAudioSprite : public VISprite {
public:
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);

    int f40;
    int f44;
    char name[128];             // 0x48
};

class VIFloraSprite : public VISprite {
public:
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);

    int primBuffer;             // 0x40
    int materialPal;            // 0x44
};

class VIParticleEmitter {
public:
    int Create(VIParticleSystem *system, VIParticleDefinition *definition);
    const VIVect3 &Location() const;
    void SetLocation(const VIVect3 &location);
    const VIMatrix33 &Direction() const;
    void SetDirection(const VIMatrix33 &direction);
    const VIMatrix44 &Space() const;
    void SetSpace(const VIMatrix44 &space);

    int unknown0[20];
    VIParticleSystem *system;   // 0x50
    VIParticleDefinition *definition;   // 0x54
    int unknown58[226];
};

class VIParticleSprite : public VISprite {
public:
    int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);

    int definition;             // 0x40: -1 for none
    int unknown44[3];
    VIParticleEmitter emitter;  // 0x50
    int f430;                   // 0x430
};

int VINameSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VINameSprite *copy = (VINameSprite *)scene.Sprite(index);
    copy->CopyBounds(*this);
    copy->font = font;
    VIString::strcpy8(copy->name, sizeof(copy->name), name);
    copy->color = color;
    if (raster && raster->ShareFont(font) < 0)
        return -1;
    return index;
}

int VISimpleSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VISimpleSprite *copy = (VISimpleSprite *)scene.Sprite(index);
    copy->CopyBounds(*this);
    copy->materialPal = materialPal;
    copy->primBuffer = primBuffer;
    copy->collBuffer = collBuffer;
    if (raster && (raster->ShareMaterialPal(materialPal) < 0 || raster->SharePrimBuffer(primBuffer) < 0))
        return -1;
    return collide.ShareCollBuffer(collBuffer) < 0 ? -1 : index;
}

int VILODSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VILODSprite *copy = (VILODSprite *)scene.Sprite(index);
    copy->CopyBounds(*this);
    copy->f40 = f40;
    copy->count = count;
    copy->levels = levels;
    for (int i = 0; i < count; i++)
        scene.ShareSprite(copy->levels.level[i].sprite);
    return index;
}

int VIParticleSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VIParticleSprite *copy = (VIParticleSprite *)scene.Sprite(index);
    copy->CopyBounds(*this);
    copy->f430 = f430;
    if (definition != -1) {
        copy->definition = definition;
        VIParticleEmitter &from = emitter;
        VIParticleEmitter &to = copy->emitter;
        to.Create(from.system, from.definition);
        to.SetLocation(from.Location());
        to.SetLocation(from.Location());
        to.SetDirection(from.Direction());
        to.SetSpace(from.Space());
        VIParticleSystem *system = &scene.particles;
        if (system)
            system->ShareParticleDefinition(definition);
    }
    return index;
}

#ifdef NONMATCHING
// Close: retail loads the two numbers among the bounds, ours before or after them.
int VIStreamAudioSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VIStreamAudioSprite *copy = (VIStreamAudioSprite *)scene.Sprite(index);
    copy->CopyBounds(*this);
    copy->f40 = f40;
    copy->f44 = f44;
    VIString::strcpy8(copy->name, sizeof(copy->name), name);
    return index;
}
#endif

int VIFloraSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VIFloraSprite *copy = (VIFloraSprite *)scene.Sprite(index);
    copy->CopyBounds(*this);
    copy->materialPal = materialPal;
    copy->primBuffer = primBuffer;
    if (raster && (raster->ShareMaterialPal(materialPal) < 0 || raster->SharePrimBuffer(primBuffer) < 0))
        return -1;
    return index;
}

int VIGroupSprite::Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold)
{
    int i;
    int index = scene.CreateSprite(type, hold);
    if (index < 0)
        return -1;
    VIGroupSprite *copy = (VIGroupSprite *)scene.Sprite(index);
    copy->CopyBounds(*this);
    copy->count = count;
    copy->members = members;
    for (i = 0; i < count; i++) {
        if (scene.Sprite(members.member[i].sprite)->NeedsCopy(scene) == 1) {
            copy->members.member[i].sprite = scene.CopySprite(members.member[i].sprite, hold);
            if (copy->members.member[i].sprite == -1)
                return -1;
        }
    }
    for (i = 0; i < count; i++)
        scene.ShareSprite(copy->members.member[i].sprite);
    return index;
}

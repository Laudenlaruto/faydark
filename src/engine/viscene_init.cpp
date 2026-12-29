// VIScene: an empty one, and emptying it. The classes are partial.
#include "vicontainers.h"
#include "vimap.h"
#define VIBBOX_CORNERS
#include "vimath.h"

class VIScene;
class VIRaster;
class VIDictionary;
class VISoundDevice;
class VICollide;
enum VISpriteType { VISPRITE_GROUP = 2 };
enum VIPersonalLightMode { PERSONAL_LIGHT_OFF };

struct VIColor32F {
    float r, g, b, a;

    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

struct VIActor {
    int unknown[40];
};

class VISprite {
public:
    int unknown0[15];
    virtual ~VISprite();        // the table is at 0x3C
};

class VIHSpriteAnim {
public:
    ~VIHSpriteAnim();
};

class VIRefMap {
public:
    int unknown0[2];
    VIMap<int, int> ids;        // 0x08
};

class VIStaticLighting {
public:
    int unknown0[2];
    VIArray<int> colors;        // 0x08
};

struct VISceneDisplayElem {
    int unknown[4];
};

class VIWorld {
public:
    int Init(int zones, int columns, int rows, int layers, float size, const VIVect3 &origin, const VIBBox &bounds);
    int Clear();

    int unknown[242];
};

class VIClipStack {
public:
    int Init();
    int Clear();

    int unknown[13];
};

class VIParticleSystem {
public:
    int Init(long id, VIRaster *raster, int particles);
    int Clear(VIDictionary &dictionary);

    int unknown[24];
};

class VIAtmosphere {
public:
    int Init(long time, VIRaster &raster, int drops);
    int Clear(VIScene &scene);

    int unknown[1132];
};

class VIQueryTriList {
public:
    int Init(int triangles, const VIBBox &box, const VIVect3 &up, float angle);
    int Clear();

    int unknown[35];
};

class VISceneSoundTrack {
public:
    int Init();
    int Clear();

    int unknown[56];
};

class VISpellEffectSystem {
public:
    int Init(VIScene *scene);
    int Clear();

    int unknown[937];
};

class VIRadialFloraSystem {
public:
    int Init(VIScene &scene);
    int Clear();

    int unknown[2118];
};

class VIEffectVolume {
public:
    static int GlobalInit(VIScene *scene);
    static int GlobalFree();
};

int VITrailFxInit(VIRaster &raster, VIDictionary &dictionary);
int VITrailFxClear(VIRaster &raster, VIDictionary &dictionary);

class VIScene {
public:
    struct VISceneOccup {
        int unknown[6];
    };

    int Init(long newTime, VIDictionary &newDictionary, VIRaster *newRaster, VISoundDevice *newSound, VICollide &newCollide);
    int Clear();
    int CreateSprite(VISpriteType type, int hold);
    int InitTimeOfDay();
    void SetPersonalLightMode(VIPersonalLightMode mode);
    void SetPersonalLight(const VIVect3 &at, float radius, const VIColor32F &color);

    int f0;                             // 0x0000
    VIWorld world;                      // 0x0004
    VIList<VIActor> actors;             // 0x03CC
    VIList<VISceneOccup> occups;        // 0x03D8
    VIPool<VISprite *> sprites;         // 0x03E4
    VIPool<VIHSpriteAnim *> anims;      // 0x03FC
    VIPool<VIRefMap *> refMaps;         // 0x0414
    VIPool<VIStaticLighting *> lightings;// 0x042C
    int lighting;                       // 0x0444
    int f448;                           // 0x0448
    int unknown44C[1];
    VIArray<int> visible;               // 0x0450
    VIVector<VISceneDisplayElem> display;// 0x0458
    int sky;                            // 0x0464
    int f468;                           // 0x0468
    int f46C;                           // 0x046C
    int f470;                           // 0x0470
    int f474;                           // 0x0474
    int f478;                           // 0x0478
    int unknown47C[1];
    long time;                          // 0x0480
    int unknown488[2];
    VIMatrix44 worldToView;             // 0x0490
    VIMatrix44 viewToClip;              // 0x04D0
    VIClipStack clip;                   // 0x0510
    int collisions;                     // 0x0544
    VIParticleSystem particles;         // 0x0548
    int unknown5A8[4];
    int f5B8[32];                       // 0x05B8
    int f638;                           // 0x0638
    int f63C;                           // 0x063C
    VIAtmosphere atmosphere;            // 0x0640
    VIQueryTriList triangles;           // 0x17F0
    float f187C;                        // 0x187C
    int f1880;                          // 0x1880
    int f1884;                          // 0x1884
    int unknown1888[128];
    int f1A88;                          // 0x1A88
    int unknown1A8C[1];
    VISceneSoundTrack soundTrack;       // 0x1A90
    VISpellEffectSystem spells;         // 0x1B70
    int f2A14;                          // 0x2A14
    int unknown2A18[8];
    long f2A38;                         // 0x2A38
    int f2A40;                          // 0x2A40
    int unknown2A44[1];
    float near[4];                      // 0x2A48
    float far[5];                       // 0x2A58
    int unknown2A6C[1];
    long f2A70;                         // 0x2A70
    int f2A78;                          // 0x2A78
    VIRadialFloraSystem flora;          // 0x2A7C
    int f4B94;                          // 0x4B94
    VIDictionary *dictionary;           // 0x4B98
    VIRaster *raster;                   // 0x4B9C
    VISoundDevice *sound;               // 0x4BA0
    VICollide *collide;                 // 0x4BA4
    int f4BA8;                          // 0x4BA8
};

int VIScene::Init(long newTime, VIDictionary &newDictionary, VIRaster *newRaster, VISoundDevice *newSound, VICollide &newCollide)
{
    time = newTime;
    dictionary = &newDictionary;
    raster = newRaster;
    sound = newSound;
    collide = &newCollide;
    if (actors.Init() < 0)
        return -1;
    if (occups.Init() < 0)
        return -1;
    if (sprites.Init(0) < 0)
        return -1;
    if (anims.Init(0) < 0)
        return -1;
    if (refMaps.Init(0) < 0)
        return -1;
    if (lightings.Init(0) < 0)
        return -1;
    if (world.Init(1, 1, 1, 4, 2000.0f, VIVect3(0.0f, 0.0f, 0.0f), VIBBox(VIVect3(-1000.0f, -300.0f, -1000.0f), VIVect3(1000.0f, 300.0f, 1000.0f))) < 0)
        return -1;
    sky = CreateSprite(VISPRITE_GROUP, 1);
    if (sky < 0)
        return -1;
    worldToView.Identity();
    viewToClip.Identity();
    if (clip.Init() < 0)
        return -1;
    if (visible.Init(5000) < 0)
        return -1;
    if (triangles.Init(200, VIBBox(), VIVect3(0.0f, 1.0f, 0.0f), 80.0f) < 0)
        return -1;
    f1A88 = 0;
    for (int i = 0; i < 32; i++)
        f5B8[i] = -1;
    f638 = 0;
    f63C = -1;
    particles.Init(time, raster, 2000);
    if (raster)
        atmosphere.Init(time, *raster, 600);
    spells.Init(this);
    if (raster)
        VITrailFxInit(*raster, *dictionary);
    if (InitTimeOfDay() < 0)
        return -1;
    SetPersonalLightMode(PERSONAL_LIGHT_OFF);
    SetPersonalLight(VIVect3(0.0f, 0.0f, 0.0f), 20.0f, VIColor32F(1.0f, 1.0f, 1.0f, 1.0f));
    soundTrack.Init();
    near[0] = 950.0f;
    near[1] = 900.0f;
    near[2] = 550.0f;
    near[3] = 500.0f;
    far[0] = 1050.0f;
    far[1] = 950.0f;
    far[2] = 900.0f;
    far[3] = 550.0f;
    far[4] = 500.0f;
    f2A70 = 0;
    f2A78 = 0;
    if (flora.Init(*this) < 0)
        return -1;
    f4B94 = 1;
    VIEffectVolume::GlobalInit(this);
    return 0;
}

#ifdef NONMATCHING
// One store of a long stands earlier than in retail.
int VIScene::Clear()
{
    int i;
    time = 0;
    sky = -1;
    f46C = -1;
    f468 = -1;
    f470 = -1;
    f474 = -1;
    f478 = -1;
    f1880 = -1;
    f0 = 0;
    f4BA8 = 0;
    f2A14 = 0;
    f2A38 = 0;
    f2A40 = 0;
    f187C = 2500.0f;
    f1884 = -1;
    VIEffectVolume::GlobalFree();
    flora.Clear();
    soundTrack.Clear();
    if (raster)
        VITrailFxClear(*raster, *dictionary);
    spells.Clear();
    if (raster)
        atmosphere.Clear(*this);
    if (particles.Clear(*dictionary) < 0)
        return -1;
    if (actors.Clear() < 0)
        return -1;
    if (occups.Clear() < 0)
        return -1;
    for (i = sprites.Begin(); i != sprites.End(); i = sprites.Next(i))
        delete sprites[i];
    if (sprites.Clear() < 0)
        return -1;
    for (i = lightings.Begin(); i != lightings.End(); i = lightings.Next(i))
        delete lightings[i];
    if (lightings.Clear() < 0)
        return -1;
    lighting = -1;
    f448 = -1;
    for (i = refMaps.Begin(); i != refMaps.End(); i = refMaps.Next(i))
        delete refMaps[i];
    if (refMaps.Clear() < 0)
        return -1;
    for (i = anims.Begin(); i != anims.End(); i = anims.Next(i))
        delete anims[i];
    if (anims.Clear() < 0)
        return -1;
    if (display.Clear() < 0)
        return -1;
    if (clip.Clear() < 0)
        return -1;
    if (triangles.Clear() < 0)
        return -1;
    f1A88 = 0;
    if (visible.Clear() < 0)
        return -1;
    if (world.Clear() < 0)
        return -1;
    dictionary = 0;
    raster = 0;
    sound = 0;
    collide = 0;
    return 0;
}
#endif

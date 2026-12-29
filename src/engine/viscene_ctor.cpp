// VIScene: the constructor. The classes are partial; the elements of the containers stand here only for their names.
#define VIMATRIX44_CTOR
#define VIPLANE_CTOR
#include "vimath.h"
#include "vicontainers.h"

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

struct VIActor { int unknown; };
struct VISceneDisplayElem { int unknown; };
struct VIClipEntry { int unknown; };
class VISprite;
class VIHSpriteAnim;
class VIRefMap;
class VIStaticLighting;
class VIRaster;

class VIWorld {
public:
    VIWorld();

    int unknown0[242];
};

class VIParticleSystem {
public:
    VIParticleSystem();

    int unknown0[62];
};

class VIAtmosphere {
public:
    VIAtmosphere();

    int unknown0[1132];
};

class VIQueryTriList {
public:
    VIQueryTriList();

    int unknown0[224];
};

class VISpellEffectSystem {
public:
    VISpellEffectSystem();

    int unknown0[285];
};

class VIRadialFloraSystem {
public:
    VIRadialFloraSystem();

    int unknown0[2120];
};

struct VIClipStack {
    int unknown0;
    VIArray<VIClipEntry> entries;       // 0x04
    int unknownC;
    VIArray<VIVect3> points;            // 0x10
    int unknown18;
    VIArray<VIPlane> planes;            // 0x1C
    VIArray<VIVect3> unknown24;
    VIArray<VIVect3> unknown2C;
};

struct VITimeOfDay {
    VIColor32F unknown0[2];
    VIVect3 unknown20;
    VIColor32F unknown2C[2];
    VIColor32F unknown4C[2];
};

class VIScene {
public:
    struct VISceneOccup { int unknown; };

    VIScene();
    int Clear();

    int unknown0;
    VIWorld world;                      // 0x0004
    VIList<VIActor> actors;             // 0x03CC
    VIList<VISceneOccup> occups;        // 0x03D8
    VIPool<VISprite *> sprites;         // 0x03E4
    VIPool<VIHSpriteAnim *> animations; // 0x03FC
    VIPool<VIRefMap *> refMaps;         // 0x0414
    VIPool<VIStaticLighting *> staticLightings;     // 0x042C
    int unknown444[3];
    VIArray<int> unknown450;
    VIVector<VISceneDisplayElem> display;   // 0x0458
    int unknown464[11];
    VIMatrix44 unknown490;
    VIMatrix44 unknown4D0;
    VIClipStack clipStack;              // 0x0510
    int frame;                          // 0x0544
    VIParticleSystem particles;         // 0x0548
    VIAtmosphere atmosphere;            // 0x0640
    VIQueryTriList triangles;           // 0x17F0
    VISpellEffectSystem spellEffects;   // 0x1B70
    VIColor32F unknown1FE4;
    VITimeOfDay times[24];              // 0x1FF4
    int unknown2A14;
    VIVect3 lightPosition;              // 0x2A18
    float lightRange;                   // 0x2A24
    VIColor32F lightColor;              // 0x2A28
    int unknown2A38[17];
    VIRadialFloraSystem flora;          // 0x2A7C
    VIRaster *raster;                   // 0x4B9C
};

VIScene::VIScene()
{
    frame = 1;
    raster = 0;
    if (Clear() < 0)
        return;
}

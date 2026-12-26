// Container element types whose layout is not described yet. Where code depends on one (VIArray<T>::Allocate),
// it has retail's size and as much of the default constructor as that code shows.
#ifndef VIELEMENTS_H
#define VIELEMENTS_H

#include "vimath.h"

struct VIActor { int unknown; };
// The member destroyed by VIArray<VICSpritePartEmitter>::DestroyPool (viparticleemitter.cpp has its own partial
// declaration).
class VIParticleEmitter {
public:
    ~VIParticleEmitter();
    int unknown[260];
};
struct VICSpritePartEmitter {
    int unknown[4];
    VIParticleEmitter emitter;
};
struct VIClipEntry { int unknown[4]; };
struct VIEEBucket { int unknown; };
struct VIHSpriteAttachment { int unknown; };
struct VIHSpritePlay { int unknown; };
struct VIHSpritePlayNode { int unknown; };
struct VIHSpriteTrigger {
    int first, second;
    long third;
    VIHSpriteTrigger() { first = 0; second = 0; third = 0; }
};
struct VILoaderTrans { int unknown; };
struct VIMaterial { int unknown; };
struct VIRadialFloraDist { int unknown[7]; };
struct VIRadialFloraInst {
    VIMatrix44 matrix;
    int unknown[8];
};
struct VIRadialFloraModel {
    int unknown[3];
    float x, y, z, w;
    VIRadialFloraModel() { x = 0.0f; y = 0.0f; z = 0.0f; w = 0.0f; }
};
struct VIRadialFloraSet { int unknown[3]; };
struct VIRasterMaterialLRU { int unknown; };
struct VIResourceElem { int unknown[4]; };
struct VIWorldLeaf { int unknown[1]; };
struct VIWorldNode {
    VIPlane plane;
    int unknown[2];
};
struct VIWorldRegion {
    char flag;
    VIWorldRegion() { flag = 0; }
};
struct VIZone {
    int unknown[148];
    VIZone();
    ~VIZone();
};
struct VIZoneLeaf { int unknown[2]; };
struct VIZoneNode {
    VIPlane plane;
    int unknown[2];
};
struct VIZoneStaticTableElem { int unknown[8]; };


// Tree map values; only the sizes are known.
class VIDictionary {
public:
    struct VIDictEntry { int unknown[2]; };
};
struct VIEESurfCacheInfo { int unknown[21]; };
struct VIEmitterEntry { int unknown[23]; };
class VIWnd;

// VIVector elements; sizes, and the members VIVector<T>::DestroyPool destroys.
struct VIHSpriteNode {
    int unknown0[12];
    VIMatrix44 m30;
    int unknown70[12];
    VIMatrix44 mA0;
    int unknownE0[8];
};
struct VISceneDisplayElem { int unknown[3]; };

#endif

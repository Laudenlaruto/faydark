// Container element types whose layout is not described yet. Where code depends on one (VIArray<T>::Allocate),
// it has retail's size and as much of the default constructor as that code shows.
#ifndef VIELEMENTS_H
#define VIELEMENTS_H

#include "vimath.h"

struct VIActor {
    int unknown[40];
    VIActor();
    ~VIActor();
} __attribute__((aligned(16)));
// The member destroyed by VIArray<VICSpritePartEmitter>::DestroyPool (viparticleemitter.cpp has its own partial
// declaration).
class VIParticleEmitter {
public:
    VIParticleEmitter();
    ~VIParticleEmitter();
    int unknown[248];
};
struct VICSpritePartEmitter {
    int first;                                          // 0x000
    int unknown4[3];
    VIParticleEmitter emitter;                          // 0x010
    int a, b, c, d, e, f, g;                            // 0x3F0
    long h;                                             // 0x410
    VICSpritePartEmitter() { first = -1; b = 0; c = -1; f = 0; g = 0; a = 0; d = 0; e = 0; h = 0; }
} __attribute__((aligned(16)));
struct VIClipEntry { int unknown[4]; };
struct VIEEBucket { int unknown; };
struct VIHSpriteAttachment {
    int sprite;
    int node;
};
struct VIHSpritePlay {
    int anim;                                           // 0x00
    int state;                                          // 0x04
    int unknown8[7];
    float rate;                                         // 0x24
    float speed;                                        // 0x28
    int unknown2C[13];
};
struct VIHSpritePlayNode { int unknown; };
struct VIHSpriteTrigger {
    int first, second;
    long third;
    VIHSpriteTrigger() { first = 0; second = 0; third = 0; }
};
struct VILoaderTrans { int unknown; };
// 0x90 bytes; only the matrix VIList<VIMaterial>'s element destructor destroys is placed.
struct VIColor32 {
    unsigned char r, g, b, a;
};
enum VIAlphaBlendMode {};
struct VIMaterialLayer {
    int texture;                                        // 0x00
    int flags;                                          // 0x04: 1 modulate, 6 wrap mode
    VIColor32 color;                                    // 0x08
    int blendMode;                                      // 0x0C
    VIMatrix33 matrix;                                  // 0x10
    float lodBias;                                      // 0x34
    VIVect2 uvRate;                                     // 0x38
    long unknown40[10];                                 // 0x40: 64-bit, as the addresses of a layer's fields show
};
struct VIMaterial {
    int unknown0[3];
    int flags;                                          // 0x0C: 1 ztest, 2 zwrite, 4 uv animated, 0x10, 0x20
    VIColor32 emissive;                                 // 0x10
    int unknown14[3];
    int dirty;                                          // 0x20
    int unknown24[3];
    VIMaterialLayer layers[3];                          // 0x30
    VIMaterial();

    int SetZWrite(int on);
    int SetLayerTextureLODBias(int layer, float bias);
    int SetZTest(int on);
    int SetDither(int on);
    int SetTessellate(int on);
    int SetEmissiveColor(const VIColor32 &c);
    int GetLayerTexture(int layer);
    int SetLayerColor(int layer, const VIColor32 &c);
    VIColor32 GetLayerColor(int layer) const;
    int SetLayerModulate(int layer, int on);
    int SetLayerBlendMode(int layer, VIAlphaBlendMode mode);
    int GetLayerBlendMode(int layer);
    int SetLayerUVTransform(int layer, const VIMatrix33 &m);
    int SetLayerUVRate(int layer, const VIVect2 &rate);
} __attribute__((aligned(16)));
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
    int parent;                                         // 0x00
    int firstChild;                                     // 0x04: -1 when the node is a leaf
    int nextSibling;                                    // 0x08
    int unknownC[9];
    VIMatrix44 m30;
    VIVect3 fixScale;                                   // 0x70
    int unknown7C[9];
    VIMatrix44 mA0;
    int unknownE0[8];
};
struct VISceneDisplayElem { int unknown[3]; };

class VIXMLCallbackData;

// VIList element; only the size is known.
class VIScene {
public:
    struct VISceneOccup { int unknown[6]; };
    long GetTime();
};

#endif

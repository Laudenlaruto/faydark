// VIHSprite: the constructor. The classes are partial.
#define VIMATRIX44_CTOR
#define VIQUAT_SET
#include "vimath.h"
#include "vicontainers.h"

class VISprite {
public:
    VISprite();
    virtual ~VISprite();

    int unknown0[13];
    int type;                   // 0x34
    int unknown38;
    // The table is at 0x3C.
};

// A place, a turn and a size.
struct VIHSpriteFrame {
    VIHSpriteFrame() { rotation.x = 0.0f; rotation.y = 0.0f; rotation.z = 0.0f; rotation.w = 1.0f; scale = 1.0f; position.Set(0.0f, 0.0f, 0.0f); }

    VIQuat rotation;            // 0x00
    float scale;                // 0x10
    VIVect3 position;           // 0x14
};

struct VIHSpriteNode {
    int parent;                 // 0x00
    int child;                  // 0x04: the first one
    int next;                   // 0x08: of the same parent
    int level;
    VIHSpriteFrame frame;       // 0x10: as it moves, in its parent
    VIMatrix44 place __attribute__((aligned(16)));      // 0x30: in the sprite
    VIVect3 size;               // 0x70
    VIHSpriteFrame bindPlace;   // 0x7C: in the sprite, as it was modelled
    VIMatrix44 fromBind __attribute__((aligned(16)));   // 0xA0
    VIHSpriteFrame bind;        // 0xE0: in its parent
};

struct VIHSpriteAttachment {
    int sprite;                 // 0x00
    int node;                   // 0x04: -1: the sprite itself has the weights of the nodes
};

struct VIHSpritePlay {
    int unknown0[24];
};

struct VIHSpritePlayNode { int unknown; };
struct VIHSpriteTrigger { int unknown; };

struct VIHSpriteUnknownA8 {
    VIHSpriteUnknownA8() { count = 0; }

    int count;
    int unknown4[3];
};

class VIHSprite : public VISprite {
public:
    VIHSprite();
    virtual ~VIHSprite();

    VIVector<VIHSpriteNode> nodes;      // 0x040
    VIVector<VIMatrix44> blends;        // 0x04C
    VIArray<VIHSpriteTrigger> triggers; // 0x058
    VIPool<VIHSpriteAttachment> attachments;    // 0x060
    VIPool<VIHSpritePlay> plays;        // 0x078
    VIPool<VIHSpritePlayNode> playNodes;        // 0x090
    VIHSpriteUnknownA8 unknownA8;
    long time;                          // 0x0B8
    long centerTime;                    // 0x0C0
    long processTime;                   // 0x0C8
    float centerScale;                  // 0x0D0
    VIVect3 centers[2];                 // 0x0D4
    VIHSpriteFrame frames[2];           // 0x0EC
    int unknown12C;
    long unknown130;
    int unknown138[2];
    VIMatrix44 center;                  // 0x140
    int unknown180;
    int unknown184;
};

VIHSprite::VIHSprite()
{
    type = 4;
    centerScale = 1.0f;
    centers[1].Set(0.0f, 0.0f, 0.0f);
    frames[1].rotation.Set(0.0f, 0.0f, 0.0f, 1.0f);
    frames[1].scale = centerScale;
    frames[1].position.Set(0.0f, 0.0f, 0.0f);
    unknown180 = -1;
    unknown184 = -1;
    centers[0] = centers[1];
    frames[0] = frames[1];
    unknown12C = 0;
    unknown130 = 0;
    time = -1;
    centerTime = -1;
    processTime = -1;
}

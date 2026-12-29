// The instances of the containers that make matrices: retail has the constructor of VIMatrix44 expanded in them.
#define VIMATRIX44_CTOR
#include "vimath.h"
#include "vicontainers.h"

// A place, a turn and a size.
struct VIHSpriteFrame {
    VIHSpriteFrame()
    {
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 0.0f;
        rotation.w = 1.0f;
        scale = 1.0f;
        position.Set(0.0f, 0.0f, 0.0f);
    }

    VIQuat rotation;            // 0x00
    float scale;                // 0x10
    VIVect3 position;           // 0x14
};

struct VIHSpriteNode {
    VIHSpriteNode()
    {
        parent = -1;
        child = -1;
        next = -1;
        fC = 0;
    }

    int parent;                 // 0x00
    int child;                  // 0x04
    int next;                   // 0x08
    int fC;
    VIHSpriteFrame f10;
    VIMatrix44 f30 __attribute__((aligned(16)));
    VIVect3 f70;
    VIHSpriteFrame f7C;
    VIMatrix44 fA0 __attribute__((aligned(16)));
    VIHSpriteFrame fE0;
};

struct VIRadialFloraInst {
    VIMatrix44 matrix;          // 0x00
    VIVect4 place;              // 0x40
    int unknown50[4];
};

template int VIVector<VIMatrix44>::Add();
template int VIVector<VIHSpriteNode>::Add();
template int VIArray<VIRadialFloraInst>::Allocate();

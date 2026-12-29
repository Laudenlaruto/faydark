// VICSprite: the place of a slot in the world. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

class VIScene {
public:
    int GetActorTransform(int actor, VIMatrix44 &transform);
};

enum VICSpriteNodeID { VICSPRITE_NODE_FIRST };

class VIHSprite {
public:
    int CalcNodeTransform(int node, VIMatrix44 &world, VIScene &scene, VIMatrix44 &result);
};

class VICSprite : public VIHSprite {
public:
    int CalcSlotWorldTransform(VICSpriteNodeID slot, int actor, VIScene &scene, VIMatrix44 &result);

    int unknown0[964];
    int slotNodes[1];           // 0xF14: -1: this body has no such node
};

int VICSprite::CalcSlotWorldTransform(VICSpriteNodeID slot, int actor, VIScene &scene, VIMatrix44 &result)
{
    VIMatrix44 world;
    if (slotNodes[slot] != -1) {
        scene.GetActorTransform(actor, world);
        CalcNodeTransform(slotNodes[slot], world, scene, result);
    } else {
        scene.GetActorTransform(actor, result);
    }
    return 0;
}

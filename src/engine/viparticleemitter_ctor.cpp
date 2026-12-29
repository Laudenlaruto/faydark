// VIParticleEmitter: the constructor. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

class VILNode {
public:
    VILNode();

    int unknown0[4];
};

class VILList {
public:
    VILList();

    int unknown0[3];
};

class VIParticleAttributes {
public:
    VIParticleAttributes();

    int unknown0[182];
};

class VIParticleEmitter : public VILNode {
public:
    VIParticleEmitter();

    VIVect3 position;               // 0x010
    VIVect3 lastPosition;           // 0x01C
    VIMatrix33 orientation;         // 0x028
    float unknown4C;
    int unknown50;
    int unknown54;
    VIMatrix44 space __attribute__((aligned(16)));  // 0x060
    VILList particles;              // 0x0A0
    int unknownAC;
    VILList unknownB0;
    VIParticleAttributes attributes;    // 0x0BC
    VIBBox box;                     // 0x394
    VIBBox staticBox;               // 0x3AC
    VIVect3 unknown3C4;
    int unknown3D0;
    int placed;                     // 0x3D4
    int unknown3D8;
};

VIParticleEmitter::VIParticleEmitter()
{
    unknown50 = 0;
    unknown54 = 0;
    unknownAC = 0;
    unknown4C = 0.0f;
    orientation.Identity();
    position = VIVect3(0.0f, 0.0f, 0.0f);
    lastPosition = VIVect3(0.0f, 0.0f, 0.0f);
    placed = 0;
    unknown3D8 = 0;
    space.Identity();
}

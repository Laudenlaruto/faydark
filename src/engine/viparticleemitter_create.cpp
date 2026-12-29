// VIParticleEmitter: starting one, and the space it can reach. The classes are partial.
#define VIBBOX_COPY
#include "vimath.h"
#include "viparticle.h"

class VILNode {
public:
    VILNode *next;
    VILNode *previous;
    int unknown8;
    int unknownC;
};

class VILList {
public:
    void AddTail(VILNode *node);

    VILNode *head, *tail, *last;
};

class VIParticleDefinition;

class VIParticleSystem {
public:
    int unknown0[13];
    VILList emitters;           // 0x34
};

class VIParticleEmitter : public VILNode {
public:
    int Create(VIParticleSystem *newSystem, VIParticleDefinition *newDefinition);
    void Destroy();
    void RecomputeStaticBBox();
    VIBBox StaticBounds() const;

    VIVect3 location;           // 0x010
    VIVect3 velocity;           // 0x01C
    VIMatrix33 direction;       // 0x028
    int f4C;                    // 0x04C
    VIParticleSystem *system;   // 0x050
    VIParticleDefinition *definition;   // 0x054
    int unknown58[2];
    VIMatrix44 space;           // 0x060
    int unknownA0[3];
    int count;                  // 0x0AC
    int unknownB0[3];
    VIParticleAttributes attributes;    // 0x0BC
    int f390;                   // 0x390
    VIBBox bounds;              // 0x394
    VIVect3 f3AC;               // 0x3AC
    VIVect3 f3B8;               // 0x3B8
    int unknown3C4[4];
    int f3D4;                   // 0x3D4
    int f3D8;                   // 0x3D8
};

int VIParticleEmitter::Create(VIParticleSystem *newSystem, VIParticleDefinition *newDefinition)
{
    Destroy();
    system = newSystem;
    definition = newDefinition;
    f390 = 0;
    count = 0;
    f4C = 0;
    direction.Identity();
    space.Identity();
    location = VIVect3(0.0f, 0.0f, 0.0f);
    velocity = VIVect3(0.0f, 0.0f, 0.0f);
    f3D4 = 0;
    f3D8 = 0;
    system->emitters.AddTail(this);
    attributes = *(VIParticleAttributes *)definition;
    RecomputeStaticBBox();
    f3AC.Set(0.0f, 0.0f, 0.0f);
    f3B8.Set(0.0f, 0.0f, 0.0f);
    return 0;
}

VIBBox VIParticleEmitter::StaticBounds() const
{
    VIBBox result;
    VIVect3 corners[8];
    bounds.Store(corners);
    for (int i = 0; i < 8; i++) {
        corners[i] = corners[i] * direction;
        corners[i] += location;
        result.Bound(i == 0, corners[i]);
    }
    return result;
}

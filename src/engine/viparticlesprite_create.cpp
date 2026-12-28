// VIParticleSprite: Create. The classes are partial.
#include "vimath.h"

class VIParticleDefinition;

class VIParticleSystem {
public:
    VIParticleDefinition *ParticleDefinition(int index);
    int ShareParticleDefinition(int index);

    int unknown0[24];
};

class VIParticleEmitter {
public:
    int Create(VIParticleSystem *system, VIParticleDefinition *definition);
    VIBBox StaticBounds() const;

    int unknown0[248];
};

class VIScene {
public:
    char pad0[1352];
    VIParticleSystem particles; // 0x548
};

class VIParticleSprite {
public:
    int Create(int newDefinition, VIScene &scene);

    int unknown0[2];
    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    int unknown30[4];
    int definition;             // 0x40
    int unknown44[3];
    VIParticleEmitter emitter;  // 0x50
};

int VIParticleSprite::Create(int newDefinition, VIScene &scene)
{
    VIParticleSystem *system = &scene.particles;
    if (!system)
        return -1;
    if (emitter.Create(system, system->ParticleDefinition(newDefinition)) < 0)
        return -1;
    bounds = emitter.StaticBounds();
    sphere.Init(bounds);
    definition = newDefinition;
    system->ShareParticleDefinition(newDefinition);
    return 0;
}

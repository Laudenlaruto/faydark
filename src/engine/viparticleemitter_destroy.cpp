// VIParticleEmitter and VIParticleSystem: emptying them. The classes are partial.
#include "vicontainers.h"

class VIVect3 {
public:
    VIVect3() { x = 0.0f; y = 0.0f; z = 0.0f; }
    VIVect3 &operator=(const VIVect3 &v) { x = v.x; y = v.y; z = v.z; return *this; }

    float x, y, z;
};

class VIBBox {
public:
    VIBBox(const VIVect3 &a, const VIVect3 &b) { min = a; max = b; }

    VIVect3 min, max;
};

class VIMatrix44 {
public:
    void Identity();

    float m[4][4];
};

class VIDictionary;
class VIParticleDefinition;

class VILNode {
public:
    void Remove();

    VILNode *next;              // 0x00
    VILNode *previous;          // 0x04
};

class VILList {
public:
    void AddTail(VILNode *node);
    VILNode *RemHead();

    VILNode *head;              // 0x00
    VILNode *tail;
    VILNode *tailPrevious;
};


class VIParticleSystem {
public:
    void Purge();
    int ReleaseParticleDefinition(int definition, VIDictionary &dictionary);
    int ReleaseAllParticleDefinitions(VIDictionary &dictionary);

    char pad0[52];
    VILList emitters;           // 0x34
    VILList freeParticles;      // 0x40
    char pad4C[84 - 76];
    VIPool<VIParticleDefinition *> definitions; // 0x54
};

class VIParticleEmitter : public VILNode {
public:
    void Destroy();
    VIBBox DynamicBounds() const;
    void UnlinkAllMotifBlenders();

    char pad8[80 - 8];
    VIParticleSystem *system;   // 0x050
    int f54;                    // 0x054
    char pad58[96 - 88];
    VIMatrix44 transform;       // 0x060
    VILList particles;          // 0x0A0
    int particleCount;          // 0x0AC
    char padB0[940 - 176];
    VIVect3 low;                // 0x3AC
    VIVect3 high;               // 0x3B8
};

void VIParticleEmitter::Destroy()
{
    if (system) {
        Remove();
        VILNode *particle;
        while ((particle = particles.RemHead()) != 0)
            system->freeParticles.AddTail(particle);
        system = 0;
        f54 = 0;
        particleCount = 0;
        transform.Identity();
    }
    UnlinkAllMotifBlenders();
}

VIBBox VIParticleEmitter::DynamicBounds() const
{
    return VIBBox(low, high);
}

void VIParticleSystem::Purge()
{
    for (VIParticleEmitter *emitter = (VIParticleEmitter *)emitters.head; emitter->next; emitter = (VIParticleEmitter *)emitter->next) {
        VILNode *particle;
        while ((particle = emitter->particles.RemHead()) != 0)
            emitter->system->freeParticles.AddTail(particle);
        emitter->particleCount = 0;
    }
}

int VIParticleSystem::ReleaseAllParticleDefinitions(VIDictionary &dictionary)
{
    int i;
    while ((i = definitions.Begin()) != definitions.End())
        ReleaseParticleDefinition(i, dictionary);
    definitions.Clear();
    return 0;
}

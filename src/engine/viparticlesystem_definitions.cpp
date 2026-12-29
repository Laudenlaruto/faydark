// VIParticleSystem: making a definition, and clearing. The classes are partial.
#include "vicontainers.h"

void *operator new(unsigned int size) throw();

class VIDictionary;
class VIRaster;

class VIMaterial {
public:
    int SetLayerTexture(int layer, int surface, VIRaster &raster, VIDictionary &dictionary);
};

class VIRaster {
public:
    VIMaterial *Material(int index);
    int ReleaseMaterial(int index, VIDictionary &dictionary);
};

class VIResource {
public:
    VIResource() { users = 0; id = 0; }
    int AddUser() { return ++users; }
    int Release() { return --users; }

    unsigned int id;            // 0x00: in the dictionary, 0 for none
    int users;                  // 0x04
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

class VIParticleMotif;
class VIParticleSystem;

class VILNode {
public:
    VILNode *next, *previous;
};

class VILList {
public:
    void Init();
    void AddTail(VILNode *node);

    VILNode *head, *tail, *last;
};

class VIParticleDefinitionEx {
public:
    VIParticleDefinitionEx();
    ~VIParticleDefinitionEx();
    VIParticleMotif *FirstMotif() const;
    void DestroyMotif(VIParticleMotif *motif);

    char pad0[748];
    int blendMode;              // 0x2EC
    int zWrite;                 // 0x2F0
    int zTest;                  // 0x2F4
    int f2F8;
};

class VIParticleDefinition : public VIParticleDefinitionEx, public VIResource {
public:
    VIParticleDefinition()
    {
        zWrite = 0;
        zTest = 1;
        f30C = -1;
        material = -1;
        f2F8 = 1;
        blendMode = 0;
        raster = 0;
    }
    int Create(VIRaster &newRaster);

    VIRaster *raster;           // 0x304
    int material;               // 0x308
    int f30C;
};

struct VIParticle : public VILNode {
    char pad8[104 - 8];
};

class VIParticleEmitter : public VILNode {
public:
    char pad8[80 - 8];
    VIParticleSystem *system;   // 0x50
    VIParticleDefinition *definition;   // 0x54
    char pad58[160 - 88];
    VILList particles;          // 0xA0
    int count;                  // 0xAC
};

class VIParticleSystem {
public:
    int Clear(VIDictionary &dictionary);
    int CreateParticleDefinition(int use);
    int ReleaseParticleDefinition(int index, VIDictionary &dictionary);
    int ReleaseAllParticleDefinitions(VIDictionary &dictionary);

    VIRaster *raster;           // 0x00
    char pad4[52 - 4];
    VILList emitters;           // 0x34
    VILList unused;             // 0x40
    int particleCount;          // 0x4C
    VIParticle *particles;      // 0x50
    VIPool<VIParticleDefinition *> definitions; // 0x54
};

int VIParticleSystem::Clear(VIDictionary &dictionary)
{
    for (VIParticleEmitter *emitter = (VIParticleEmitter *)emitters.head; emitter->next; emitter = (VIParticleEmitter *)emitter->next) {
        if (emitter->system) {
            emitter->particles.Init();
            emitter->count = 0;
            emitter->system = 0;
            emitter->definition = 0;
        }
    }
    emitters.Init();
    unused.Init();
    for (int i = 0; i < particleCount; i++)
        unused.AddTail(&particles[i]);
    ReleaseAllParticleDefinitions(dictionary);
    if (particles) {
        delete[] particles;
        particles = 0;
    }
    particleCount = 0;
    return 0;
}

#ifdef NONMATCHING
// 57/59: two stores of the constructor are the other way round.
int VIParticleSystem::CreateParticleDefinition(int use)
{
    VIParticleDefinition *definition = new VIParticleDefinition;
    if (!definition)
        return -1;
    if (definition->Create(*raster) < 0) {
        delete definition;
        return -1;
    }
    if (use) {
        definition->AddUser();
    }
    return definitions.Add(definition);
}
#endif

#ifdef NONMATCHING
// 53/77: retail keeps the raster in the register of the system.
int VIParticleSystem::ReleaseParticleDefinition(int index, VIDictionary &dictionary)
{
    VIParticleDefinition *definition = definitions[index];
    if (definition->Release() <= 0) {
        if (definition->id)
            dictionary.Remove(*definition);
        if (definition->material != -1) {
            VIRaster &target = *raster;
            target.Material(definition->material)->SetLayerTexture(0, -1, target, dictionary);
            target.ReleaseMaterial(definition->material, dictionary);
        }
        while (VIParticleMotif *motif = definition->FirstMotif())
            definition->DestroyMotif(motif);
        delete definition;
        if (definitions.Erase(index) < 0)
            return -1;
    }
    return 0;
}
#endif

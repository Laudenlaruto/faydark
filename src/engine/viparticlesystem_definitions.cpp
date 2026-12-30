// VIParticleSystem: making a definition, and clearing. The classes are partial.
#include "vicontainers.h"
#include "vilist.h"
#include "vidictionary.h"

void *operator new(unsigned int size) throw();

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

class VIParticleMotif;
class VIParticleSystem;

class VIParticleDefinitionEx {
public:
    enum BLENDMODE { BLEND0 };

    VIParticleDefinitionEx();
    ~VIParticleDefinitionEx();
    VIParticleMotif *FirstMotif() const;
    void DestroyMotif(VIParticleMotif *motif);

    char pad0[748];
    BLENDMODE blendMode;        // 0x2EC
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
        blendMode = BLEND0;
        raster = 0;
    }
    int Create(VIRaster &newRaster);
    void Destroy(VIRaster &fromRaster, VIDictionary &dictionary);
    bool HasId() const { return id != 0; }

    VIRaster *raster;           // 0x304
    int material;               // 0x308
    int f30C;
};

struct VIParticle : public VILNode {
    int unknown10[22];
};

class VIParticleEmitter : public VILNode {
public:
    int unknown10[16];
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

// Exact where ReleaseParticleDefinition has it inlined; on its own retail (0x010B87D0) copies the motif once more: not in config/decompiled.txt.
void VIParticleDefinition::Destroy(VIRaster &fromRaster, VIDictionary &dictionary)
{
    if (material != -1) {
        fromRaster.Material(material)->SetLayerTexture(0, -1, fromRaster, dictionary);
        fromRaster.ReleaseMaterial(material, dictionary);
    }
    while (VIParticleMotif *motif = FirstMotif())
        DestroyMotif(motif);
}

int VIParticleSystem::ReleaseParticleDefinition(int index, VIDictionary &dictionary)
{
    VIParticleDefinition *definition = definitions[index];
    if (definition->Release() <= 0) {
        if (definition->HasId())
            dictionary.Remove(*definition);
        definition->Destroy(*raster, dictionary);
        delete definition;
        if (definitions.Erase(index) < 0)
            return -1;
    }
    return 0;
}

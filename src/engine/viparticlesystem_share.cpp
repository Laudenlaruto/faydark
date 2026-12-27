// VIParticleSystem::ShareParticleDefinition. The classes are partial.

struct VIParticleDefinitionRefs {
    int unknown;
    int refs; // 0x4

    void AddRef() { refs++; }
};

struct VIParticleDefinitionShared {
    char pad0[0x2FC];
    VIParticleDefinitionRefs shared; // 0x2FC
};

struct VIParticleSystemEntry {
    VIParticleDefinitionShared *definition;
    int unknown[2];
};

struct VIParticleSystemEntries {
    VIParticleSystemEntry *data;

    VIParticleSystemEntry &operator[](int i) const { return data[i]; }
};

class VIParticleSystem {
public:
    int ShareParticleDefinition(int i);

    char pad0[0x5C];
    VIParticleSystemEntries entries; // 0x5C
};

int VIParticleSystem::ShareParticleDefinition(int i)
{
    VIParticleDefinitionRefs &r = entries[i].definition->shared;
    r.refs++;
    return 0;
}

// VIParticleEmitter: blending one of its definition's motifs. The classes are partial.

class VILNode {
public:
    void Remove();

    VILNode *next, *previous;   // 0x00
};

class VILList {
public:
    void AddTail(VILNode *node);

    int unknown[3];
};

struct VIMotif;

class VIParticleDefinitionEx {
public:
    VIMotif *FindMotif(unsigned int id) const;
};

class VIMotifBlender : public VILNode {
public:
    int unknown8[2];
    VIMotif *motif;             // 0x10
    float weight;               // 0x14
    int active;                 // 0x18
};

class VIParticleEmitter {
public:
    int LinkMotifBlender(unsigned int id, VIMotifBlender &blender);

    int unknown0[21];
    VIParticleDefinitionEx *definition; // 0x54
    int unknown58[22];
    VILList blenders;           // 0xB0
};

int VIParticleEmitter::LinkMotifBlender(unsigned int id, VIMotifBlender &blender)
{
    VIMotif *motif = definition->FindMotif(id);
    if (!motif)
        return -1;
    if (blender.motif)
        blender.Remove();
    blenders.AddTail(&blender);
    blender.motif = motif;
    blender.weight = 0.0f;
    blender.active = 1;
    return 0;
}

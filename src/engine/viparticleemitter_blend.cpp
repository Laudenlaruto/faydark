// VIParticleEmitter: Bounds and BlendMotifs. The classes are partial.
class VIVect3 {
public:
    VIVect3() { x = 0.0f; y = 0.0f; z = 0.0f; }
    VIVect3 &operator=(const VIVect3 &v) { x = v.x; y = v.y; z = v.z; return *this; }

    float x, y, z;
};

class VIBBox {
public:
    VIBBox() {}
    VIBBox(const VIBBox &box) { min = box.min; max = box.max; }
    void Union(const VIBBox &box);

    VIVect3 min;                // 0x00
    VIVect3 max;                // 0x0C
};

class VIParticleAttributes;

class VILNode {
public:
    VILNode *next, *previous;
    int unknown8[2];
};

struct VIParticleMotif {
    char pad0[712];
    float weight;               // 0x2C8
    int version;                // 0x2CC
};

struct VIParticleBlend : public VILNode {
    VIParticleMotif *motif;     // 0x10
    float weight;               // 0x14
    int changed;                // 0x18
};

class VIParticleDefinitionEx {
public:
    VIParticleMotif *FirstMotif() const;
    VIParticleMotif *NextMotif(VIParticleMotif *motif) const;
    void BlendMotifs(VIParticleAttributes *to);

    char pad0[716];
    int version;                // 0x2CC
};

class VIParticleEmitter {
public:
    void BlendMotifs();
    VIBBox Bounds() const;
    VIBBox StaticBounds() const;
    void RecomputeStaticBBox();

    char pad0[84];
    VIParticleDefinitionEx *definition; // 0x54
    char pad58[176 - 88];
    VIParticleBlend *blends;    // 0xB0
    char padB4[188 - 180];
    char attributes[912 - 188]; // 0xBC
    int version;                // 0x390
    char pad394[940 - 916];
    VIBBox box;                 // 0x3AC
};

// Again only when a weight or a motif is another.
void VIParticleEmitter::BlendMotifs()
{
    int newVersion = 0;
    int changed = 0;
    for (VIParticleMotif *motif = definition->FirstMotif(); motif; motif = definition->NextMotif(motif))
        motif->weight = 0;
    for (VIParticleBlend *blend = blends; blend->next; blend = (VIParticleBlend *)blend->next) {
        if (blend->changed) {
            blend->changed = 0;
            changed = 1;
        }
        blend->motif->weight = blend->weight;
        if (blend->weight != 0.0f)
            newVersion += blend->motif->version;
    }
    newVersion += definition->version;
    if (changed || newVersion != version) {
        definition->BlendMotifs((VIParticleAttributes *)attributes);
        RecomputeStaticBBox();
        version = newVersion;
    }
}

VIBBox VIParticleEmitter::Bounds() const
{
    VIBBox bounds = StaticBounds();
    bounds.Union(box);
    return bounds;
}

// VIParticleDefinitionEx: copying a definition, and mixing its motifs into its attributes. The classes are partial.
#include "vimath.h"
#include "vicontainers.h"

void *operator new(unsigned int size) throw();
extern "C" unsigned int VIHashResourceID(const char *name);

extern const char D_011D44B0[]; // ""

struct VIColor32F {
    float r, g, b, a;
};

class VIParticleAttributes {
public:
    VIParticleAttributes();

    float friction;             // 0x000
    float birthrate;            // 0x004
    float birthrateVar;         // 0x008
    float lifespan;             // 0x00C
    float lifespanVar;          // 0x010
    float velocity;             // 0x014
    float velocityVar;          // 0x018
    VIVect3 unknown1C;          // 0x01C
    float startSize;            // 0x028
    float startSizeVar;         // 0x02C
    float endSize;              // 0x030
    float endSizeVar;           // 0x034
    VIColor32F gradient[32];    // 0x038
    VIColor32F startColorVar;   // 0x238
    VIColor32F endColorVar;     // 0x248
    float inheritVelocity;      // 0x258
    float deltaSpawn;           // 0x25C
    float gradientRepeat;       // 0x260
    VIVect3 innerOffset;        // 0x264
    VIVect3 innerHprVar;        // 0x270
    VIVect3 outerOffset;        // 0x27C
    VIVect3 outerHprVar;        // 0x288
    VIVect3 nozzleAxis;         // 0x294
    VIVect3 nozzleHprVar;       // 0x2A0
    int innerOffsetSet;         // 0x2AC: it is not zero
    int innerHprVarSet;         // 0x2B0
    int outerOffsetSet;         // 0x2B4
    int outerHprVarSet;         // 0x2B8
    int nozzleHprVarSet;        // 0x2BC
    VIVect3 *pattern;           // 0x2C0
    int patternSize;            // 0x2C4
    float weight;               // 0x2C8: of a motif
    int changed;                // 0x2CC
    float gravity;              // 0x2D0
};

class VIParticleMotif : public VIParticleAttributes {
public:
    VIParticleMotif() { name[0] = D_011D44B0[0]; nameHash = VIHashResourceID(D_011D44B0); }

    char name[32];              // 0x2D4
    unsigned int nameHash;      // 0x2F4
};

class VIParticleDefinitionEx : public VIParticleAttributes {
public:
    enum BLENDMODE { BLEND0 };
    enum TEXTURES { TEXTURES0 };

    void BlendMotifs(VIParticleAttributes *out);
    void DuplicateEx(VIParticleDefinitionEx *copy) const;
    void DestroyMotif(VIParticleMotif *motif);
    VIParticleMotif *CreateMotif();
    VIParticleMotif *FirstMotif() const;
    VIParticleMotif *NextMotif(VIParticleMotif *motif) const;

    VIPool<VIParticleMotif *> motifs;   // 0x2D4
    BLENDMODE blendMode;        // 0x2EC
    int zWrite;                 // 0x2F0
    int zTest;                  // 0x2F4
    TEXTURES textureConfiguration; // 0x2F8: an enum, by the order of its copy
};

inline VIParticleMotif *VIParticleDefinitionEx::FirstMotif() const
{
    if (motifs.Size())
        return motifs[motifs.Begin()];
    return 0;
}

inline VIParticleMotif *VIParticleDefinitionEx::NextMotif(VIParticleMotif *motif) const
{
    for (int i = motifs.Begin(); i < motifs.End(); i = motifs.Next(i)) {
        if (motifs[i] == motif && motifs.Next(i) < motifs.End())
            return motifs[motifs.Next(i)];
    }
    return 0;
}

inline void VIParticleDefinitionEx::DestroyMotif(VIParticleMotif *motif)
{
    for (int i = motifs.Begin(); i < motifs.End(); i = motifs.Next(i)) {
        VIParticleMotif *other = motifs[i];
        if (other == motif) {
            motifs.Erase(i);
            if (other)
                delete other;
            return;
        }
    }
}

#define BLEND(f) out->f += (motif->f - f) * weight

void VIParticleDefinitionEx::BlendMotifs(VIParticleAttributes *out)
{
    *out = *this;
    for (VIParticleMotif *motif = FirstMotif(); motif; motif = NextMotif(motif)) {
        float weight = motif->weight;
        if (weight != 0.0f) {
            BLEND(friction);
            BLEND(birthrate);
            BLEND(birthrateVar);
            BLEND(lifespan);
            BLEND(lifespanVar);
            BLEND(velocity);
            BLEND(velocityVar);
            BLEND(unknown1C.x);
            BLEND(unknown1C.y);
            BLEND(unknown1C.z);
            BLEND(startSize);
            BLEND(startSizeVar);
            BLEND(endSize);
            BLEND(endSizeVar);
            BLEND(gravity);
            for (int i = 0; i < 32; i++) {
                BLEND(gradient[i].r);
                BLEND(gradient[i].g);
                BLEND(gradient[i].b);
                BLEND(gradient[i].a);
            }
            BLEND(startColorVar.r);
            BLEND(startColorVar.g);
            BLEND(startColorVar.b);
            BLEND(startColorVar.a);
            BLEND(endColorVar.r);
            BLEND(endColorVar.g);
            BLEND(endColorVar.b);
            BLEND(endColorVar.a);
            BLEND(inheritVelocity);
            BLEND(deltaSpawn);
            BLEND(gradientRepeat);
            BLEND(innerOffset.x);
            BLEND(innerOffset.y);
            BLEND(innerOffset.z);
            BLEND(innerHprVar.x);
            BLEND(innerHprVar.y);
            BLEND(innerHprVar.z);
            BLEND(outerOffset.x);
            BLEND(outerOffset.y);
            BLEND(outerOffset.z);
            BLEND(outerHprVar.x);
            BLEND(outerHprVar.y);
            BLEND(outerHprVar.z);
            BLEND(nozzleAxis.x);
            BLEND(nozzleAxis.y);
            BLEND(nozzleAxis.z);
            BLEND(nozzleHprVar.x);
            BLEND(nozzleHprVar.y);
            BLEND(nozzleHprVar.z);
        }
    }
    if (out->innerOffset.x != 0.0f || out->innerOffset.y != 0.0f || out->innerOffset.z != 0.0f)
        out->innerOffsetSet = 1;
    else
        out->innerOffsetSet = 0;
    if (out->innerHprVar.x != 0.0f || out->innerHprVar.y != 0.0f || out->innerHprVar.z != 0.0f)
        out->innerHprVarSet = 1;
    else
        out->innerHprVarSet = 0;
    if (out->outerOffset.x != 0.0f || out->outerOffset.y != 0.0f || out->outerOffset.z != 0.0f)
        out->outerOffsetSet = 1;
    else
        out->outerOffsetSet = 0;
    if (out->outerHprVar.x != 0.0f || out->outerHprVar.y != 0.0f || out->outerHprVar.z != 0.0f)
        out->outerHprVarSet = 1;
    else
        out->outerHprVarSet = 0;
    if (out->nozzleHprVar.x != 0.0f || out->nozzleHprVar.y != 0.0f || out->nozzleHprVar.z != 0.0f)
        out->nozzleHprVarSet = 1;
    else
        out->nozzleHprVarSet = 0;
}

void VIParticleDefinitionEx::DuplicateEx(VIParticleDefinitionEx *copy) const
{
    *(VIParticleAttributes *)copy = *this;
    copy->blendMode = blendMode;
    copy->zWrite = zWrite;
    copy->textureConfiguration = textureConfiguration;
    copy->zTest = zTest;
    VIParticleMotif *motif;
    while ((motif = copy->FirstMotif()) != 0)
        copy->DestroyMotif(motif);
    for (motif = FirstMotif(); motif; motif = NextMotif(motif)) {
        VIParticleMotif *added = new VIParticleMotif;
        *added = *motif;
        copy->motifs.Add(added);
    }
}

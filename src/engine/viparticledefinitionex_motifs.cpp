// VIParticleDefinitionEx: its list of motifs. The classes are partial.
#include "vicontainers.h"

struct VIParticleMotifLayout {
    char pad0[756];
    unsigned int id;            // 0x2F4
};

class VIParticleMotif : public VIParticleMotifLayout {
};

class VIParticleDefinitionEx {
public:
    void DestroyMotif(VIParticleMotif *motif);
    VIParticleMotif *FindMotif(unsigned int id) const;
    VIParticleMotif *NextMotif(VIParticleMotif *motif) const;

    char pad0[724];
    VIPool<VIParticleMotif *> motifs;   // 0x2D4
};

void VIParticleDefinitionEx::DestroyMotif(VIParticleMotif *motif)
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

VIParticleMotif *VIParticleDefinitionEx::FindMotif(unsigned int id) const
{
    for (int i = motifs.Begin(); i < motifs.End(); i = motifs.Next(i)) {
        if (id == motifs[i]->id)
            return motifs[i];
    }
    return 0;
}

VIParticleMotif *VIParticleDefinitionEx::NextMotif(VIParticleMotif *motif) const
{
    for (int i = motifs.Begin(); i < motifs.End(); i = motifs.Next(i)) {
        if (motifs[i] == motif && motifs.Next(i) < motifs.End())
            return motifs[motifs.Next(i)];
    }
    return 0;
}

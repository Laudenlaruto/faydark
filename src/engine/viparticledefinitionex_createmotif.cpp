// srs/VIParticleDefinitionEx: adding a new motif.

inline void *operator new(unsigned int, void *p) throw() { return p; }

extern const char D_011D44B0[]; // ""
extern "C" int VIHashResourceID(const char *name);

template <class T> class VIPool {
public:
    int Add(const T &item);

    int count, capacity;
    void *slots;
    int freeHead, head, tail;
};

class VIParticleAttributes {
public:
    VIParticleAttributes();

    char pad0[0x2D4];
};

class VIParticleMotif : public VIParticleAttributes {
public:
    VIParticleMotif() { name[0] = D_011D44B0[0]; hash = VIHashResourceID(D_011D44B0); }

    char name[0x20];                // 0x2D4
    int hash;                       // 0x2F4
};

class VIParticleDefinitionEx {
public:
    VIParticleMotif *CreateMotif();

    char pad0[0x2D4];
    VIPool<VIParticleMotif *> motifs; // 0x2D4
};

VIParticleMotif *VIParticleDefinitionEx::CreateMotif()
{
    VIParticleMotif *m = new (operator new(sizeof(VIParticleMotif))) VIParticleMotif;
    motifs.Add(m);
    return m;
}

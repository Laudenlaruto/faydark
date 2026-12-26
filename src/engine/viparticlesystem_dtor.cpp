// VIParticleSystem and VISpellEffectSystem destructors.

class VIParticleDefinition;
class VISpellEffect;

template <class T>
class VIPool {
public:
    ~VIPool();

    char pad[4];
};

class VILList {
public:
    ~VILList();

    char pad[0xC];
};

class VIParticleSystem {
public:
    ~VIParticleSystem();

    char pad0[0x34];
    VILList mList0;
    VILList mList1;
    char pad4C[8];
    VIPool<VIParticleDefinition *> mPool;
};

class VISpellEffectSystem {
public:
    ~VISpellEffectSystem();

    char pad0[0x64];
    VILList mList0;
    VILList mList1;
    char pad7C[0x3DC];
    VIPool<VISpellEffect *> mPool;
};

VIParticleSystem::~VIParticleSystem()
{
}

VISpellEffectSystem::~VISpellEffectSystem()
{
}

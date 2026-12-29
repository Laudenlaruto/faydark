// VIParticleSystem and VISpellEffectSystem destructors.
#include "vilist.h"

class VIParticleDefinition;
class VISpellEffect;

template <class T>
class VIPool {
public:
    ~VIPool();

    char pad[4];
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

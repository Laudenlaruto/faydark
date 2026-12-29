// srs/VISpellEffectSystem: dropping a reference to a spell effect.
#include "vidictionary.h"

class VISpellEffect : public VIResource {
public:
    ~VISpellEffect();
    int Destroy();
};

class VISpellEffectSystem {
public:
    int ReleaseSpellEffect(int effect, VIDictionary &dictionary);

    char pad0[0x458];
    VIPool<VISpellEffect *> effects; // 0x458
};

int VISpellEffectSystem::ReleaseSpellEffect(int effect, VIDictionary &dictionary)
{
    VIPool<VISpellEffect *> &pool = effects;
    VISpellEffect *e = pool[effect];
    if (--e->users <= 0) {
        if (e->id)
            dictionary.Remove(*e);
        if (e->Destroy() < 0)
            return -1;
        delete e;
        if (pool.Erase(effect) < 0)
            return -1;
    }
    return 0;
}

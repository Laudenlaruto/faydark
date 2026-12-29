// srs/VISpellEffectSystem: dropping a reference to every spell effect.
#include "vidictionary.h"

class VISpellEffect : public VIResource {
public:
    ~VISpellEffect();
    int Destroy();
};

class VISpellEffectSystem {
public:
    int ReleaseAllSpellEffects(VIDictionary &dictionary);

    char pad0[0x458];
    VIPool<VISpellEffect *> effects; // 0x458
};

int VISpellEffectSystem::ReleaseAllSpellEffects(VIDictionary &dictionary)
{
    int i;
    while ((i = effects.Begin()) != effects.End()) {
        VISpellEffect *e = effects[i];
        if (--e->users <= 0) {
            if (e->id)
                dictionary.Remove(*e);
            if (e->Destroy() < 0)
                continue;
            delete e;
            effects.Erase(i);
        }
    }
    effects.Clear();
    return 0;
}

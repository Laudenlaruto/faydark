// srs/VISpellEffectSystem: dropping a reference to a spell effect.

class VIResource {
public:
    int id;                         // 0x00
    int refCount;                   // 0x04
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

template <class T> class VIPool {
public:
    struct Slot { T item; int next, prev; };
    T &operator[](int i) const { return slots[i].item; }
    int Erase(int i);

    int count;                      // 0x00
    int capacity;                   // 0x04
    Slot *slots;                    // 0x08
    int freeHead, head, tail;
};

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
    if (--e->refCount <= 0) {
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

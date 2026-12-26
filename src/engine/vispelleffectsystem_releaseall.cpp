// srs/VISpellEffectSystem: dropping a reference to every spell effect.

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
    int Begin() const;
    int End() const;
    int Clear();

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
    int ReleaseAllSpellEffects(VIDictionary &dictionary);

    char pad0[0x458];
    VIPool<VISpellEffect *> effects; // 0x458
};

int VISpellEffectSystem::ReleaseAllSpellEffects(VIDictionary &dictionary)
{
    int i;
    while ((i = effects.Begin()) != effects.End()) {
        VISpellEffect *e = effects[i];
        if (--e->refCount <= 0) {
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

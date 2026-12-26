// srs/VISpellEffectSystem: creating a spell effect.

inline void *operator new(unsigned int, void *p) throw() { return p; }

template <class T> class VIPool {
public:
    struct Slot { T item; int next, prev; };
    T &operator[](int i) const { return slots[i].item; }
    int Add(const T &item);

    int count, capacity;
    Slot *slots;
    int freeHead, head, tail;
};

class VIScene;

class VISpellEffect {
public:
    VISpellEffect();
    ~VISpellEffect();
    int Create(VIScene *scene);

    int id;                         // 0x00
    int refCount;                   // 0x04
    char pad8[0x30 - 8];
};

class VISpellEffectSystem {
public:
    int CreateSpellEffect(int reference);

    VIScene *scene;                 // 0x00
    char pad4[0x458 - 4];
    VIPool<VISpellEffect *> effects; // 0x458
};

int VISpellEffectSystem::CreateSpellEffect(int reference)
{
    VISpellEffect *e = new (operator new(sizeof(VISpellEffect))) VISpellEffect;
    if (!e)
        return -1;
    if (e->Create(scene) < 0) {
        delete e;
        return -1;
    }
    if (reference)
        e->refCount++;
    return effects.Add(e);
}

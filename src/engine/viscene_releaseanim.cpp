// srs/VIScene: dropping a reference to an animation.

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

class VIHSpriteAnim : public VIResource {
public:
    ~VIHSpriteAnim();
};

class VIScene {
public:
    int ReleaseAnimation(int animation);

    char pad0[0x3FC];
    VIPool<VIHSpriteAnim *> animations; // 0x3FC
    char pad414[0x4B98 - 0x414];
    VIDictionary *dictionary;       // 0x4B98
};

int VIScene::ReleaseAnimation(int animation)
{
    VIPool<VIHSpriteAnim *> &pool = animations;
    VIHSpriteAnim *a = pool[animation];
    if (--a->refCount <= 0) {
        if (a->id && dictionary->Remove(*a) < 0)
            return -1;
        delete a;
        if (pool.Erase(animation) < 0)
            return -1;
    }
    return 0;
}

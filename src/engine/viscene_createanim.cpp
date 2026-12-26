// srs/VIScene: adding an empty animation.

inline void *operator new(unsigned int, void *p) throw() { return p; }

template <class T> class VIPool {
public:
    struct Slot { T item; int next, prev; };
    int Add(const T &item);
    int Begin() const;
    int End() const;
    int Clear();

    int count, capacity;
    Slot *slots;
    int freeHead, head, tail;
};

class VIHSpriteAnim {
public:
    VIHSpriteAnim();

    int id;                         // 0x00
    int refCount;                   // 0x04
    char pad8[0x38 - 8];
};

class VIScene {
public:
    int CreateAnimation(int reference);

    char pad0[0x3FC];
    VIPool<VIHSpriteAnim *> animations; // 0x3FC
};

int VIScene::CreateAnimation(int reference)
{
    VIHSpriteAnim *a = new (operator new(sizeof(VIHSpriteAnim))) VIHSpriteAnim;
    int index = animations.Add(a);
    if (index < 0)
        return -1;
    if (reference)
        a->refCount++;
    return index;
}

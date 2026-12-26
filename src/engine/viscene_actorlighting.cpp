// srs/VIScene: giving an actor a static lighting.

template <class T> class VIPool {
public:
    struct Slot { T item; int next, prev; };
    T &operator[](int i) const { return slots[i].item; }

    int count, capacity;
    Slot *slots;
    int freeHead, head, tail;
};

class VIStaticLighting {
public:
    int id;                         // 0x00
    int refCount;                   // 0x04
};

class VIActor {
public:
    char pad0[0x6C];
    int lighting;                   // 0x6C
};

class VIScene {
public:
    int SetActorLighting(int actor, int lighting);
    int ReleaseStaticLighting(int lighting);

    char pad0[0x42C];
    VIPool<VIStaticLighting *> lightings; // 0x42C
};

int VIScene::SetActorLighting(int actor, int lighting)
{
    VIActor *a = (VIActor *)actor;
    if (a->lighting != -1)
        ReleaseStaticLighting(a->lighting);
    a->lighting = lighting;
    if (lighting != -1)
        lightings[lighting]->refCount++;
    return 0;
}

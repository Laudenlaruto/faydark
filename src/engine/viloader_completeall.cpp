// srs/VILoader: finishing and releasing the loader's transactions.

class VIScene;

template <class T> class VIPool {
public:
    struct Slot { T item; int next, prev; };
    T &operator[](int i) const { return slots[i].item; }
    int Begin() const;
    int Next(int i) const;
    int End() const;

    int count;                      // 0x00
    int capacity;                   // 0x04
    Slot *slots;                    // 0x08
    int freeHead, head, tail;
};

struct VILoaderTrans {
    int state;                      // 0x00
    char pad4[0x30 - 4];
};

class VILoader {
public:
    int CompleteAll(VIScene &scene);
    int ReleaseAllComplete(VIScene &scene);
    int Process(VIScene &scene);
    int Release(int transaction, VIScene &scene);

    char pad0[0x680];
    int current;                    // 0x680
    VIPool<VILoaderTrans> transactions; // 0x684
    char pad69c[0x6B0 - 0x69C];
    void (*callback)(void *);       // 0x6B0
    void *callbackData;             // 0x6B4
};

int VILoader::CompleteAll(VIScene &scene)
{
    while (current != transactions.End()) {
        if (Process(scene) < 0)
            return -1;
        if (callback)
            callback(callbackData);
    }
    return 0;
}

int VILoader::ReleaseAllComplete(VIScene &scene)
{
    VIPool<VILoaderTrans> &pool = transactions;
    for (int i = pool.Begin(); i != pool.End();) {
        int next = pool.Next(i);
        if (pool[i].state == 3) {
            if (Release(i, scene) < 0)
                return -1;
        }
        i = next;
    }
    return 0;
}

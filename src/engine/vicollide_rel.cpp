// srs/VICollide: collision buffer release.

class VICollBuffer {
public:
    ~VICollBuffer();
    int unknown0;
    int refCount;                   // 0x04
};

template <class T> class VIPool {
public:
    struct Slot {
        T item;
        int next, prev;
    };
    int Erase(int i);
    T &operator[](int i) const { return slots[i].item; }
    int count, capacity;
    Slot *slots;
    int unknownC[3];
};

class VICollide {
public:
    int ReleaseCollBuffer(int i);

    char pad0[0x210];
    VIPool<VICollBuffer *> buffers; // 0x210
};

int VICollide::ReleaseCollBuffer(int i)
{
    VICollBuffer *b = buffers[i];
    if (--b->refCount <= 0) {
        if (buffers.Erase(i) < 0)
            return -1;
        delete b;
    }
    return 0;
}

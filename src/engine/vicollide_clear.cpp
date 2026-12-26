// srs/VICollide: releasing every collision buffer.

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

class VICollBuffer;

class VICollide {
public:
    int Clear();
    int ReleaseCollBuffer(int buffer);

    char pad0[0x210];
    VIPool<VICollBuffer *> buffers; // 0x210
};

int VICollide::Clear()
{
    VIPool<VICollBuffer *> &pool = buffers;
    for (int i = pool.Begin(); i != pool.End(); i = pool.Begin()) {
        if (ReleaseCollBuffer(i) < 0)
            return -1;
    }
    if (pool.Clear() < 0)
        return -1;
    return 0;
}

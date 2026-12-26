// srs/VIRaster: dropping a reference to a primitive buffer.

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

template <class T> class VIList {
public:
    int Add(const T &item);

    int count;                      // 0x00
    void *head, *tail;
};

class VIPrimBuffer : public VIResource {
public:
    char pad8[0x10 - 8];
    int frame;                      // 0x10
};

class VIRaster {
public:
    int ReleasePrimBuffer(int buffer, VIDictionary &dictionary);

    char pad0[0x45D8];
    int frame;                      // 0x45D8
    char pad45dc[0x4B78 - 0x45DC];
    VIPool<VIPrimBuffer *> buffers; // 0x4B78
    VIList<VIPrimBuffer *> released; // 0x4B90
};

int VIRaster::ReleasePrimBuffer(int buffer, VIDictionary &dictionary)
{
    VIPool<VIPrimBuffer *> &pool = buffers;
    VIPrimBuffer *b = pool[buffer];
    if (--b->refCount <= 0) {
        if (b->id && dictionary.Remove(*b) < 0)
            return -1;
        b->frame = frame;
        if (released.Add(b) < 0)
            return -1;
        if (pool.Erase(buffer) < 0)
            return -1;
    }
    return 0;
}

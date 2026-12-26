// srs/VIRaster: adding an empty primitive buffer.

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

class VIPrimBuffer {
public:
    VIPrimBuffer();

    int id;                         // 0x00
    int refCount;                   // 0x04
    char pad8[0x70 - 8];
};

class VIRaster {
public:
    int CreatePrimBuffer(int reference);

    char pad0[0x4B78];
    VIPool<VIPrimBuffer *> buffers; // 0x4B78
};

int VIRaster::CreatePrimBuffer(int reference)
{
    VIPrimBuffer *b = new (operator new(sizeof(VIPrimBuffer))) VIPrimBuffer;
    if (!b)
        return -1;
    int index = buffers.Add(b);
    if (index < 0)
        return -1;
    if (reference)
        b->refCount++;
    return index;
}

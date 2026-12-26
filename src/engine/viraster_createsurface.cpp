// srs/VIRaster: adding an empty surface.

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

class VISurface {
public:
    VISurface();

    int id;                         // 0x00
    int refCount;                   // 0x04
    char pad8[0x14 - 8];
    int index;                      // 0x14
    char pad18[0x13C - 0x18];
};

class VIRaster {
public:
    int CreateSurface(int reference);

    char pad0[0x4BB4];
    VIPool<VISurface *> surfaces;   // 0x4BB4
};

int VIRaster::CreateSurface(int reference)
{
    VISurface *s = new (operator new(sizeof(VISurface))) VISurface;
    if (!s)
        return -1;
    int index = surfaces.Add(s);
    if (index < 0)
        return -1;
    if (reference)
        s->refCount++;
    s->index = index;
    return index;
}

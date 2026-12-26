// srs/VIScene: adding an empty static lighting.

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

template <class T> class VIArray {
public:
    VIArray();

    int size;
    T *data;
};

class VIResource {
public:
    VIResource() { refCount = 0; id = 0; }

    int id;                         // 0x00
    int refCount;                   // 0x04
};

class VIStaticLighting : public VIResource {
public:
    VIArray<int> buffers;           // 0x08
};

class VIScene {
public:
    int CreateStaticLighting(int reference);

    char pad0[0x42C];
    VIPool<VIStaticLighting *> lightings; // 0x42C
};

int VIScene::CreateStaticLighting(int reference)
{
    VIStaticLighting *s = new (operator new(sizeof(VIStaticLighting))) VIStaticLighting;
    int index = lightings.Add(s);
    if (index < 0)
        return -1;
    if (reference)
        s->refCount++;
    return index;
}

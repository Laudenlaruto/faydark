// srs/VIRaster: dropping a reference to a font.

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

class VIRFont : public VIResource {
public:
    ~VIRFont();
};

class VIRaster {
public:
    int ReleaseFont(int font, VIDictionary &dictionary);

    char pad0[0x4C34];
    VIPool<VIRFont *> fonts;        // 0x4C34
};

int VIRaster::ReleaseFont(int font, VIDictionary &dictionary)
{
    VIPool<VIRFont *> &pool = fonts;
    VIRFont *f = pool[font];
    if (--f->refCount <= 0) {
        if (f->id && dictionary.Remove(*f) < 0)
            return -1;
        delete f;
        if (pool.Erase(font) < 0)
            return -1;
    }
    return 0;
}

// srs/VIScene: releasing a static lighting and an actor.

inline void *operator new(unsigned int, void *p) throw() { return p; }

class VIActor;
class VIRaster;

class VIResource {
public:
    int id;                         // 0x00
    int refCount;                   // 0x04
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

template <class T> class VIList {
public:
    int Erase(int it);

    char pad[0xC];
};

template <class T> class VIPool {
public:
    struct Slot { T item; int next, prev; };
    T &operator[](int i) const { return slots[i].item; }
    int Erase(int it);

    int count, capacity;
    Slot *slots;
    int freeHead, head, tail;
};

template <class T> class VIArray {
public:
    ~VIArray();

    int size;
    T *data;
};

class VIStaticLighting : public VIResource {
public:
    int ReleaseResources(VIRaster &raster, VIDictionary &dictionary);

    VIArray<int> buffers;           // 0x08
};

struct VISceneActorNode {
    char pad0[0x60];
    int sprite;                     // 0x60
    char pad64[8];
    int lighting;                   // 0x6C
};

class VIScene {
public:
    int ReleaseActor(int it);
    int RemoveActor(int it);
    int ReleaseSprite(int sprite);
    int ReleaseStaticLighting(int lighting);

    char pad0[0x3CC];
    VIList<VIActor> mActors;                    // 0x3CC
    char pad3D8[0x42C - 0x3D8];
    VIPool<VIStaticLighting *> mLightings;      // 0x42C
    char pad444[0x4B98 - 0x444];
    VIDictionary *mDictionary;                  // 0x4B98
    VIRaster *mRaster;                          // 0x4B9C
};

// One user less; the last one takes the lighting's resources with it.
int VIScene::ReleaseStaticLighting(int it)
{
    VIPool<VIStaticLighting *> &pool = mLightings;
    VIStaticLighting *lighting = pool[it];
    if (--lighting->refCount <= 0) {
        if (lighting->ReleaseResources(*mRaster, *mDictionary) < 0)
            return -1;
        if (lighting->id && mDictionary->Remove(*lighting) < 0)
            return -1;
        delete lighting;
        if (pool.Erase(it) < 0)
            return -1;
    }
    return 0;
}

int VIScene::ReleaseActor(int it)
{
    if (RemoveActor(it) < 0)
        return -1;
    VISceneActorNode *node = (VISceneActorNode *)it;
    if (node->sprite != -1 && ReleaseSprite(node->sprite) < 0)
        return -1;
    if (node->lighting != -1) {
        if (ReleaseStaticLighting(node->lighting) < 0)
            return -1;
    }
    return mActors.Erase(it);
}

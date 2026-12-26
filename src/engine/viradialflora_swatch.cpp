// VIRadialFloraSystem init and swatch release.

class VIRadialFloraInst;

template <class T> class VIArray {
public:
    ~VIArray();
    int data[3];
};

class VIScene {
public:
    char pad0[0x4B9C];
    void *f4B9C;
    char pad4BA0[4];
    void *f4BA4;
};

struct VIRadialFloraSwatch {
    char pad0[0x2C];
    VIArray<VIRadialFloraInst> mInsts;
};

class VIRadialFloraSystem {
public:
    int Init(VIScene &scene);
    int ReleaseSwatch(int i);
    int Clear();

    VIScene *mScene;
    void *f4;
    void *f8;
    char padC[0x20 - 0xC];
    VIRadialFloraSwatch *mSwatches[1];
};

#ifdef NONMATCHING
// not yet matching: store order differs
int VIRadialFloraSystem::Init(VIScene &scene)
{
    if (Clear() < 0)
        return -1;
    f8 = scene.f4BA4;
    mScene = &scene;
    f4 = scene.f4B9C;
    return 0;
}
#endif

int VIRadialFloraSystem::ReleaseSwatch(int i)
{
    delete mSwatches[i];
    mSwatches[i] = 0;
    return 0;
}

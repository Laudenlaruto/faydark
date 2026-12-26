// VIRadialFloraSystem::Clear.

class VIRadialFloraInst;

template <class T>
class VIArray {
public:
    ~VIArray();

    char pad[8];
};

class VIRadialFlora {
public:
    char pad0[0x2C];
    VIArray<VIRadialFloraInst> mInstances;
};

class VIRadialFloraSystem {
public:
    int Clear();

    int f0;
    int f4;
    int f8;
    char padC[0x20 - 0xC];
    VIRadialFlora *mFlora[9];
    int f44;
};

int VIRadialFloraSystem::Clear()
{
    f0 = 0;
    f4 = 0;
    f8 = 0;
    for (int i = 0; i < 9; i++) {
        if (mFlora[i]) {
            delete mFlora[i];
            mFlora[i] = 0;
        }
    }
    f44 = 0;
    return 0;
}

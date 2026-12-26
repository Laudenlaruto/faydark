// srs/VIRaster: material creation. A partial class: the material list and the frame time.
struct VIMaterial {
    int unknown0;
    int refCount;                   // 0x04
    int unknown8[4];
    long time;                      // 0x18
};

template <class T> class VIList {
public:
    int Add();
    char unknown0[0xC];
};

class VIRaster {
public:
    int CreateMaterial(int share);

    char pad0[0x45D0];
    long time;                      // 0x45D0
    char pad45D8[0x4BD8 - 0x45D8];
    VIList<VIMaterial> materials;   // 0x4BD8
};

int VIRaster::CreateMaterial(int share)
{
    int it = materials.Add();
    if (it < 0)
        return -1;
    VIMaterial *m = (VIMaterial *)it;
    if (share)
        m->refCount++;
    m->time = time;
    return it;
}

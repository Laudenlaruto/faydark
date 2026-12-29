// srs/VIRaster: dropping a reference to a primitive buffer.
#include "vidictionary.h"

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
    if (--b->users <= 0) {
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

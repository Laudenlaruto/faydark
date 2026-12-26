// srs/VIRaster.

#include "vicontainers.h"

struct VIShared {
    int unknown0;
    int refCount;
};

struct VIShareEntry {
    VIShared *object;
    int unknown4;
    int unknown8;
};

class VIRaster {
public:
    int ShareMaterialPal(int index);
    int ShareFont(int index);
    char pad0[0x4BE8 - 0x0];
    VIArray<VIShareEntry> materialPalEntries;
    char pad4BF0[0x4C38 - 0x4BF0];
    VIArray<VIShareEntry> fontEntries;
};

int VIRaster::ShareMaterialPal(int index)
{
    materialPalEntries[index].object->refCount++;
    return 0;
}

int VIRaster::ShareFont(int index)
{
    fontEntries[index].object->refCount++;
    return 0;
}

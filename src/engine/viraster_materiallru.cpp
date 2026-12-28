// VIRaster: the packets of the materials used last. The class is partial.
#include "vicontainers.h"

struct VIRasterMaterialLRU {
    void *packet;               // 0x00
    int f4;
    int material;               // 0x08: -1 for none
    int fC;
};

class VIRaster {
public:
    int InitMaterialLRU(int count);
    int ClearMaterialLRU();

    char pad0[0x4BFC];
    VIPool<VIRasterMaterialLRU> recentMaterials;    // 0x4BFC
    char *packets;              // 0x4C14
};

int VIRaster::InitMaterialLRU(int count)
{
    if (ClearMaterialLRU() < 0)
        return -1;
    if (recentMaterials.Init(count) < 0)
        return -1;
    packets = new char[count * 848];
    if (!packets)
        return -1;
    for (int i = 0; i < count; i++) {
        VIRasterMaterialLRU entry;
        entry.packet = packets + i * 848;
        entry.f4 = 0;
        entry.material = -1;
        entry.fC = 0;
        if (recentMaterials.Add(entry) < 0)
            return -1;
    }
    return 0;
}

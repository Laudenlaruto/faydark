// srs/VIRaster.

template <class T> class VIPool {
public:
    int Clear();
    char unknown0[0x18];
};

struct VIRasterMaterialLRU;

class VIRaster {
public:
    int ClearDMADoubleBuffer();
    int ClearMaterialLRU();
    char unknown0[0x4BFC];
    VIPool<VIRasterMaterialLRU> pool;
    char *lru;
    int lruCount;
    char *first;
    char *second;
};

int VIRaster::ClearDMADoubleBuffer()
{
    if (first) {
        delete[] first;
        first = 0;
    }
    if (second) {
        delete[] second;
        second = 0;
    }
    return 0;
}

int VIRaster::ClearMaterialLRU()
{
    if (lru) {
        delete[] lru;
        lru = 0;
    }
    if (pool.Clear() < 0)
        return -1;
    lruCount = 0;
    return 0;
}

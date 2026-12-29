// srs/VIEESurfCache: removing an entry from the free map.

template <class K, class V> class VIMultiMap {
public:
    int Erase(int it);
};

struct VIEESurf {
    int unknown0[3];
    int freeIt;                     // 0x0C
    int unknown10[2];
};

class VIEESurfCache {
public:
    int RemoveFromFreeMap(int i);

    char pad0[0x28];
    VIEESurf *surfaces;             // 0x28
    char pad2C[0x4C - 0x2C];
    VIMultiMap<unsigned int, int> freeMap; // 0x4C
};

int VIEESurfCache::RemoveFromFreeMap(int i)
{
    int it = surfaces[i].freeIt;
    if (it >= 0) {
        if (freeMap.Erase(it) < 0)
            return -1;
        surfaces[i].freeIt = -1;
    }
    return 0;
}

// srs/VIEESurfCache: emptying the cache back to one free bucket.

template <class K, class V> class VIMultiMap {
public:
    int Clear();

    char pad0[1];
};

template <class K, class V> class VIMap {
public:
    int Clear();

    char pad0[0x14];
};

struct VIEEBucket {
    int address;                    // 0x00
    int size;                       // 0x04
    int owner;                      // 0x08
    int next;                       // 0x0C
};

template <class T> class VIPool {
public:
    int Clear();
    int Add(const T &item);
    int Begin() const;

    char pad0[0x18];
};

class VIEESurfCacheInfo;

class VIEESurfCache {
public:
    int Clear();
    int AddToFreeMap(int bucket);

    int start;                      // 0x00
    int end;                        // 0x04
    int unknown8;                   // 0x08
    int unknownC;                   // 0x0C
    int unknown10;
    int unknown14;                  // 0x14
    int size;                       // 0x18
    int unknown1C;                  // 0x1C
    VIPool<VIEEBucket> buckets;     // 0x20
    VIMap<int, VIEESurfCacheInfo> infos; // 0x38
    VIMultiMap<unsigned int, int> freeMap; // 0x4C
};

int VIEESurfCache::Clear()
{
    if (freeMap.Clear() < 0 || buckets.Clear() < 0)
        return -1;
    if (infos.Clear() < 0)
        return -1;
    int address = (start & 0x1FFF) ? start - (start & 0x1FFF) + 0x2000 : start;
    int first = address >> 13;
    int last = end >> 13;
    if (last < first)
        return -1;
    size = (last - first) << 13;
    VIEEBucket b;
    b.address = address;
    b.size = size;
    b.owner = 0xFF;
    b.next = -1;
    if (buckets.Add(b) < 0)
        return -1;
    unknown8 = -1;
    unknownC = -1;
    unknown14 = 0;
    unknown1C = 0;
    if (AddToFreeMap(buckets.Begin()) < 0)
        return -1;
    return 0;
}

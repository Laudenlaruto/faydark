// VIEESurfCache: which surface was used longest ago, and what is free. The classes are partial.
#include "vicontainers.h"
#include "vimap.h"

struct VIEESurfAlloc {
    int block;                  // 0x00
    int bank;                   // 0x04
    int size;                   // 0x08
    int freeEntry;              // 0x0C: in the map of free blocks, or -1
};

struct VIEESurfCacheInfo {
    VIEESurfAlloc palette;      // 0x00
    VIEESurfAlloc pixels;       // 0x10
    int unknown20[10];
    int next;                   // 0x48: in the order of use
    int previous;               // 0x4C
    int unknown50;
};

class VISurface {
public:
    int unknown0[6];
    int cached;                 // 0x18: -1 while it is not in the cache
};

class VIRaster {
public:
    VISurface *Surface(int index);
};

class VIEESurfCache {
public:
    int AddToFreeMap(int block);
    int FindFree(VIEESurfAlloc &wanted);
    int FindLRU(VIEESurfAlloc &wanted, VIRaster &raster);
    int MoveToLRUEnd(int entry);
    int RemoveFromLRU(int entry);
    int Deallocate(VIEESurfAlloc &allocation);
    int Decache(VISurface &surface);

    int unknown0[2];
    int first;                  // 0x08: used longest ago
    int last;                   // 0x0C
    int unknown10[4];
    VIPool<VIEESurfAlloc> blocks;   // 0x20
    VIMap<int, VIEESurfCacheInfo> entries;  // 0x38
    VIMultiMap<unsigned int, int> freeMap;  // 0x4C: by bank and size
};

int VIEESurfCache::AddToFreeMap(int block)
{
    if (blocks[block].freeEntry >= 0)
        return -1;
    unsigned int key = blocks[block].size << 24 | blocks[block].bank;
    int entry = freeMap.Insert(key, block);
    if (entry < 0)
        return -1;
    blocks[block].freeEntry = entry;
    return 0;
}

int VIEESurfCache::FindFree(VIEESurfAlloc &wanted)
{
    unsigned int key = wanted.bank << 24 | wanted.size;
    int entry = freeMap.LowerBound(key);
    if (entry != freeMap.End() && freeMap.Key(entry) >> 24 == wanted.bank) {
        wanted.block = freeMap[entry];
        return 1;
    }
    key = wanted.size | 0xFF000000;
    entry = freeMap.LowerBound(key);
    if (entry != freeMap.End()) {
        wanted.block = freeMap[entry];
        return 1;
    }
    return 0;
}

int VIEESurfCache::RemoveFromLRU(int entry)
{
    if (first == entry)
        first = entries[entry].next;
    else
        entries[entries[entry].previous].next = entries[entry].next;
    if (last != entry)
        entries[entries[entry].next].previous = entries[entry].previous;
    else
        last = entries[entry].previous;
    entries[entry].next = -1;
    entries[entry].previous = -1;
    return 0;
}

int VIEESurfCache::MoveToLRUEnd(int entry)
{
    if (last != entry) {
        if (first == -1) {
            entries[entry].next = -1;
            entries[entry].previous = -1;
            first = entry;
            last = entry;
        } else {
            if (first == entry) {
                entries[entries[entry].next].previous = -1;
                first = entries[entry].next;
            } else {
                if (entries[entry].previous != -1)
                    entries[entries[entry].previous].next = entries[entry].next;
                if (entries[entry].next != -1)
                    entries[entries[entry].next].previous = entries[entry].previous;
            }
            entries[last].next = entry;
            entries[entry].previous = last;
            entries[entry].next = -1;
            last = entry;
        }
    }
    return 0;
}

int VIEESurfCache::FindLRU(VIEESurfAlloc &wanted, VIRaster &raster)
{
    int found;
    while (!(found = FindFree(wanted))) {
        if (first == -1)
            return -1;
        if (entries[first].palette.size) {
            if (Deallocate(entries[first].palette) < 0)
                return -1;
        }
        if (Deallocate(entries[first].pixels) < 0)
            return -1;
        int entry = first;
        if (RemoveFromLRU(entry) < 0)
            return -1;
        raster.Surface(entries.Key(entry))->cached = -1;
        if (entries.Erase(entry) < 0)
            return -1;
    }
    return found;
}

#ifdef NONMATCHING
// 29/60: retail calculates twice the entry anew after each call, ours keeps it.
int VIEESurfCache::Decache(VISurface &surface)
{
    int entry = surface.cached;
    if (entry != -1) {
        if (entries[entry].palette.size) {
            if (Deallocate(entries[entry].palette) < 0)
                return -1;
        }
        if (Deallocate(entries[entry].pixels) < 0)
            return -1;
        if (RemoveFromLRU(entry) < 0)
            return -1;
        surface.cached = -1;
        if (entries.Erase(entry) < 0)
            return -1;
    }
    return 0;
}
#endif

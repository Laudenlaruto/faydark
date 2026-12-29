// VIEESurfCache: the textures that are in the memory of the graphics chip. The other classes are partial.
#ifndef VIEESURFCACHE_H
#define VIEESURFCACHE_H

#include "vicontainers.h"
#include "vimap.h"

#define VISURFACE_PAGE 0x2000   // the size of a page of the surface memory
#define VISURFACE_NOBODY 0xFF   // owner of the pages that are free for any size
#define RoundUp(value, unit) (((value) & ((unit) - 1)) ? (value) - ((value) & ((unit) - 1)) + (unit) : (value))

struct _sceDmaTag;
class VIRaster;

struct VIEEBucket {
    int address;                // 0x00
    int size;                   // 0x04
    int owner;                  // 0x08
    int freeEntry;              // 0x0C: in the map of free blocks, or -1
};

struct VIEESurfAlloc {
    int block;                  // 0x00
    int bank;                   // 0x04: the format
    int size;                   // 0x08
};

struct VIEESurfCacheInfo {
    VIEESurfAlloc palette;      // 0x00
    int paletteAddress;         // 0x0C
    VIEESurfAlloc pixels;       // 0x10
    int numLevels;              // 0x1C
    int levels[10];             // 0x20: their addresses
    int next;                   // 0x48: in the order of use
    int previous;               // 0x4C
    int key;                    // 0x50
};

class VISurface {
public:
    int ID() const { return id; }

    int unknown0[2];
    int width;                  // 0x08
    int height;                 // 0x0C
    int store;                  // 0x10
    int id;                     // 0x14
    int cached;                 // 0x18: -1 while it is not in the cache
    int unknown1C;
    int changed;                // 0x20
    int unknown24;
    int paletteSize;            // 0x28
    int unknown2C[2];
    int paletteStore;           // 0x34
    void *paletteData;          // 0x38
    int paletteTransfer;        // 0x3C
    int numLevels;              // 0x40
#ifdef VIEESURFCACHE_MIPS

    struct Mip {
        int unknown0[4];
        void *data;             // 0x10
        int transfer;           // 0x14: quadwords
    };
    Mip mipmaps[1];             // 0x44
#endif
};

class VIMaterial {
public:
    int unknown0[8];
    int changed;                // 0x20
};

class VIMaterialPass {
public:
    int unknown0;
    unsigned int flags;         // 0x04: 1 the texture's colour as it is, 8 no interpolation
    int unknown8[11];
    float levelBias;            // 0x34
    int unknown38[4];
    int key;                    // 0x48
    int unknown4C;
    long tex0[2];               // 0x50: values and numbers of the registers
    long tex1[2];               // 0x60
    long miptbp1[2];            // 0x70
    long miptbp2[2];            // 0x80
};

class VIEESurfCache {
public:
    int Cache(VISurface &surface, VIMaterial &material, VIMaterialPass &pass, VIRaster &raster, _sceDmaTag **tag, int locked);
    int CalcCacheInfo(VISurface &surface, VIEESurfCacheInfo &info);
    int Set(VISurface &surface, VIEESurfCacheInfo &info, VIMaterialPass &pass);
    int Allocate(VIEESurfAlloc &wanted);
    int Deallocate(VIEESurfAlloc &allocation);
    int Download(VISurface &surface, VIEESurfCacheInfo &info, _sceDmaTag **tag);
    int ConstructDMAPacket(VISurface &surface, VIEESurfCacheInfo &info, _sceDmaTag **tag);
    int AddToFreeMap(int block);
    int RemoveFromFreeMap(int block);
    int FindLRU(VIEESurfAlloc &wanted, VIRaster &raster);
    int MoveToLRUEnd(int entry);
    int RemoveFromLRU(int entry);
    int Decache(VISurface &surface);
    int Log2(int value);
    void Use(int entry, int locked);

    int unknown0[2];
    int first;                  // 0x08: used longest ago
    int last;                   // 0x0C
    int hold;                   // 0x10
    int used;                   // 0x14
    int unknown18[2];
    VIPool<VIEEBucket> blocks;  // 0x20
    VIMap<int, VIEESurfCacheInfo> entries;  // 0x38
    VIMultiMap<unsigned int, int> freeMap;  // 0x4C: by bank and size
};

#endif

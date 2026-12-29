// VILoader: Init, and where a resource is. The classes are partial.
#include "vicontainers.h"

struct VILoaderTrans { int unknown[12]; };

class VIESFParse {
public:
    void SetPermResource(int on);
};

class VILoader {
public:
    struct Entry {
        unsigned long offset;   // 0x00
        unsigned int size;      // 0x08
        unsigned int id;        // 0x0C
    };
    struct Archive {
        char pad0[192];
        int count;              // 0xC0
        Entry *entries;         // 0xC4
    };

    int Init(int newArchives, int newBuffer);
    int Clear();
    int Allocate();
    int Find(int archive, unsigned int id, unsigned long &offset, unsigned int &size);
    int Load(int archive, unsigned int id);
    int Load(int archive, unsigned int id, unsigned long offset, unsigned int size, int priority);
    int Load(int archive, unsigned int id, unsigned long offset, unsigned int size);

    int archiveCount;           // 0x000
    Archive *archives;          // 0x004
    char pad8[600 - 8];
    char parse[1664 - 600];     // 0x258
    int current;                // 0x680
    VIPool<VILoaderTrans> waiting;  // 0x684
    char pad69C[1720 - 1692];
    int bufferSize;             // 0x6B8
};

int VILoader::Load(int archive, unsigned int id)
{
    unsigned long offset;
    unsigned int size;
    if (!Find(archive, id, offset, size))
        return -1;
    return Load(archive, id, offset, size);
}

int VILoader::Init(int newBuffer, int newArchives)
{
    if (Clear() < 0 || waiting.Init(100) < 0)
        return -1;
    current = waiting.End();
    archiveCount = newArchives;
    bufferSize = newBuffer;
    if (Allocate() < 0)
        return -1;
    ((VIESFParse *)parse)->SetPermResource(0);
    return 0;
}

#ifdef NONMATCHING
// The search loop.
// The entries are in the order of their ids.
int VILoader::Find(int archive, unsigned int id, unsigned long &offset, unsigned int &size)
{
    Archive &a = archives[archive];
    int low = 0;
    int high = a.count - 1;
    while (low <= high) {
        int middle = (low + high) >> 1;
        if (a.entries[middle].id == id) {
            offset = a.entries[middle].offset;
            size = a.entries[middle].size;
            return 1;
        }
        if (id < a.entries[middle].id)
            high = middle - 1;
        else
            low = middle + 1;
    }
    return 0;
}
#endif

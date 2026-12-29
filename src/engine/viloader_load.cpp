// VILoader: asking for something, and going on with what was asked for. The classes are partial.
#include "vicontainers.h"
#include "vimap.h"
#include "vifile.h"

class VIScene;

struct VILoaderTrans {
    int state;                  // 0x00: 1 while it is read, 2 when it is read, 3 when it is parsed
    int users;                  // 0x04
    unsigned int resource;      // 0x08
    int archive;                // 0x0C
    unsigned long offset;       // 0x10
    unsigned int size;          // 0x18
    unsigned int f1C;
    unsigned int alignedSize;   // 0x20
    unsigned int start;         // 0x24: in the buffer
    int zone;                   // 0x28: -1 for none
    int f2C;
};

class VILoader {
public:
    // an archive that is open: the file, and where each resource stands in it
    struct Archive {
        VIFile file;            // 0x00
        int dir[2];             // 0xC0: VIArray<VIResourceElem>
    };

    int Load(int archive, unsigned int resource, unsigned long offset, unsigned int size, int zone);
    int Process(VIScene &scene);
    int Complete(int index, VIScene &scene);
    int Align(VILoaderTrans &transfer);

    int archiveCount;           // 0x000
    Archive *archives;          // 0x004
    char pad8[1664 - 8];
    int current;                // 0x680
    VIPool<VILoaderTrans> waiting;  // 0x684
    VIMap<unsigned int, int> known; // 0x69C
    int unknown6B0[2];
    unsigned int bufferSize;    // 0x6B8
    char *buffer;               // 0x6BC
};

int VILoader::Load(int archive, unsigned int resource, unsigned long offset, unsigned int size, int zone)
{
    VILoaderTrans transfer;
    int index;
    if (archive < 0 || archive >= archiveCount)
        return -1;
    if (resource) {
        int entry = known.Find(resource);
        if (entry != known.End()) {
            index = known[entry];
            waiting[index].users++;
            return index;
        }
    }
    if (bufferSize + archives[archive].file.AsynchAlignment() * 2 < size)
        return -1;
    transfer.state = 0;
    transfer.users = 1;
    transfer.resource = resource;
    transfer.archive = archive;
    transfer.offset = offset;
    transfer.size = size;
    transfer.zone = zone;
    transfer.f1C = 0;
    Align(transfer);
    index = waiting.Add(transfer);
    if (index < 0)
        return -1;
    if (current == waiting.End())
        current = index;
    if (resource) {
        if (known.Insert(resource, index) < 0)
            return -1;
    }
    return index;
}

#ifdef NONMATCHING
// 93/108: v0 and v1 are the other way round where the archive is found.
int VILoader::Process(VIScene &scene)
{
    if (current == waiting.End())
        return 0;
    if (waiting[current].state == 1) {
        if (archives[waiting[current].archive].file.IsAsynchComplete()) {
            waiting[current].state = 2;
            if (Complete(current, scene) < 0)
                return -1;
            current = waiting.Next(current);
            if (current == waiting.End())
                return 0;
        }
    }
    if (waiting[current].state == 0) {
        int archive = waiting[current].archive;
        if (archives[archive].file.IsAsynchComplete()) {
            if (archives[archive].file.ReadAsynch(waiting[current].offset, buffer + waiting[current].start, waiting[current].alignedSize) < 0)
                return -1;
            waiting[current].state = 1;
        }
    }
    return 0;
}
#endif

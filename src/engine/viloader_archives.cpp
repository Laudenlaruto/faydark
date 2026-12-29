// srs/VILoader: the archives and the buffer it reads into. The classes are partial.
#include "vicontainers.h"
#include "vimap.h"

void *operator new[](unsigned int size) throw();

class VIScene;
struct VIResourceElem {
    int f0, f4, f8, fC;
};
struct VIResourceDir;

class VIFile {
public:
    VIFile();
    ~VIFile();
    int Open(const char *name, int mode);
    int Close();
    int AsynchAlignment();

    long unknown[24];
};

struct VIResourceDir {
    VIArray<VIResourceElem> elements;
};

class VIESFParse {
public:
    VIESFParse();
    ~VIESFParse();
    int ParseResourceFile(const char *name, int mode, VIScene &scene, VIResourceDir &dir);

    char pad0[1064];
};

struct VILoaderTrans {
    int f0, f4, f8;
    int archive;                // 0x0C
    unsigned long offset;       // 0x10
    unsigned int to;            // 0x18
    unsigned int size;          // 0x1C
    unsigned int alignedTo;     // 0x20
    unsigned int wantedSize;    // 0x24
    int f28, f2C;
};

class VILoader {
public:
    struct Archive {
        VIFile file;                    // 0x00
        VIArray<VIResourceElem> dir;    // 0xC0
    };

    int Clear();
    int Allocate();
    int OpenResourceFile(int archive, const char *name, VIScene &scene);
    int Align(VILoaderTrans &transfer);

    int archiveCount;           // 0x000
    Archive *archives;          // 0x004
    char pad8[1664 - 8];
    int current;                // 0x680
    VIPool<VILoaderTrans> waiting;  // 0x684
    VIMap<unsigned int, int> known; // 0x69C
    int f6B0;                   // 0x6B0
    int f6B4;
    int bufferSize;             // 0x6B8
    char *buffer;               // 0x6BC: 64-byte aligned
    char *allocated;            // 0x6C0
};

int VILoader::Clear()
{
    for (int i = 0; i < archiveCount; i++) {
        if (archives[i].file.Close() < 0)
            return -1;
    }
    if (archives) {
        delete[] archives;
        archiveCount = 0;
        archives = 0;
    }
    if (waiting.Clear() < 0)
        return -1;
    if (known.Clear() < 0)
        return -1;
    if (allocated) {
        delete[] allocated;
        buffer = 0;
        allocated = 0;
    }
    f6B0 = 0;
    bufferSize = 0;
    current = -1;
    return 0;
}

int VILoader::Allocate()
{
    allocated = new char[bufferSize + 64];
    if (!allocated)
        return -1;
    buffer = (char *)((int)(allocated + 64) & ~63);
    archives = new Archive[archiveCount];
    return archives ? 0 : -1;
}

int VILoader::OpenResourceFile(int archive, const char *name, VIScene &scene)
{
    VIESFParse parse;
    if (parse.ParseResourceFile(name, 1, scene, *(VIResourceDir *)&archives[archive].dir) < 0)
        return -1;
    if (archives[archive].file.Open(name, 97) < 0)
        return -1;
    return 0;
}

#ifdef NONMATCHING
// Not retail's code yet.
// Reads start and end at what the device can do.
int VILoader::Align(VILoaderTrans &transfer)
{
    Archive &archive = archives[transfer.archive];
    transfer.alignedTo = transfer.to;
    transfer.wantedSize = transfer.size;
    int unit = archive.file.AsynchAlignment();
    int extra = transfer.offset % unit;
    transfer.alignedTo += extra;
    transfer.size += extra;
    transfer.offset -= (unsigned int)extra;
    unsigned int rest = transfer.alignedTo % unit;
    if (rest)
        rest = unit - rest;
    transfer.alignedTo += rest;
    return 0;
}
#endif

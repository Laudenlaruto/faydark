// srs/VILoader: the end of a transfer. The classes are partial.
#include "vicontainers.h"
#include "vimap.h"

class VIScene {
public:
    int ShareResource(unsigned int id);
    int ReleaseResource(unsigned int id);
};

class VIObjFile {
public:
    int OpenObject(const void *data, unsigned int size);
    void FileType(unsigned int type);
    int Close();

    char pad0[592];
};

class VIESFParse {
public:
    int Parse(VIObjFile &file, VIScene &scene);
    int ParseZoneResource(VIObjFile &file, int zone, VIScene &scene);

    char pad0[1064];
};

struct VILoaderTrans {
    int state;                  // 0x00: 2 when it is read, 3 when it is parsed
    int users;                  // 0x04
    unsigned int resource;      // 0x08
    int archive;                // 0x0C
    unsigned long offset;       // 0x10
    unsigned int to;            // 0x18
    unsigned int size;          // 0x1C
    unsigned int alignedTo;     // 0x20
    unsigned int wantedSize;    // 0x24
    int zone;                   // 0x28: -1 for none
    int f2C;
};

class VILoader {
public:
    int Release(int index, VIScene &scene);
    int Complete(int index, VIScene &scene);

    int archiveCount;           // 0x000
    void *archives;             // 0x004
    VIObjFile file;             // 0x008
    VIESFParse parser;          // 0x258
    int current;                // 0x680
    VIPool<VILoaderTrans> waiting;  // 0x684
    VIMap<unsigned int, int> known; // 0x69C
    int f6B0;
    int f6B4;
    int bufferSize;             // 0x6B8
    char *buffer;               // 0x6BC
};

int VILoader::Release(int index, VIScene &scene)
{
    if (--waiting[index].users == 0) {
        if (waiting[index].resource) {
            int entry = known.Find(waiting[index].resource);
            if (entry != known.End()) {
                if (known.Erase(entry) < 0)
                    return -1;
            }
        }
        if (waiting[index].state == 3 && waiting[index].resource) {
            if (scene.ReleaseResource(waiting[index].resource) < 0)
                return -1;
        }
        if (current == index)
            current = waiting.Next(index);
        if (waiting.Erase(index) < 0)
            return -1;
    }
    return 0;
}

#ifdef NONMATCHING
// 74/79: retail has the -1 of the return value in the test of the zone.
int VILoader::Complete(int index, VIScene &scene)
{
    if (waiting[index].state != 2)
        return -1;
    if (file.OpenObject(buffer + waiting[index].size, waiting[index].to) < 0)
        return -1;
    file.FileType(0xAB4F);
    if ((waiting[index].zone != -1 ? parser.ParseZoneResource(file, waiting[index].zone, scene) : parser.Parse(file, scene)) < 0)
        return -1;
    waiting[index].state = 3;
    if (waiting[index].resource && scene.ShareResource(waiting[index].resource) < 0)
        return -1;
    return file.Close() < 0 ? -1 : 0;
}
#endif

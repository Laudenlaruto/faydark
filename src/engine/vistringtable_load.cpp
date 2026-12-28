// VIStringTable: loading a table from a file or from memory. The class is partial.
#include "vicontainers.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

class VIStringTable {
public:
    int LoadFromMemory(const void *data, int size);
    int Load(const char *name);
    static int LoadRawFile(const char *name, VIArray<char> &raw);
    int ProcessRawFile(const VIArray<char> &raw);
    int FixupTextBuffer();
    void Unload();

    int rows;                   // 0x00
    int columns;                // 0x04
    char *text;                 // 0x08
    char *index;                // 0x0C
};

int VIStringTable::LoadFromMemory(const void *data, int size)
{
    VIArray<char> raw;
    int result = raw.Init(size);
    if (result != 0)
        return result;
    memcpy(raw.data, data, size);
    int processed = ProcessRawFile(raw);
    if (processed != 0)
        return processed;
    int fixed = FixupTextBuffer();
    if (fixed != 0)
        return fixed;
    return 0;
}

int VIStringTable::Load(const char *name)
{
    VIArray<char> raw;
    int result = -1;
    if (LoadRawFile(name, raw) >= 0 && ProcessRawFile(raw) >= 0)
        result = FixupTextBuffer() < 0 ? -1 : 0;
    if (result) {
        if (text)
            delete[] text;
        if (index)
            delete[] index;
        rows = 0;
        columns = 0;
        text = 0;
        index = 0;
    }
    return result;
}

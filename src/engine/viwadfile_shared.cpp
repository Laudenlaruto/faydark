// VIWadFile: reading the directory of the archive. The classes are partial.

class VIFile {
public:
    int Read(void *buffer, int size);

    char pad0[192];
};

struct VIWadEntry {
    int hash;                   // 0x00
    int offset;                 // 0x04
    int size;                   // 0x08
    int unknownC;
};

class VIWadFile : public VIFile {
public:
    int SharedInit();

    int count;                  // 0xC0
    VIWadEntry *entries;        // 0xC4
};

int VIWadFile::SharedInit()
{
    int magic;
    int version;
    int newCount;
    if (Read(&magic, sizeof(magic)) < 0)
        return -1;
    if (magic != *(const int *)"WADF")
        return -1;
    if (Read(&version, sizeof(version)) < 0)
        return -1;
    if (version >= 2)
        return -1;
    if (Read(&newCount, sizeof(newCount)) < 0)
        return -1;
    count = newCount;
    entries = new VIWadEntry[count];
    return Read(entries, count * sizeof(VIWadEntry)) < 0 ? -1 : 0;
}

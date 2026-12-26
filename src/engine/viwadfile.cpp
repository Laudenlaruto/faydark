// Small members of srs/VIWadFile. The classes are partial: only the members these functions touch.

struct VIWadEntry {
    char pad0[0x8];
    int size;                   // 0x08
};

class VIFile {
public:
    int Open(const char *name, int mode);
    int Open(const void *data, long size, int mode, long capacity);
    int Close();

    char pad0[0xC0];
};

class VIWadFile : public VIFile {
public:
    void Free();
    int Init(const char *a0);
    int Init(void *a0, int a1);
    int SharedInit();
    int entryCount;
    VIWadEntry *entries;

    int GetSize(const char *a0);
    VIWadEntry *LookupEntry(const char *a0);
};

int VIWadFile::GetSize(const char *a0)
{
    VIWadEntry *e = LookupEntry(a0);
    if (e)
        return e->size;
    return -1;
}

void VIWadFile::Free()
{
    Close();
    if (entries)
        delete[] (char *)entries;
    entries = 0;
}

int VIWadFile::Init(const char *a0)
{
    if (Open(a0, 0x21) < 0)
        return -1;
    return SharedInit();
}

int VIWadFile::Init(void *a0, int a1)
{
    if (Open(a0, a1, 0x21, a1) < 0)
        return -1;
    return SharedInit();
}

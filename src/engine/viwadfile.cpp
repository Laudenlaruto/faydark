// Small members of srs/VIWadFile. The classes are partial: only the members these functions touch.

struct VIWadEntry {
    char pad0[0x8];
    int size;                   // 0x08
};

class VIWadFile {
public:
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

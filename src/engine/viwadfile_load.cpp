// srs/VIWadFile: reading one named entry into a buffer.

class VIFile {
public:
    enum SeekOrigin { SEEK_BEGIN, SEEK_CURRENT };

    int Seek(long offset, SeekOrigin origin);
    int Read(void *buffer, int size);
};

struct VIWadEntry {
    int unknown0;                   // 0x00
    int offset;                     // 0x04
    int size;                       // 0x08
};

class VIWadFile : public VIFile {
public:
    VIWadEntry *LookupEntry(const char *name);
    int Load(const char *name, void *buffer, int size);
};

int VIWadFile::Load(const char *name, void *buffer, int size)
{
    VIWadEntry *e = LookupEntry(name);
    if (!e)
        return -1;
    if (size < e->size)
        return 0;
    if (Seek(e->offset + 0x100, SEEK_CURRENT) < 0 || Read(buffer, e->size) < 0)
        return -1;
    return e->size;
}

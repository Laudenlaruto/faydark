// VIObjFile: opening and closing an object file. The classes are partial.

class VIFile {
public:
    struct MemSegm;

    int Open(const char *name, int mode);
    int Open(const void *data, long size, int mode, long limit);
    int Open(int count, MemSegm *segments, int mode, long limit);
    void Close();

    int unknown[48];
};

class VIObjFile : public VIFile {
public:
    enum FileMode { READ, WRITE, APPEND };

    int Open(const char *name, FileMode newMode);
    int Open(void *data, long size, long limit, FileMode newMode);
    int Open(int count, MemSegm *segments, long limit, FileMode newMode);
    int OpenObject(const void *data, unsigned int size);
    int Close();
    int PostOpen();
    int WriteEnd();
    int Flush();

    FileMode mode;              // 0x0C0
    int f0C4;
    unsigned int magic;         // 0x0C8
    int f0CC;                   // 0x0CC
    int f0D0;                   // 0x0D0
    int f0D4;                   // 0x0D4
    unsigned long header;       // 0x0D8
    unsigned long directory;    // 0x0E0
    int depth;                  // 0x0E8
    char pad0EC[560 - 236];
    int open;                   // 0x230
    int f234;                   // 0x234
    int f238;                   // 0x238
    int writing;                // 0x23C
    int f240;                   // 0x240
    int f244;                   // 0x244
    int f248;                   // 0x248
    int inDirectory;            // 0x24C
};

int VIObjFile::Open(const char *name, FileMode newMode)
{
    if (open)
        Close();
    int flags;
    if (newMode == READ)
        flags = 0x21;
    else if (newMode == WRITE)
        flags = 0x32;
    else
        flags = 0x2A;
    if (VIFile::Open(name, flags) < 0)
        return -1;
    mode = newMode;
    open = 1;
    return PostOpen();
}

int VIObjFile::Open(void *data, long size, long limit, FileMode newMode)
{
    if (open)
        Close();
    int flags;
    if (newMode == READ)
        flags = 0x21;
    else if (newMode == WRITE)
        flags = 0x32;
    else
        flags = 0x2A;
    if (VIFile::Open(data, size, flags, limit) < 0)
        return -1;
    mode = newMode;
    open = 1;
    return PostOpen();
}

int VIObjFile::Open(int count, MemSegm *segments, long limit, FileMode newMode)
{
    if (open)
        Close();
    int flags;
    if (newMode == READ)
        flags = 0x21;
    else if (newMode == WRITE)
        flags = 0x32;
    else
        flags = 0x2A;
    if (VIFile::Open(count, segments, flags, limit) < 0)
        return -1;
    mode = newMode;
    open = 1;
    return PostOpen();
}

int VIObjFile::Close()
{
    if (!open)
        return -1;
    if (writing) {
        while (depth != -1)
            WriteEnd();
    }
    Flush();
    VIFile::Close();
    open = 0;
    f234 = 0;
    f238 = 0;
    writing = 0;
    f240 = 0;
    f244 = 0;
    f248 = 0;
    inDirectory = 0;
    depth = -1;
    return 0;
}

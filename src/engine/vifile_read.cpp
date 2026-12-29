// VIFile: reading and writing, from the disc or the memory. The class is partial.

struct sceCdlFILE {
    unsigned int lsn;           // 0x00
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
};

struct sceCdRMode {
    unsigned char trycount, spindlctrl, datapattern, pad;
};

class VIFile {
public:
    enum SeekOrigin { SEEK_CURRENT, SEEK_BEGIN, SEEK_END };

    int Read(void *to, int count);
    int Write(const void *from, int count);
    int BufferedRead(void *to, int count);
    int BufferedWrite(const void *from, int count);
    int MemoryRead(void *to, int count);
    int MemoryWrite(const void *from, int count);
    int MemorySegmRead(void *to, int count);
    int MemorySegmWrite(const void *from, int count);
    int MemorySeek(long at, SeekOrigin origin);
    int ReadAsynch(long at, void *to, int count);
    int CDSync(int mode);
    int CDRead(unsigned int sector, unsigned int sectors, void *to, sceCdRMode *mode);

    int handle;                 // 0x00: negative while no file is open
    int unknown4[11];
    void *memory;               // 0x30
    int unknown34;
    void *segments;             // 0x38
    int unknown3C[3];
    sceCdlFILE file;            // 0x48
    sceCdRMode readMode;        // 0x6C
};

int VIFile::Read(void *to, int count)
{
    if (handle >= 0)
        return BufferedRead(to, count) == count ? 0 : -1;
    if (memory)
        return MemoryRead(to, count);
    if (segments)
        return MemorySegmRead(to, count);
    return -1;
}

int VIFile::Write(const void *from, int count)
{
    if (handle >= 0)
        return BufferedWrite(from, count) == count ? 0 : -1;
    if (memory)
        return MemoryWrite(from, count);
    if (segments)
        return MemorySegmWrite(from, count);
    return -1;
}

// Whole sectors from the disc straight to their place; from the memory at once.
int VIFile::ReadAsynch(long at, void *to, int count)
{
    if (handle >= 0) {
        if (at & 2047)
            return -1;
        if (count & 2047)
            return -1;
        if ((int)to & 15)
            return -1;
        if (CDSync(0))
            return -1;
        return CDRead((int)(at / 2048) + file.lsn, count / 2048, to, &readMode) ? 0 : -1;
    }
    if (memory) {
        if (MemorySeek(at, SEEK_BEGIN) < 0)
            return -1;
        return Read(to, count) < 0 ? -1 : 0;
    }
    return -1;
}

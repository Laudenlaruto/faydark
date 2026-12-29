// VIFile: reading and writing, from the disc or the memory. The class is partial.

class VIFile {
public:
    int Read(void *to, int count);
    int Write(const void *from, int count);
    int BufferedRead(void *to, int count);
    int BufferedWrite(const void *from, int count);
    int MemoryRead(void *to, int count);
    int MemoryWrite(const void *from, int count);
    int MemorySegmRead(void *to, int count);
    int MemorySegmWrite(const void *from, int count);

    int handle;                 // 0x00: negative while no file is open
    int unknown4[11];
    void *memory;               // 0x30
    int unknown34;
    void *segments;             // 0x38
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

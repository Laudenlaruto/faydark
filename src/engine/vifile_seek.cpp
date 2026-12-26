// VIFile::Seek.

class VIFile {
public:
    enum SeekOrigin { SEEK_ORIGIN_SET };

    int Seek(long offset, SeekOrigin origin);
    int BufferedSeek(long offset, SeekOrigin origin);
    int MemorySeek(long offset, SeekOrigin origin);
    int MemorySegmSeek(long offset, SeekOrigin origin);

    int mHandle;
    char pad4[0x30 - 4];
    void *mMemory;
    int f34;
    void *mSegments;
};

int VIFile::Seek(long offset, SeekOrigin origin)
{
    if (mHandle >= 0)
        return BufferedSeek(offset, origin);
    if (mMemory)
        return MemorySeek(offset, origin);
    if (mSegments)
        return MemorySegmSeek(offset, origin);
    return -1;
}

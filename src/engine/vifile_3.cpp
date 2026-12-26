// srs/VIFile.

class VIFile {
public:
    struct MemSegm;
    int Open(const void *data, long size, int mode, long offset);
    int Open(int count, MemSegm *segments, int mode, long offset);
    int MemoryOpen(const void *data, long size, int mode, long offset);
    int MemorySegmOpen(int count, MemSegm *segments, int mode, long offset);
};

int VIFile::Open(const void *data, long size, int mode, long offset)
{
    return MemoryOpen(data, size, mode, offset);
}

int VIFile::Open(int count, MemSegm *segments, int mode, long offset)
{
    return MemorySegmOpen(count, segments, mode, offset);
}

// srs/VIFile: files that lie in memory. The class is partial.

class VIFile {
public:
    enum SeekOrigin { SeekSet, SeekStart, SeekCurrent };

    int MemorySeek(long offset, SeekOrigin origin);

    char pad0[8];
    int atEnd;                  // 0x08
    long position;              // 0x10
    char pad18[0x28 - 0x18];
    long size;                  // 0x28
};

int VIFile::MemorySeek(long offset, SeekOrigin origin)
{
    if (origin == 1)
        position = offset;
    else if (origin == 0)
        position = position + offset;
    else if (origin == 2)
        position = size + offset;
    else
        return -1;
    if (position < 0 || position >= size)
        return -1;
    atEnd = 0;
    return 0;
}

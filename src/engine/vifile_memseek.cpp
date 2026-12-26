// VIFile::MemorySegmSeek.

class VIFile {
public:
    enum SeekOrigin { SeekSet, SeekCur, SeekEnd };

    int MemorySegmSeek(long offset, SeekOrigin origin);
    void MemorySegmCalcSegm();

    int f0;
    int f4;
    int f8;
    int fC;
    long mPosition;
    char pad18[0x28 - 0x18];
    long mSize;
};

int VIFile::MemorySegmSeek(long offset, SeekOrigin origin)
{
    if (origin == SeekCur) {
        mPosition = offset;
    } else if (origin == SeekSet) {
        mPosition += offset;
    } else if (origin == SeekEnd) {
        mPosition = mSize + offset;
    } else {
        return -1;
    }
    if (mPosition < 0 || mPosition >= mSize)
        return -1;
    MemorySegmCalcSegm();
    f8 = 0;
    return 0;
}

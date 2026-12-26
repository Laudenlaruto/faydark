// VIFile::MemoryOpen.

class VIFile {
public:
    int MemoryOpen(const void *data, long size, int mode, long length);

    int f0;
    int mMode;
    int f8;
    int fC;
    long mPos;
    long f18;
    long mSize;
    long mLength;
    const void *mData;
};

int VIFile::MemoryOpen(const void *data, long size, int mode, long length)
{
    mMode = mode;
    if (!(mode & 7)) {
        return -1;
    }
    mSize = size;
    mData = data;
    mLength = length;
    if (mode & 8) {
        mLength = 0;
        mPos = 0;
    } else if ((mode & 0x10) && (mode & 6)) {
        mPos = length;
    } else {
        mPos = 0;
    }
    f8 = 0;
    return 0;
}

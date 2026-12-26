// VISurface::LockMipLevel.

class VIPixelStore;

struct VIMipLevel {
    char pad0[0xC];
    int offset;
    int width;
    int f14;
};

class VISurface {
public:
    int LockMipLevel(int level, int &width, VIPixelStore &store, unsigned char **data);

    char pad0[0x10];
    int mStore;
    char pad14[8];
    int mLocked;
    int mDirty;
    char pad24[0x1C];
    VIMipLevel mMips[10];
    char pad130[8];
    unsigned char *mData;
};

#ifdef NONMATCHING
// not yet matching: code is 4 bytes off retail
int VISurface::LockMipLevel(int level, int &width, VIPixelStore &store, unsigned char **data)
{
    VIMipLevel *mip = &mMips[level];

    if (mLocked != -1) {
        return -1;
    }
    mLocked = level;
    mDirty = 1;
    width = mip->width;
    *(int *)&store = mStore;
    *data = mData + mip->offset;
    return 0;
}
#endif

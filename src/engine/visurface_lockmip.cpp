// VISurface::LockMipLevel.

enum VIPixelStore { PixelStore0, PixelStore1, PixelStore2 };

struct VIMipLevel {
    char pad0[8];
    int offset;                 // 0x08
    int width;                  // 0x0C
    char pad10[8];
};

class VISurface {
public:
    int LockMipLevel(int level, int &width, VIPixelStore &store, unsigned char **data);

    char pad0[0x10];
    VIPixelStore mStore;        // 0x10
    char pad14[8];
    int mLocked;
    int mDirty;
    char pad24[0x1C];
    int mMipCount;              // 0x40
    VIMipLevel mMips[10];       // 0x44
    int mSize;                  // 0x134
    unsigned char *mData;
};

// Gives access to one mip level of a surface that is not locked yet: its width, its format and where its pixels are.
int VISurface::LockMipLevel(int level, int &width, VIPixelStore &store, unsigned char **data)
{
    if (mLocked != -1)
        return -1;
    mLocked = level;
    mDirty = 1;
    store = mStore;
    width = mMips[level].width;
    *data = mData + mMips[level].offset;
    return 0;
}

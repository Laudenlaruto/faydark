// srs/VISurface.

class VISurface {
public:
    int UnlockMipLevel(int level);
    char unknown0[0x1C];
    int locked;
};

int VISurface::UnlockMipLevel(int level)
{
    if (locked != level)
        return -1;
    locked = -1;
    return 0;
}

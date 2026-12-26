// srs/VISurface.

class VISurface {
public:
    int UnlockPalette();
    int ReorderPalette();
    char unknown0[0x1C];
    int lockedPalette;
    char unknown20[0x40 - 0x20];
    int palette;
};

int VISurface::UnlockPalette()
{
    if (lockedPalette != palette)
        return -1;
    ReorderPalette();
    lockedPalette = -1;
    return 0;
}

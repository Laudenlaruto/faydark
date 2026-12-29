// VISurface: its size and format, the header of its transfer, and its palette. The class is partial.

class VIRaster;
enum VIPixelStore { PIXEL_32 = 1, PIXEL_16, PIXEL_16S = 5 };
enum VIBitDepth { BITDEPTH_0, BITDEPTH_1, BITDEPTH_2, BITDEPTH_3, BITDEPTH_4 };

class VISurface {
public:
    int Init(VIRaster &raster, int newWidth, int newHeight, VIBitDepth depth, int newLevels);
    int LockPalette(int &count, VIPixelStore &store, unsigned char **colors);
    int ReorderPalette();
    int CalcSurfaceOffsets();
    int Allocate();
    int Deallocate();
    int SetDMAHeaders();

    int unknown0[2];
    int width;                  // 0x008
    int height;                 // 0x00C
    int format;                 // 0x010
    int unknown14[2];
    int locked;                 // 0x01C: the level that is locked, -1 for none
    int changed;                // 0x020
    int unknown24;
    int colors;                 // 0x028: of the palette, 0 for none
    int paletteOffset;          // 0x02C
    int paletteSize;            // 0x030
    int paletteFormat;          // 0x034
    int unknown38[2];
    int levels;                 // 0x040
    int unknown44[60];
    int size;                   // 0x134
    unsigned char *data;        // 0x138
};

// 12 instructions differ: retail keeps this in a0, ours moves it.
// The hardware wants the second and the third row of eight of every 32 colors the other way round.
int VISurface::ReorderPalette()
{
    if (format == PIXEL_32) {
        switch (paletteFormat) {
        case PIXEL_16S: {
            for (int i = 0; i < colors; i += 32) {
                unsigned short *a = (unsigned short *)(data + (paletteOffset + i * 2)) + 8;
                unsigned short *b = (unsigned short *)(data + (paletteOffset + i * 2)) + 16;
                for (int j = 0; j < 8; j++) {
                    unsigned short color = *a;
                    *a++ = *b;
                    *b++ = color;
                }
            }
            break;
        }
        case PIXEL_16: {
            for (int i = 0; i < colors; i += 32) {
                int *a = (int *)(data + (paletteOffset + i * 4)) + 8;
                int *b = (int *)(data + (paletteOffset + i * 4)) + 16;
                for (int j = 0; j < 8; j++) {
                    int color = *a;
                    *a++ = *b;
                    *b++ = color;
                }
            }
            break;
        }
        default:
            return -1;
        }
    }
    return 0;
}

int VISurface::Init(VIRaster &raster, int newWidth, int newHeight, VIBitDepth depth, int newLevels)
{
    if (Deallocate() < 0)
        return -1;
    width = newWidth;
    height = newHeight;
    levels = newLevels;
    switch (depth) {
    case BITDEPTH_4:
    case BITDEPTH_3:
        format = 2;
        colors = 0;
        paletteFormat = 2;
        break;
    case BITDEPTH_2:
        colors = 0;
        format = 5;
        paletteFormat = 2;
        break;
    case BITDEPTH_1:
        format = 1;
        colors = 256;
        paletteFormat = 2;
        break;
    case BITDEPTH_0:
        format = 0;
        colors = 16;
        paletteFormat = 2;
        break;
    default:
        return -1;
    }
    if (CalcSurfaceOffsets() < 0)
        return -1;
    if (Allocate() < 0)
        return -1;
    return SetDMAHeaders() < 0 ? -1 : 0;
}

#ifdef NONMATCHING
// The registers of store and pixels are the other way round.
int VISurface::LockPalette(int &count, VIPixelStore &store, unsigned char **pixels)
{
    if (locked != -1)
        return -1;
    ReorderPalette();
    locked = levels;
    changed = 1;
    if (!colors) {
        count = 0;
        *pixels = 0;
        store = (VIPixelStore)format;
    } else {
        count = colors;
        *pixels = data + paletteOffset;
        store = (VIPixelStore)paletteFormat;
    }
    return 0;
}
#endif

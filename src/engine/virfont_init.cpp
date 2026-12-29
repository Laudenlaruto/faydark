// VIRFont: a font of so many letters, and where each letter's picture stands. The class is partial.

class VIRaster;
class VIDictionary;
enum VIBitDepth { BITDEPTH_0 };

class VIRFont {
public:
    int Init(VIRaster &raster, VIDictionary &dictionary, int newCount, unsigned char *widths, int newHeight, VIBitDepth depth, int levels);
    int InitChars(unsigned char *widths);
    int CalcMaxWidth(int count, unsigned char *widths);
    int CreateResources(VIRaster &raster, VIDictionary &dictionary, int count, int height, VIBitDepth depth, int levels);
    int CalcDataSize(unsigned char *widths);
    int Allocate();
    int InitSlots(VIRaster &raster);

    struct Letter {
        int offset;             // 0x00: of its picture
        short pitch;            // 0x04: bytes of a row
        short unknown6;
        short slot;             // 0x08: -1 while it is not in the picture memory
        unsigned char width;    // 0x0A
    };

    int unknown0[5];
    int height;                 // 0x14
    int maxWidth;               // 0x18
    int format;                 // 0x1C
    int unknown20[2];
    int count;                  // 0x28
    int unknown2C[5];
    Letter *letters;            // 0x40: these are offsets until the data is there
    int f44;                    // 0x44
    int f48;                    // 0x48
    int pictures;               // 0x4C
    int size;                   // 0x50
    char *data;                 // 0x54
};

int VIRFont::InitChars(unsigned char *widths)
{
    int offset = pictures - (int)data;
    for (int i = 0; i < count; i++) {
        int pitch;
        switch (format) {
        case 0:
            if (widths[i] & 1)
                pitch = (widths[i] >> 1) + 1;
            else
                pitch = widths[i] >> 1;
            break;
        case 1:
            pitch = widths[i];
            break;
        case 4:
            pitch = widths[i] * 3;
            break;
        case 5:
            pitch = widths[i] * 2;
            break;
        case 2:
            pitch = widths[i] * 4;
            break;
        case 3:
            pitch = widths[i] * 4;
            break;
        case 6:
            pitch = widths[i] * 4;
            break;
        default:
            return -1;
        }
        letters[i].pitch = pitch;
        letters[i].width = widths[i];
        letters[i].offset = offset;
        letters[i].slot = -1;
        offset += pitch * height;
    }
    return 0;
}

int VIRFont::Init(VIRaster &raster, VIDictionary &dictionary, int newCount, unsigned char *widths, int newHeight, VIBitDepth depth, int levels)
{
    height = newHeight;
    count = newCount;
    if (CalcMaxWidth(newCount, widths) < 0)
        return -1;
    if (CreateResources(raster, dictionary, newCount, height, depth, levels) < 0)
        return -1;
    if (CalcDataSize(widths) < 0)
        return -1;
    if (Allocate() < 0)
        return -1;
    letters = (Letter *)(data + (int)letters);
    f44 = (int)data + f44;
    pictures = (int)data + pictures;
    f48 = (int)data + f48;
    if (InitSlots(raster) < 0)
        return -1;
    return InitChars(widths) < 0 ? -1 : 0;
}

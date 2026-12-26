// srs/VIRaster.

#include "vicontainers.h"

struct VIMaterialPal {
    char unknown0[0xC];
    int **entries;
};

struct VIFontObject;

struct VIPalEntry {
    VIMaterialPal *pal;
    int unknown4;
    int unknown8;
};

struct VIFontEntry {
    VIFontObject *font;
    int unknown4;
    int unknown8;
};

class VIRaster {
public:
    VIMaterialPal *MaterialPal(int index);
    VIFontObject *Font(int index);
    char unknown0[0x4BE8];
    VIArray<VIPalEntry> pals;
    char unknown4BF0[0x4C38 - 0x4BF0];
    VIArray<VIFontEntry> fonts;
};

VIMaterialPal *VIRaster::MaterialPal(int index)
{
    return pals[index].pal;
}

VIFontObject *VIRaster::Font(int index)
{
    return fonts[index].font;
}

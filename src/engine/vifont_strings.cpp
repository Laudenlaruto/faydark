// VIFont and VIUI: strings on the screen. The classes are partial.
#include "vimath.h"

extern "C" unsigned int VIHashResourceID(const char *name);

struct VIColor32F {
    float r, g, b, a;
    VIColor32F() {}
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

enum VIResourceType { RESOURCE_FONT = 12 };

class VIDictionary {
public:
    int FindTyped(unsigned int id, VIResourceType type, int &index);
};

class VIRaster {
public:
    int DrawString(int font, const VIVect2I &at, const VIColor32F &color, const unsigned short *text);
    int DrawString(int font, const VIVect2I &at, const VIColor32F &color, const char *text);
    int DrawCenteredString(int font, const VIVect2I &at, const VIColor32F &color, const unsigned short *text, unsigned int width);
    int DrawCenteredString(int font, const VIVect2I &at, const VIColor32F &color, const char *text, unsigned int width);
};

class VIFont {
public:
    int DrawString(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text, int x, int y);
    int DrawString(VIRaster *raster, VIDictionary *dictionary, const char *text, int x, int y);
    int DrawCenteredString(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text, int x, int y, unsigned int width);
    int DrawCenteredString(VIRaster *raster, VIDictionary *dictionary, const char *text, int x, int y, unsigned int width);

    static char sm_FontName[];

    VIColor32F color;           // 0x00
};

// Each function has its own static.
extern unsigned int sResourceID_1491 __asm__("ResourceID.1491");
extern unsigned int sResourceID_1495 __asm__("ResourceID.1495");
extern unsigned int sResourceID_1499 __asm__("ResourceID.1499");
extern unsigned int sResourceID_1503 __asm__("ResourceID.1503");

int VIFont::DrawString(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text, int x, int y)
{
    if (dictionary) {
        int font;
        sResourceID_1491 = VIHashResourceID(sm_FontName);
        if (dictionary->FindTyped(sResourceID_1491, RESOURCE_FONT, font))
            raster->DrawString(font, VIVect2I(x, y), color, text);
    }
    return 0;
}

int VIFont::DrawString(VIRaster *raster, VIDictionary *dictionary, const char *text, int x, int y)
{
    if (dictionary) {
        int font;
        sResourceID_1495 = VIHashResourceID(sm_FontName);
        if (dictionary->FindTyped(sResourceID_1495, RESOURCE_FONT, font))
            raster->DrawString(font, VIVect2I(x, y), color, text);
    }
    return 0;
}

int VIFont::DrawCenteredString(VIRaster *raster, VIDictionary *dictionary, const unsigned short *text, int x, int y, unsigned int width)
{
    if (dictionary) {
        int font;
        sResourceID_1499 = VIHashResourceID(sm_FontName);
        if (dictionary->FindTyped(sResourceID_1499, RESOURCE_FONT, font))
            raster->DrawCenteredString(font, VIVect2I(x, y), color, text, width);
    }
    return 0;
}

int VIFont::DrawCenteredString(VIRaster *raster, VIDictionary *dictionary, const char *text, int x, int y, unsigned int width)
{
    if (dictionary) {
        int font;
        sResourceID_1503 = VIHashResourceID(sm_FontName);
        if (dictionary->FindTyped(sResourceID_1503, RESOURCE_FONT, font))
            raster->DrawCenteredString(font, VIVect2I(x, y), color, text, width);
    }
    return 0;
}

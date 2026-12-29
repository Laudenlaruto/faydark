// VIRaster::CalcCenteredStringScreenRect: where DrawCenteredString() would draw a text. The class is partial.
#define VIVECT4_PROJECT
#include "vimath.h"
#include "vicontainers.h"
#include "vicolor.h"

struct _sceDmaTag {
    unsigned short count;       // 0x00: quadwords
    unsigned char mark;
    unsigned char id;           // 0x03
    _sceDmaTag *next;           // 0x04
    int p[2];
};

union VIVertexWord {
    float f[4];
    int i[4];
};

class VIRaster;

class VIRFont {
public:
    int Cache(VIRaster &raster, const char *text, int size, int *letters);
    int Cache(VIRaster &raster, const unsigned short *text, int size, int *letters);
    int GetStringWidth(const char *text, int size);

    struct Letter {
        int unknown0[2];
        unsigned short image;   // 0x08
        unsigned char width;    // 0x0A
    };
    struct Image {
        int unknown0[6];
        VIVect2 uv[4];          // 0x18: the corners
    };

    int unknown0[4];
    int material;               // 0x10
    int height;                 // 0x14
    int unknown18[10];
    Letter *letters;            // 0x40
    Image *images;              // 0x44
};

class VIRaster {
public:
    int CalcCenteredStringScreenRect(int font, const VIVect3 &at, const char *text, VIRect &rect);

    int unknown0[3];
    VIVect2 uv;                 // 0x000C
    VIVect3 normal;             // 0x0014
    VIColor32F color;           // 0x0020
    int vertexCount;            // 0x0030
    VIVertexWord *vertex;       // 0x0034
    VIVertexWord *first;        // 0x0038
    char pad3C[0x4544 - 0x3C];
    float middleX;              // 0x4544
    float middleY;              // 0x4548
    float scaleX;               // 0x454C
    float scaleY;               // 0x4550
    int width;                  // 0x4554
    int height;                 // 0x4558
    char pad455C[0x45DC - 0x455C];
    int building;               // 0x45DC
    int lightsDirty;            // 0x45E0
    int unknown45E4[2];
    int letters[256];           // 0x45EC: of the text that is drawn
    char pad49EC[0x4C24 - 0x49EC];
    _sceDmaTag *dmaTag;         // 0x4C24
    char pad4C28[0x4C34 - 0x4C28];
    VIPool<VIRFont *> fonts;    // 0x4C34
    int microcode;              // 0x4C4C
};

#define VIEW (*(VIMatrix44 *)0x70000000)
#define SCREEN (*(VIMatrix44 *)0x70000040)

int VIRaster::CalcCenteredStringScreenRect(int index, const VIVect3 &at, const char *text, VIRect &rect)
{
    VIVect4 point;
    VIVect2I place;
    VIRFont *font = fonts[index];
    point = at * VIEW;
    point = point * SCREEN;
    float scale = 1.0f / point[3];
    float halfWidth = width >> 1;
    float halfHeight = height >> 1;
    point *= scale;
    place[0] = (int)(point[0] * halfWidth + halfWidth);
    place[1] = (int)(-point[1] * halfHeight + halfHeight);
    int length = font->GetStringWidth(text, 1);
    rect.min.Set(place[0] - (length >> 1), place[1]);
    rect.min[1] -= font->height >> 1;
    rect.max = rect.min;
    rect.max[0] += length;
    rect.max[1] += font->height;
    return 0;
}

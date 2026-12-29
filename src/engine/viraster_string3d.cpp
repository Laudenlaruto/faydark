// VIRaster::DrawCenteredString for a place in the world: text around the point of the screen where it appears. The class is partial.
#define VIVECT4_PROJECT
#include "vimath.h"
#include "vicontainers.h"

struct VIColor32F {
    float r, g, b, a;
};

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
    int DrawCenteredString(int font, const VIVect3 &at, const VIColor32F &newColor, const char *text);
    int Store2D();
    int Restore2D();
    int AddMaterial(int material, _sceDmaTag **tag);
    int UploadRasterMicro(_sceDmaTag **tag);
    int UploadMatrices(_sceDmaTag **tag);
    int CalcMatrices();
    int Vertex(const VIVect3 &at);
    int EndTriFan();
    int BeginTriFan()
    {
        if (microcode != 1)
            UploadRasterMicro(&dmaTag);
        if (lightsDirty) {
            CalcMatrices();
            UploadMatrices(&dmaTag);
        }
        vertexCount = 0;
        first = (VIVertexWord *)dmaTag;
        building = 2;
        first++;
        vertex = first + 2;
        return 0;
    }
    int Color(const VIColor32F &newColor)
    {
        color = newColor;
        return 0;
    }
    int UV(const VIVect2 &newUV)
    {
        uv = newUV;
        return 0;
    }
    // a point of the screen, z as the matrices left it
    int Vertex(int x, int y, float z)
    {
        return Vertex(VIVect3((x - middleX + 0.5f) * scaleX, (y - middleY + 0.5f) * -scaleY, z));
    }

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

int VIRaster::DrawCenteredString(int index, const VIVect3 &at, const VIColor32F &newColor, const char *text)
{
    VIVect2I min;
    VIVect2I max;
    VIVect2I place;
    VIVect4 point;
    VIRFont *font = fonts[index];
    int count = font->Cache(*this, text, 256, letters);
    if (count < 0)
        return -1;
    if (AddMaterial(font->material, &dmaTag) < 0)
        return -1;
    point = at * VIEW;
    point = point * SCREEN;
    float scale = 1.0f / point[3];
    float halfWidth = width >> 1;
    float halfHeight = height >> 1;
    point *= scale;
    place[0] = (int)(point[0] * halfWidth + halfWidth);
    place[1] = (int)(-point[1] * halfHeight + halfHeight);
    Store2D();
    VIEW.Identity();
    SCREEN.Identity();
    lightsDirty = 1;
    int i;
    int letter;
    int length = 0;
    for (i = 0; i < count; i++) {
        letter = letters[i];
        length += font->letters[letter].width + 1;
    }
    min = place;
    min[0] -= length >> 1;
    min[1] -= font->height >> 1;
    max = min;
    max[1] += font->height;
    for (i = 0; i < count; i++) {
        BeginTriFan();
        letter = letters[i];
        int image = font->letters[letter].image;
        Color(newColor);
        max[0] = min[0] + font->letters[letters[i]].width;
        UV(font->images[image].uv[0]);
        Vertex(min[0], min[1], point[2]);
        UV(font->images[image].uv[1]);
        Vertex(max[0], min[1], point[2]);
        UV(font->images[image].uv[2]);
        Vertex(max[0], max[1], point[2]);
        UV(font->images[image].uv[3]);
        Vertex(min[0], max[1], point[2]);
        EndTriFan();
        min[0] = max[0] + 1;
    }
    Restore2D();
    return 0;
}

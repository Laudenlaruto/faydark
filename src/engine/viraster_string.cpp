// VIRaster: text, a fan of four vertices for every letter. The class is partial.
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
    int DrawString(int font, const VIVect2I &at, const VIColor32F &newColor, const char *text);
    int DrawString(int font, const VIVect2I &at, const VIColor32F &newColor, const unsigned short *text);
    int DrawCenteredString(int font, const VIVect2I &at, const VIColor32F &newColor, const char *text, unsigned int how);
    int DrawCenteredString(int font, const VIVect2I &at, const VIColor32F &newColor, const unsigned short *text, unsigned int how);
    int AddMaterial(int material, _sceDmaTag **tag);
    int UploadRasterMicro(_sceDmaTag **tag);
    int UploadMatrices(_sceDmaTag **tag);
    int CalcMatrices();
    int Vertex(const VIVect2I &at);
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

    int unknown0[3];
    VIVect2 uv;                 // 0x000C
    VIVect3 normal;             // 0x0014
    VIColor32F color;           // 0x0020
    int vertexCount;            // 0x0030
    VIVertexWord *vertex;       // 0x0034
    VIVertexWord *first;        // 0x0038
    char pad3C[0x45DC - 0x3C];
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

int VIRaster::DrawString(int index, const VIVect2I &at, const VIColor32F &newColor, const char *text)
{
    VIVect2I min;
    VIVect2I max;
    VIRFont *font = fonts[index];
    int count = font->Cache(*this, text, 256, letters);
    if (count < 0)
        return -1;
    if (AddMaterial(font->material, &dmaTag) < 0)
        return -1;
    min = at;
    max = min;
    max[1] += font->height;
    for (int i = 0; i < count; i++) {
        BeginTriFan();
        int image = font->letters[letters[i]].image;
        Color(newColor);
        max[0] = min[0] + font->letters[letters[i]].width;
        UV(font->images[image].uv[0]);
        Vertex(min);
        UV(font->images[image].uv[1]);
        Vertex(VIVect2I(max[0], min[1]));
        UV(font->images[image].uv[2]);
        Vertex(max);
        UV(font->images[image].uv[3]);
        Vertex(VIVect2I(min[0], max[1]));
        EndTriFan();
        min[0] = max[0] + 1;
    }
    return 0;
}

int VIRaster::DrawString(int index, const VIVect2I &at, const VIColor32F &newColor, const unsigned short *text)
{
    VIVect2I min;
    VIVect2I max;
    VIRFont *font = fonts[index];
    int count = font->Cache(*this, text, 256, letters);
    if (count < 0)
        return -1;
    if (AddMaterial(font->material, &dmaTag) < 0)
        return -1;
    min = at;
    max = min;
    max[1] += font->height;
    for (int i = 0; i < count; i++) {
        BeginTriFan();
        int image = font->letters[letters[i]].image;
        Color(newColor);
        max[0] = min[0] + font->letters[letters[i]].width;
        UV(font->images[image].uv[0]);
        Vertex(min);
        UV(font->images[image].uv[1]);
        Vertex(VIVect2I(max[0], min[1]));
        UV(font->images[image].uv[2]);
        Vertex(max);
        UV(font->images[image].uv[3]);
        Vertex(VIVect2I(min[0], max[1]));
        EndTriFan();
        min[0] = max[0] + 1;
    }
    return 0;
}

// 228/237: the registers in the loop over the widths.
int VIRaster::DrawCenteredString(int index, const VIVect2I &at, const VIColor32F &newColor, const char *text, unsigned int how)
{
    VIVect2I min;
    VIVect2I max;
    VIRFont *font = fonts[index];
    int count = font->Cache(*this, text, 256, letters);
    if (count < 0)
        return -1;
    if (AddMaterial(font->material, &dmaTag) < 0)
        return -1;
    int i;
    int letter;
    int width = 0;
    for (i = 0; i < count; i++) {
        letter = letters[i];
        width += font->letters[letter].width + 1;
    }
    min = at;
    switch (how) {
    case 1:
        min[1] -= font->height >> 1;
        break;
    case 2:
        min[0] -= width >> 1;
        break;
    case 0:
    case 3:
        min[0] -= width >> 1;
        min[1] -= font->height >> 1;
        break;
    default:
        return -1;
    }
    max = min;
    max[1] += font->height;
    for (i = 0; i < count; i++) {
        BeginTriFan();
        letter = letters[i];
        int image = font->letters[letter].image;
        Color(newColor);
        max[0] = min[0] + font->letters[letters[i]].width;
        UV(font->images[image].uv[0]);
        Vertex(min);
        UV(font->images[image].uv[1]);
        Vertex(VIVect2I(max[0], min[1]));
        UV(font->images[image].uv[2]);
        Vertex(max);
        UV(font->images[image].uv[3]);
        Vertex(VIVect2I(min[0], max[1]));
        EndTriFan();
        min[0] = max[0] + 1;
    }
    return 0;
}

// As the one above.
int VIRaster::DrawCenteredString(int index, const VIVect2I &at, const VIColor32F &newColor, const unsigned short *text, unsigned int how)
{
    VIVect2I min;
    VIVect2I max;
    VIRFont *font = fonts[index];
    int count = font->Cache(*this, text, 256, letters);
    if (count < 0)
        return -1;
    if (AddMaterial(font->material, &dmaTag) < 0)
        return -1;
    int i;
    int letter;
    int width = 0;
    for (i = 0; i < count; i++) {
        letter = letters[i];
        width += font->letters[letter].width + 1;
    }
    min = at;
    switch (how) {
    case 1:
        min[1] -= font->height >> 1;
        break;
    case 2:
        min[0] -= width >> 1;
        break;
    case 0:
    case 3:
        min[0] -= width >> 1;
        min[1] -= font->height >> 1;
        break;
    default:
        return -1;
    }
    max = min;
    max[1] += font->height;
    for (i = 0; i < count; i++) {
        BeginTriFan();
        letter = letters[i];
        int image = font->letters[letter].image;
        Color(newColor);
        max[0] = min[0] + font->letters[letters[i]].width;
        UV(font->images[image].uv[0]);
        Vertex(min);
        UV(font->images[image].uv[1]);
        Vertex(VIVect2I(max[0], min[1]));
        UV(font->images[image].uv[2]);
        Vertex(max);
        UV(font->images[image].uv[3]);
        Vertex(VIVect2I(min[0], max[1]));
        EndTriFan();
        min[0] = max[0] + 1;
    }
    return 0;
}

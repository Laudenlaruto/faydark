// VIRaster: pictures drawn flat on the screen, as they are, in part or stretched. The classes are partial.
#include "vicontainers.h"
#include "vimath.h"

struct _sceDmaTag;
enum VIAlphaBlendMode { VIALPHABLEND_NONE };

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    const float &operator[](int i) const { return (&r)[i]; }
};

struct VIRasterSurface {
    int unknown0[2];
    int width;                  // 0x08
    int height;                 // 0x0C
};

class VIMaterial {
public:
    int SetDither(int on);

    int unknown0[8];
    int dirty;                  // 0x20
    int unknown24[3];
    int surface;                // 0x30
    int unknown34[2];
    int blendMode;              // 0x3C
};

union VIVertexWord {
    float f[4];
    int i[4];
};

class VIRaster {
public:
    int Blit(int surface, unsigned int flags, const VIVect2I &at, VIAlphaBlendMode mode, float alpha);
    int Blit(int surface, unsigned int flags, const VIVect2I &at, const VIVect2I &from, const VIVect2I &size, VIAlphaBlendMode mode, float alpha);
    int StretchBlit(int surface, unsigned int flags, const VIVect2I &at, const VIVect2I &toSize, const VIVect2I &from, const VIVect2I &size, VIAlphaBlendMode mode, float alpha);
    int AddMaterial(int material, _sceDmaTag **tag);
    int UploadRasterMicro(_sceDmaTag **tag);
    int BlitBegin(_sceDmaTag **tag);
    int BlitEnd(_sceDmaTag **tag);
    void FlushDMABufferIfFull();

    // corner i of the picture: four quadwords, all but the second, the place in the texture
    void BlitVertex(int i, const VIVect2I &at, const VIVect3 &normal, const VIColor32F &color)
    {
        vertex[i * 4].f[0] = (at[0] - middleX + 0.5f) * scaleX;
        vertex[i * 4].f[1] = (at[1] - middleY + 0.5f) * -scaleY;
        vertex[i * 4].f[2] = 0.0f;
        vertex[i * 4].f[3] = 1.0f;
        vertex[i * 4 + 2].f[0] = normal[0];
        vertex[i * 4 + 2].f[1] = normal[1];
        vertex[i * 4 + 2].f[2] = normal[2];
        vertex[i * 4 + 2].f[3] = 0.0f;
        vertex[i * 4 + 3].f[0] = color[0];
        vertex[i * 4 + 3].f[1] = color[1];
        vertex[i * 4 + 3].f[2] = color[2];
        vertex[i * 4 + 3].f[3] = color[3];
        ++vertexCount;
    }

    int unknown0[12];
    int vertexCount;            // 0x0030
    VIVertexWord *vertex;       // 0x0034
    char pad38[0x4544 - 0x38];
    float middleX;              // 0x4544
    float middleY;              // 0x4548
    float scaleX;               // 0x454C
    float scaleY;               // 0x4550
    char pad4554[0x45B8 - 0x4554];
    int blitMaterial;           // 0x45B8
    int blitSurface;            // 0x45BC
    int blitMode;               // 0x45C0
    char pad45C4[0x4BB4 - 0x45C4];
    VIPool<VIRasterSurface *> surfaces; // 0x4BB4
    char pad4BCC[0x4C24 - 0x4BCC];
    _sceDmaTag *dmaTag;         // 0x4C24
    char pad4C28[0x4C4C - 0x4C28];
    int micro;                  // 0x4C4C: the program in VU1, 1 for the raster's own
};

int VIRaster::Blit(int surface, unsigned int flags, const VIVect2I &at, VIAlphaBlendMode mode, float alpha)
{
    VIVect2I p;
    VIColor32F color;
    VIVect3 normal;
    VIRasterSurface *picture = surfaces[surface];
    VIMaterial *material = (VIMaterial *)blitMaterial;
    if (micro != 1)
        UploadRasterMicro(&dmaTag);
    material->surface = surface;
    material->blendMode = mode;
    if (flags & 4)
        material->SetDither(0);
    else
        material->SetDither(1);
    if (surface != blitSurface || mode != blitMode) {
        blitMode = mode;
        material->dirty = 1;
        blitSurface = surface;
    }
    if (AddMaterial(blitMaterial, &dmaTag) < 0)
        return -1;
    if (BlitBegin(&dmaTag) < 0)
        return -1;
    color.Set(1.0f, 1.0f, 1.0f, alpha);
    normal.Set(0.0f, 0.0f, 0.0f);
    p = at;
    BlitVertex(0, p, normal, color);
    p[0] += picture->width;
    BlitVertex(1, p, normal, color);
    p[1] += picture->height;
    BlitVertex(2, p, normal, color);
    p[0] = at[0];
    BlitVertex(3, p, normal, color);
    switch (flags & 3) {
    case 0:
        vertex[1].f[0] = 0.0f;
        vertex[1].f[1] = 0.0f;
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = 1.0f;
        vertex[5].f[1] = 0.0f;
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = 1.0f;
        vertex[9].f[1] = 1.0f;
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = 0.0f;
        vertex[13].f[1] = 1.0f;
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    case 1:
        vertex[1].f[0] = 1.0f;
        vertex[1].f[1] = 0.0f;
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = 0.0f;
        vertex[5].f[1] = 0.0f;
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = 0.0f;
        vertex[9].f[1] = 1.0f;
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = 1.0f;
        vertex[13].f[1] = 1.0f;
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    case 2:
        vertex[1].f[0] = 0.0f;
        vertex[1].f[1] = 1.0f;
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = 1.0f;
        vertex[5].f[1] = 1.0f;
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = 1.0f;
        vertex[9].f[1] = 0.0f;
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = 0.0f;
        vertex[13].f[1] = 0.0f;
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    case 3:
        vertex[1].f[0] = 1.0f;
        vertex[1].f[1] = 1.0f;
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = 0.0f;
        vertex[5].f[1] = 1.0f;
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = 0.0f;
        vertex[9].f[1] = 0.0f;
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = 1.0f;
        vertex[13].f[1] = 0.0f;
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    }
    vertex += 16;
    if (BlitEnd(&dmaTag) < 0)
        return -1;
    material->surface = -1;
    FlushDMABufferIfFull();
    return 0;
}

#ifdef NONMATCHING
// 654/658 and 661/666: only the order of the stores that clear p and color in the first block differs.
int VIRaster::Blit(int surface, unsigned int flags, const VIVect2I &at, const VIVect2I &from, const VIVect2I &size, VIAlphaBlendMode mode, float alpha)
{
    VIVect2I p;
    VIColor32F color;
    VIVect3 normal;
    VIVect2 scale;
    VIRasterSurface *picture = surfaces[surface];
    VIMaterial *material = (VIMaterial *)blitMaterial;
    if (micro != 1)
        UploadRasterMicro(&dmaTag);
    material->surface = surface;
    material->blendMode = mode;
    if (flags & 4)
        material->SetDither(0);
    else
        material->SetDither(1);
    if (surface != blitSurface || mode != blitMode) {
        blitMode = mode;
        material->dirty = 1;
        blitSurface = surface;
    }
    if (AddMaterial(blitMaterial, &dmaTag) < 0)
        return -1;
    if (BlitBegin(&dmaTag) < 0)
        return -1;
    color.Set(1.0f, 1.0f, 1.0f, alpha);
    normal.Set(0.0f, 0.0f, 0.0f);
    scale[0] = 1.0f / picture->width;
    scale[1] = 1.0f / picture->height;
    p = at;
    BlitVertex(0, p, normal, color);
    p[0] += size[0];
    BlitVertex(1, p, normal, color);
    p[1] += size[1];
    BlitVertex(2, p, normal, color);
    p[0] = at[0];
    BlitVertex(3, p, normal, color);
    switch (flags & 3) {
    case 0:
        vertex[1].f[0] = from[0] * scale[0];
        vertex[1].f[1] = from[1] * scale[1];
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = (from[0] + size[0]) * scale[0];
        vertex[5].f[1] = from[1] * scale[1];
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = (from[0] + size[0]) * scale[0];
        vertex[9].f[1] = (from[1] + size[1]) * scale[1];
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = from[0] * scale[0];
        vertex[13].f[1] = (from[1] + size[1]) * scale[1];
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    case 1:
        vertex[1].f[0] = (from[0] + size[0]) * scale[0];
        vertex[1].f[1] = from[1] * scale[1];
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = from[0] * scale[0];
        vertex[5].f[1] = from[1] * scale[1];
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = from[0] * scale[0];
        vertex[9].f[1] = (from[1] + size[1]) * scale[1];
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = (from[0] + size[0]) * scale[0];
        vertex[13].f[1] = (from[1] + size[1]) * scale[1];
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    case 2:
        vertex[1].f[0] = from[0] * scale[0];
        vertex[1].f[1] = (from[1] + size[1]) * scale[1];
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = (from[0] + size[0]) * scale[0];
        vertex[5].f[1] = (from[1] + size[1]) * scale[1];
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = (from[0] + size[0]) * scale[0];
        vertex[9].f[1] = from[1] * scale[1];
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = from[0] * scale[0];
        vertex[13].f[1] = from[1] * scale[1];
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    case 3:
        vertex[1].f[0] = (from[0] + size[0]) * scale[0];
        vertex[1].f[1] = (from[1] + size[1]) * scale[1];
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = from[0] * scale[0];
        vertex[5].f[1] = (from[1] + size[1]) * scale[1];
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = from[0] * scale[0];
        vertex[9].f[1] = from[1] * scale[1];
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = (from[0] + size[0]) * scale[0];
        vertex[13].f[1] = from[1] * scale[1];
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    }
    vertex += 16;
    if (BlitEnd(&dmaTag) < 0)
        return -1;
    material->surface = -1;
    FlushDMABufferIfFull();
    return 0;
}

int VIRaster::StretchBlit(int surface, unsigned int flags, const VIVect2I &at, const VIVect2I &toSize, const VIVect2I &from, const VIVect2I &size, VIAlphaBlendMode mode, float alpha)
{
    VIVect2I p;
    VIColor32F color;
    VIVect3 normal;
    VIVect2 scale;
    VIRasterSurface *picture = surfaces[surface];
    VIMaterial *material = (VIMaterial *)blitMaterial;
    if (micro != 1)
        UploadRasterMicro(&dmaTag);
    material->surface = surface;
    material->blendMode = mode;
    if (flags & 4)
        material->SetDither(0);
    else
        material->SetDither(1);
    if (surface != blitSurface || mode != blitMode) {
        blitMode = mode;
        material->dirty = 1;
        blitSurface = surface;
    }
    if (AddMaterial(blitMaterial, &dmaTag) < 0)
        return -1;
    if (BlitBegin(&dmaTag) < 0)
        return -1;
    color.Set(1.0f, 1.0f, 1.0f, alpha);
    normal.Set(0.0f, 0.0f, 0.0f);
    scale[0] = 1.0f / picture->width;
    scale[1] = 1.0f / picture->height;
    p = at;
    BlitVertex(0, p, normal, color);
    p[0] += toSize[0];
    BlitVertex(1, p, normal, color);
    p[1] += toSize[1];
    BlitVertex(2, p, normal, color);
    p[0] = at[0];
    BlitVertex(3, p, normal, color);
    switch (flags & 3) {
    case 0:
        vertex[1].f[0] = from[0] * scale[0];
        vertex[1].f[1] = from[1] * scale[1];
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = (from[0] + size[0]) * scale[0];
        vertex[5].f[1] = from[1] * scale[1];
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = (from[0] + size[0]) * scale[0];
        vertex[9].f[1] = (from[1] + size[1]) * scale[1];
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = from[0] * scale[0];
        vertex[13].f[1] = (from[1] + size[1]) * scale[1];
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    case 1:
        vertex[1].f[0] = (from[0] + size[0]) * scale[0];
        vertex[1].f[1] = from[1] * scale[1];
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = from[0] * scale[0];
        vertex[5].f[1] = from[1] * scale[1];
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = from[0] * scale[0];
        vertex[9].f[1] = (from[1] + size[1]) * scale[1];
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = (from[0] + size[0]) * scale[0];
        vertex[13].f[1] = (from[1] + size[1]) * scale[1];
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    case 2:
        vertex[1].f[0] = from[0] * scale[0];
        vertex[1].f[1] = (from[1] + size[1]) * scale[1];
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = (from[0] + size[0]) * scale[0];
        vertex[5].f[1] = (from[1] + size[1]) * scale[1];
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = (from[0] + size[0]) * scale[0];
        vertex[9].f[1] = from[1] * scale[1];
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = from[0] * scale[0];
        vertex[13].f[1] = from[1] * scale[1];
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    case 3:
        vertex[1].f[0] = (from[0] + size[0]) * scale[0];
        vertex[1].f[1] = (from[1] + size[1]) * scale[1];
        vertex[1].f[2] = 1.0f;
        vertex[1].f[3] = 0.0f;
        vertex[5].f[0] = from[0] * scale[0];
        vertex[5].f[1] = (from[1] + size[1]) * scale[1];
        vertex[5].f[2] = 1.0f;
        vertex[5].f[3] = 0.0f;
        vertex[9].f[0] = from[0] * scale[0];
        vertex[9].f[1] = from[1] * scale[1];
        vertex[9].f[2] = 1.0f;
        vertex[9].f[3] = 0.0f;
        vertex[13].f[0] = (from[0] + size[0]) * scale[0];
        vertex[13].f[1] = from[1] * scale[1];
        vertex[13].f[2] = 1.0f;
        vertex[13].f[3] = 0.0f;
        break;
    }
    vertex += 16;
    if (BlitEnd(&dmaTag) < 0)
        return -1;
    material->surface = -1;
    FlushDMABufferIfFull();
    return 0;
}
#endif

// VISimpleSprite: drawing, and queries. The classes are partial.
#include "vimath.h"

class VICamera;
class VIQueryTriList;

class VIMaterial {
public:
    int SetDither(int dither);
};

class VIRaster {
public:
    int DrawPrimBuffer(int buffer, int palette, unsigned int flags);
    int DrawPrimBuffer(int buffer, int colors, int palette, unsigned int flags);
    int GetMaterialPalSize(int palette);
    VIMaterial *GetMaterialPalEntry(int palette, int index);
};

class VICollide {
public:
    void SetWorld(const VIMatrix44 &transform);
    int QueryObj(const VIBBox &box, VIQueryTriList &list, int buffer);
};

class VIScene {
public:
    int GetNextColorBuffer();

    char pad0[19364];
    VICollide *collide;         // 0x4BA4
};

class VISimpleSprite {
public:
    int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    int QueryIntersection(const VIBBox &box, VIQueryTriList &list, const VIMatrix44 &transform, VIScene &scene);
    int SetMaterialPalDither(int dither, VIRaster &raster);

    char pad0[64];
    int primBuffer;             // 0x40
    int collBuffer;             // 0x44
    int materialPal;            // 0x48
};

int VISimpleSprite::Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags)
{
    int colors = scene.GetNextColorBuffer();
    if (colors >= 0)
        return raster.DrawPrimBuffer(primBuffer, colors, materialPal, flags);
    return raster.DrawPrimBuffer(primBuffer, materialPal, flags);
}

int VISimpleSprite::QueryIntersection(const VIBBox &box, VIQueryTriList &list, const VIMatrix44 &transform, VIScene &scene)
{
    VICollide *collide = scene.collide;
    collide->SetWorld(transform);
    return collide->QueryObj(box, list, collBuffer);
}

int VISimpleSprite::SetMaterialPalDither(int dither, VIRaster &raster)
{
    for (int i = 0; i < raster.GetMaterialPalSize(materialPal); i++)
        raster.GetMaterialPalEntry(materialPal, i)->SetDither(dither);
    return 0;
}

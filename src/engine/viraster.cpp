// Small members of srs/VIRaster_2 to VIRaster_5.
#pragma implementation "viraster.h"
#include "viraster.h"

extern "C" {
void sceVu0CopyMatrix(void *dst, const void *src);
void *memcpy(void *, const void *, unsigned int);
}
void VIEEDMASync(int n);

// Scratchpad layout used by the microprograms.
#define SPR_MODELVIEW ((VIMatrix44 *)0x70000000)
#define SPR_PROJECTION ((VIMatrix44 *)0x70000040)
#define SPR_AMBIENT ((VIColor32F *)0x700001E0)
#define SPR_STATIC_LIGHTING ((VIColor32F *)0x70000200)
#define SPR_LIGHT_ON ((char *)0x70000222)

int VIRaster::Close()
{
    VIEEDMASync(1);
    return Clear() < 0 ? -1 : 0;
}

int VIRaster::Reset()
{
    VIEEDMASync(1);
    if (Clear() < 0)
        return -1;
    return Init() < 0 ? -1 : 0;
}

int VIRaster::SetScreenResolution(int width, int height)
{
    if (width != 640 || height != 448)
        return -1;
    return 0;
}

VIMatrix44 *VIRaster::GetModelView() const
{
    return SPR_MODELVIEW;
}

int VIRaster::SetModelView(const VIMatrix44 &m)
{
    sceVu0CopyMatrix(SPR_MODELVIEW, &m);
    lightsDirty = 1;
    matrixDirty = 1;
    return 0;
}

VIMatrix44 *VIRaster::GetProjection() const
{
    return SPR_PROJECTION;
}

int VIRaster::SetProjection(const VIMatrix44 &m)
{
    sceVu0CopyMatrix(SPR_PROJECTION, &m);
    lightsDirty = 1;
    matrixDirty = 1;
    return 0;
}

int VIRaster::SetPreTranslations(int count, VIVect3 *t, const VIVect3 &o)
{
    origin = o;
    preTranslated = 1;
    memcpy(translations, t, count * sizeof(VIVect3));
    return 0;
}

int VIRaster::GetViewport(int &left, int &top, int &right, int &bottom) const
{
    left = viewX;
    top = viewY;
    right = viewX + viewWidth - 1;
    bottom = viewY + viewHeight - 1;
    return 0;
}

int VIRaster::End2D()
{
    in2D = 0;
    Restore2D();
    return 0;
}

int VIRaster::UV(const VIVect2 &v)
{
    uv = v;
    return 0;
}

int VIRaster::Normal(const VIVect3 &n)
{
    normal = n;
    return 0;
}

int VIRaster::Color(const VIColor32F &c)
{
    color = c;
    return 0;
}

VIRasterPrimBuffer *VIRaster::PrimBuffer(int i)
{
    return primBuffers[i];
}

int VIRaster::SharePrimBuffer(int i)
{
    primBuffers[i]->refCount++;
    return 0;
}

VIRasterColorBuffer *VIRaster::ColorBuffer(int i)
{
    return colorBuffers[i];
}

int VIRaster::ShareColorBuffer(int i)
{
    colorBuffers[i]->refCount++;
    return 0;
}

VIRasterSurface *VIRaster::Surface(int i)
{
    return surfaces[i];
}

int VIRaster::ShareSurface(int i)
{
    surfaces[i]->refCount++;
    return 0;
}

int VIRaster::Material(int material)
{
    return material;
}

int VIRaster::ShareMaterial(int material)
{
    ((VIRasterMaterial *)material)->refCount++;
    return 0;
}

int VIRaster::MaterialHasDepthSort(int material)
{
    return ((VIRasterMaterial *)material)->depthSort == 0;
}

int VIRaster::SetSolidFillMaterial()
{
    return SetMaterial(solidFillMaterial) < 0 ? -1 : 0;
}

int VIRaster::SetSolidFillUIMaterial()
{
    return SetMaterial(solidFillUIMaterial) < 0 ? -1 : 0;
}

int VIRaster::SetSolidFillUIAVGMaterial()
{
    return SetMaterial(solidFillUIAVGMaterial) < 0 ? -1 : 0;
}

int VIRaster::SetWireframeMaterial()
{
    return SetMaterial(wireframeMaterial) < 0 ? -1 : 0;
}

int VIRaster::SetPortalMaterial()
{
    return SetMaterial(portalMaterial) < 0 ? -1 : 0;
}

int VIRaster::SetWireframe(int enable)
{
    wireframe = enable;
    SetOverrideMaterial();
    return 0;
}

int VIRaster::SetSolidFill(int enable)
{
    solidFill = enable;
    SetOverrideMaterial();
    return 0;
}

int VIRaster::GetMaterialPalSize(int pal)
{
    return materialPals[pal]->size;
}

#ifdef NONMATCHING
// Register allocation differs (retail keeps the palette in a0).
int VIRaster::GetMaterialPalEntry(int pal, int i)
{
    return materialPals[pal]->entries[i];
}
#endif

int VIRaster::GetWidth(int font, char c)
{
    return fonts[font]->GetWidth(c) + 1;
}

int VIRaster::GetWidth(int font, unsigned short c)
{
    return fonts[font]->GetWidth(c) + 1;
}

int VIRaster::GetStringWidth(int font, const char *s)
{
    return fonts[font]->GetStringWidth(s, 1);
}

int VIRaster::GetStringWidth(int font, const unsigned short *s)
{
    return fonts[font]->GetStringWidth(s, 1);
}

int VIRaster::GetPointSize(int font)
{
    return fonts[font]->pointSize;
}

int VIRaster::SetMultiTexture(int enable)
{
    multiTexture = enable;
    return 0;
}

int VIRaster::SetTime(long t)
{
    time = t;
    return 0;
}

int VIRaster::SetAmbient(const VIColor32F &c)
{
    *SPR_AMBIENT = c;
    lightsDirty = 1;
    return 0;
}

int VIRaster::EnableDirLight(int i, int enable)
{
    SPR_LIGHT_ON[i] = enable;
    lightsDirty = 1;
    return 0;
}

int VIRaster::EnableAllDirLights(int enable)
{
    lightsDirty = 1;
    return 0;
}

int VIRaster::EnablePointLight(int i, int enable)
{
    SPR_LIGHT_ON[i] = enable;
    lightsDirty = 1;
    return 0;
}

#ifdef NONMATCHING
// The result's `move v0,zero` is scheduled two stores later in retail.
int VIRaster::EnableAllLights(int enable)
{
    EnableAmbient(enable);
    EnableSunLight(enable);
    return EnableAllPointLights(enable);
}
#endif

int VIRaster::SetStaticLighting(const VIColor32F &c)
{
    *SPR_STATIC_LIGHTING = c;
    return 0;
}

VIColor32F *VIRaster::GetStaticLighting() const
{
    return SPR_STATIC_LIGHTING;
}

#ifdef NONMATCHING
// Only the order of the final register restores differs.
void VIRaster::SetZBias(int bias)
{
    if (bias > 0)
        zBias = bias * 166.0f;
    else
        zBias = 0.0f;
    CalcClipToScreen();
    lightsDirty = 1;
}
#endif

long VIRaster::GetZBufferReg() const
{
    return DBuffer.zbuffer;
}

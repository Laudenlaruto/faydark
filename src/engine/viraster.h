// VIRaster, the Snowblind renderer (srs/VIRaster*). Only the members the decompiled code touches are placed.
#ifndef VIRASTER_H
#define VIRASTER_H

#pragma interface

#include "vimath.h"
#include "vicontainers.h"
#include "viparticle.h"

class VIBBox;
class VIMaterialPal;
class VIPickSegment;
class VIPrimBuffer;
struct _sceDmaTag;

class VIRFont {
public:
    int GetWidth(char c);
    int GetWidth(unsigned short c);
    int GetStringWidth(const char *s, int flags);
    int GetStringWidth(const unsigned short *s, int flags);

    int unknown0[5];
    int pointSize;                  // 0x14
};

// Reference-counted objects the raster hands out; only the count is placed.
struct VIRasterPrimBuffer { int unknown0; int refCount; };
struct VIRasterColorBuffer { int unknown0; int refCount; };
struct VIRasterSurface { int unknown0; int refCount; };
struct VIRasterMaterial {
    int unknown0;
    int refCount;                   // 0x04
    int unknown8[13];
    int depthSort;                  // 0x3C
};
struct VIRasterPal {
    int unknown0;
    int refCount;                   // 0x04
    int size;                       // 0x08
    int *entries;                   // 0x0C
};

// The GS double buffer (sceGsDBuffDc); only the Z buffer register is named.
struct VIRasterDBuffer {
    long unknown0[60];
    long zbuffer;                   // 0x1E0
};

class VIRaster {
public:
    static VIRasterDBuffer DBuffer;

    int Init(void *mem, int width, int height, int flags);
    int Init();
    int Clear();
    int Close();
    int Reset();
    int SetScreenResolution(int width, int height);

    VIMatrix44 *GetModelView() const;
    int SetModelView(const VIMatrix44 &m);
    VIMatrix44 *GetProjection() const;
    int SetProjection(const VIMatrix44 &m);
    int SetPreTranslations(int count, VIVect3 *translations, const VIVect3 &origin);
    int GetViewport(int &left, int &top, int &right, int &bottom) const;
    int NumTextureSwaps();
    int End2D();
    int Restore2D();

    int UV(const VIVect2 &uv);
    int Normal(const VIVect3 &n);
    int Color(const VIColor32F &c);

    VIRasterPrimBuffer *PrimBuffer(int i);
    int SharePrimBuffer(int i);
    VIRasterColorBuffer *ColorBuffer(int i);
    int ShareColorBuffer(int i);
    VIRasterSurface *Surface(int i);
    int ShareSurface(int i);
    int Material(int material);
    // Inline in retail too: the solid-fill setters have it expanded.
    int SetMaterial(int material)
    {
        if (AddMaterial(material, &dmaTag) < 0)
            return -1;
        FlushDMABufferIfFull();
        return 0;
    }
    int ShareMaterial(int material);
    int MaterialHasDepthSort(int material);
    int AddMaterial(int material, _sceDmaTag **tag);
    void FlushDMABufferIfFull();
    int SetSolidFillMaterial();
    int SetSolidFillUIMaterial();
    int SetSolidFillUIAVGMaterial();
    int SetWireframeMaterial();
    int SetPortalMaterial();
    void SetOverrideMaterial();
    int SetWireframe(int enable);
    int SetSolidFill(int enable);
    int GetMaterialPalSize(int pal);
    int GetMaterialPalEntry(int pal, int i);

    int GetWidth(int font, char c);
    int GetWidth(int font, unsigned short c);
    int GetStringWidth(int font, const char *s);
    int GetStringWidth(int font, const unsigned short *s);
    int GetPointSize(int font);

    int SetMultiTexture(int enable);
    int SetTime(long time);
    int SetAmbient(const VIColor32F &color);
    int EnableAmbient(int enable)
    {
        *(char *)0x70000220 = enable;
        lightsDirty = 1;
        return 0;
    }
    int EnableSunLight(int enable)
    {
        *(char *)0x70000221 = enable;
        lightsDirty = 1;
        return 0;
    }
    int EnableDirLight(int i, int enable);
    int EnableAllDirLights(int enable);
    int EnablePointLight(int i, int enable);
    int EnableAllPointLights(int enable)
    {
        ((char *)0x70000222)[0] = enable;
        lightsDirty = 1;
        return 0;
    }
    int EnableAllLights(int enable);
    int MaterialPalHasDepthSort(int i);
    int SetStaticLighting(const VIColor32F &color);
    VIColor32F *GetStaticLighting() const;
    void SetZBias(int bias);
    void CalcClipToScreen();
    long GetZBufferReg() const;

    char pad0[0xC];
    VIVect2 uv;                                 // 0x000C
    VIVect3 normal;                             // 0x0014
    VIColor32F color;                           // 0x0020
    char pad30[0x4488 - 0x30];
    float zBias;                                // 0x4488
    char pad448C[0x4534 - 0x448C];
    int viewX, viewY, viewWidth, viewHeight;    // 0x4534
    char pad4544[0x4590 - 0x4544];
    int wireframe;                              // 0x4590
    int solidFill;                              // 0x4594
    int multiTexture;                           // 0x4598
    char pad459C[0x45A4 - 0x459C];
    int solidFillMaterial;                      // 0x45A4
    int solidFillUIMaterial;                    // 0x45A8
    int solidFillUIAVGMaterial;                 // 0x45AC
    int wireframeMaterial;                      // 0x45B0
    int portalMaterial;                         // 0x45B4
    char pad45B8[0x45D0 - 0x45B8];
    long time;                                  // 0x45D0
    int unknown45D8;
    int in2D;                                   // 0x45DC
    int lightsDirty;                            // 0x45E0
    int matrixDirty;                            // 0x45E4
    int preTranslated;                          // 0x45E8
    char pad45EC[0x49EC - 0x45EC];
    VIVect3 origin;                             // 0x49EC
    VIVect3 translations[32];                   // 0x49F8
    char pad4B78[0x4B78 - 0x49F8 - 32 * sizeof(VIVect3)];
    VIPool<VIRasterPrimBuffer *> primBuffers;   // 0x4B78
    char pad4B90[0x4B9C - 0x4B90];
    VIPool<VIRasterColorBuffer *> colorBuffers; // 0x4B9C
    VIPool<VIRasterSurface *> surfaces;         // 0x4BB4
    char pad4BCC[0x4BE4 - 0x4BCC];
    VIPool<VIRasterPal *> materialPals;         // 0x4BE4
    char pad4BFC[0x4C24 - 0x4BFC];
    _sceDmaTag *dmaTag;                         // 0x4C24
    char pad4C28[0x4C34 - 0x4C28];
    VIPool<VIRFont *> fonts;                    // 0x4C34
};

#endif

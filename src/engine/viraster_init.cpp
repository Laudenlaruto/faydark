// VIRaster::Init. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"
#include "vicontainers.h"

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

struct _sceDmaTag;
struct sceGsDBuffDc;

extern "C" {
int sceGsSyncV(int mode);
int sceGsSwapDBuffDc(sceGsDBuffDc *buffers, int id);
}

#define GS_PMODE (*(volatile unsigned long *)0x12000000)
#define SPR_MODELVIEW ((VIMatrix44 *)0x70000000)
#define SPR_PROJECTION ((VIMatrix44 *)0x70000040)
#define SPR_UNKNOWN210 ((VIColor32F *)0x70000210)
#define SPR_UNKNOWN228 (*(float *)0x70000228)
#define SPR_UNKNOWN22C (*(float *)0x7000022C)

class VIPrimBuffer;
class VISurface;
class VIMaterialPal;
struct VIMaterial { int unknown; ~VIMaterial(); };

class VIEESurfCache {
public:
    int Init(int size, int count);
};

extern VIEESurfCache SurfCache;

class VIRasterTess {
public:
    int Init();

    int unknown0[4370];

};

class VIRaster {
public:
    int Init();
    int InitMaterialLRU(int count);
    int InitDMADoubleBuffer();
    int UploadRasterMicro(_sceDmaTag **tag);
    int InitGSRegisters(_sceDmaTag **tag);
    int SetDefaultLights(const VIMatrix44 &matrix);
    int SetFog(int on, float nearFog, float farFog, const VIColor32F &color);
    int CalcClipToScreen();
    int CalcMatrices();
    int UploadMatrices(_sceDmaTag **tag);
    int CreateDefaultResources();
    int SetSolidFillMaterial();
    int SetClipAndLight(int mode);
    int Flush();

    static sceGsDBuffDc DBuffer;

    int unknown0[15];
    int unknown3C;
    VIRasterTess tess;                  // 0x0040
    float unknown4488;
    int unknown448C[42];
    int windowLeft;                     // 0x4534
    int windowTop;                      // 0x4538
    int windowWidth;                    // 0x453C
    int windowHeight;                   // 0x4540
    float middleX;                      // 0x4544
    float middleY;                      // 0x4548
    float scaleX;                       // 0x454C
    float scaleY;                       // 0x4550
    int width;                          // 0x4554
    int height;                         // 0x4558
    float halfWidth;                    // 0x455C
    float halfHeight;                   // 0x4560
    float unknown4564;
    float unknown4568;
    int unknown456C[2];
    float offsetX;                      // 0x4574
    float offsetY;                      // 0x4578
    int unknown457C[4];
    int materialReady;                  // 0x458C
    int overrideFill;                   // 0x4590
    int overrideWire;                   // 0x4594
    int unknown4598;
    int unknown459C[10];
    int billboards;                     // 0x45C4
    int unknown45C8[2];
    long time;                          // 0x45D0
    int frame;                          // 0x45D8
    int primitive;                      // 0x45DC
    int matricesChanged;                // 0x45E0
    int matrixDirty;                    // 0x45E4
    int preTranslated;                  // 0x45E8
    int unknown45EC[355];
    VIPool<VIPrimBuffer *> primBuffers; // 0x4B78
    VIList<VIPrimBuffer *> primBufferList;      // 0x4B90
    int unknown4B9C[6];
    VIPool<VISurface *> surfaces;       // 0x4BB4
    VIList<VISurface *> surfaceList;    // 0x4BCC
    VIList<VIMaterial> materials;       // 0x4BD8
    VIPool<VIMaterialPal *> materialPals;       // 0x4BE4
    int unknown4BFC[10];
    _sceDmaTag *dmaTag;                 // 0x4C24
    int unknown4C28[2];
    int unknown4C30;
    int unknown4C34[7];
    unsigned char keepsPicture;         // 0x4C50
};

int VIRaster::Init()
{
    VIMatrix44 identity;
    if (SurfCache.Init(0x230000, 0x400000) < 0)
        return -1;
    unknown4C30 = 0;
    if (InitMaterialLRU(850) < 0)
        return -1;
    if (InitDMADoubleBuffer() < 0)
        return -1;
    UploadRasterMicro(&dmaTag);
    InitGSRegisters(&dmaTag);
    identity.Identity();
    SetDefaultLights(identity);
    SetFog(1, 250.0f, 1000.0f, VIColor32F(1.0f, 1.0f, 1.0f, 1.0f));
    windowLeft = 0;
    windowTop = 0;
    windowWidth = width;
    windowHeight = height;
    middleX = width * 0.5f;
    middleY = height * 0.5f;
    scaleX = 1.0f / middleX;
    scaleY = 1.0f / middleY;
    halfWidth = width * 0.5f;
    halfHeight = height * 0.5f;
    unknown4564 = 1.0f / halfWidth;
    unknown4568 = 1.0f / halfHeight;
    offsetX = 2048.0f;
    offsetY = 2048.0f;
    billboards = 0;
    materialReady = 0;
    overrideFill = 0;
    overrideWire = 0;
    unknown4598 = 1;
    time = 0;
    primitive = 0;
    matricesChanged = 1;
    matrixDirty = 1;
    preTranslated = 1;
    SPR_UNKNOWN210->Set(0.0f, 0.0f, 0.0f, 0.0f);
    SPR_UNKNOWN22C = 0.15f;
    SPR_UNKNOWN228 = 1.0f;
    SPR_MODELVIEW->Identity();
    SPR_PROJECTION->Identity();
    CalcClipToScreen();
    CalcMatrices();
    UploadMatrices(&dmaTag);
    if (primBuffers.Init(0) < 0)
        return -1;
    if (primBufferList.Init() < 0)
        return -1;
    if (surfaces.Init(0) < 0)
        return -1;
    if (surfaceList.Init() < 0)
        return -1;
    if (materials.Init() < 0)
        return -1;
    if (materialPals.Init(0) < 0)
        return -1;
    if (CreateDefaultResources() < 0)
        return -1;
    if (SetSolidFillMaterial() < 0)
        return -1;
    unknown3C = 1;
    tess.Init();
    unknown4488 = 0.0f;
    SetClipAndLight(1);
    Flush();
    if (!keepsPicture) {
        for (int i = 0; i < 3; i++) {
            sceGsSyncV(0);
            sceGsSwapDBuffDc(&DBuffer, frame++);
            GS_PMODE = 0x7F20;
        }
    }
    return 0;
}

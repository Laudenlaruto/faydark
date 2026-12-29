// VIRaster: the constructor. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"
#include "vicontainers.h"

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VIPrimBuffer;
class VIColorBuffer;
class VISurface;
class VIRFont;
class VIMaterialPal;
struct VIMaterial { int unknown; ~VIMaterial(); };
struct VIRasterMaterialLRU { int unknown; };

struct VIVertex {
    VIVect3 position;           // 0x00
    VIVect3 normal;             // 0x0C
    VIColor32F color;           // 0x18
    VIVect2 uv;                 // 0x28
};

struct VIRasterTessNode {
    VIColor32F unknown0;
    int unknown10[2];
};

class VIRasterTess {
public:
    int Init();

    VIRasterTessNode nodes[32]; // 0x0000
    int unknown300[29];
    VIVertex triangle[49];      // 0x0374
    VIVertex left[7];           // 0x0CA4
    VIVertex right[7];          // 0x0DF4
    int unknownF44[129];
    VIVertex vertices[272];     // 0x1148
};

class VIRaster {
public:
    VIRaster();

    int unknown0;
    int unknown4;
    int unknown8;
    VIVect2 unknownC;
    VIVect3 unknown14;
    VIColor32F unknown20;
    int unknown30;
    int unknown34;
    int unknown38;
    int unknown3C;
    VIRasterTess tess;                  // 0x0040
    int unknown4488[4];
    VIColor32F unknown4498;
    int unknown44A8[2];
    VIMatrix44 modelViewProjection __attribute__((aligned(16)));    // 0x44B0
    VIMatrix44 clipToScreen;            // 0x44F0
    int unknown4530[19];
    VIColor32F clearColor;              // 0x457C
    int unknown458C[5];
    int defaultMaterials[6];            // 0x45A0
    int blitMaterial;                   // 0x45B8
    int unknown45BC[268];
    VIVect3 unknown49EC;
    VIVect3 points[32];                 // 0x49F8
    VIPool<VIPrimBuffer *> primBuffers; // 0x4B78
    VIList<VIPrimBuffer *> primBufferList;      // 0x4B90
    VIPool<VIColorBuffer *> colorBuffers;       // 0x4B9C
    VIPool<VISurface *> surfaces;       // 0x4BB4
    VIList<VISurface *> surfaceList;    // 0x4BCC
    VIList<VIMaterial> materials;       // 0x4BD8
    VIPool<VIMaterialPal *> materialPals;       // 0x4BE4
    VIPool<VIRasterMaterialLRU> materialLRU;    // 0x4BFC
    int unknown4C14;
    int unknown4C18;
    int unknown4C1C;
    int unknown4C20;
    int unknown4C24;
    int unknown4C28;
    int unknown4C2C;
    int unknown4C30;
    VIPool<VIRFont *> fonts;            // 0x4C34
    int micro;                          // 0x4C4C
    int unknown4C50[4];
};

VIRaster::VIRaster()
{
    unknown0 = 0;
    unknown4C2C = 1;
    micro = 0;
    unknown4 = 0;
    unknown8 = 0;
    unknown34 = 0;
    unknown38 = 0;
    unknown4C14 = 0;
    unknown4C1C = 0;
    unknown4C20 = 0;
    unknown4C24 = 0;
    unknown4C28 = 0;
    defaultMaterials[0] = -1;
    defaultMaterials[1] = -1;
    defaultMaterials[2] = -1;
    defaultMaterials[3] = -1;
    defaultMaterials[4] = -1;
    defaultMaterials[5] = -1;
    blitMaterial = -1;
}

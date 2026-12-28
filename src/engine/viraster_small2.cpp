// VIRaster: strips and fans, buffers and fonts, and the state of the GS. The classes are partial.
#include "vicontainers.h"

void *operator new(unsigned int size) throw();

struct _sceDmaTag {
    unsigned short qwc;
    char mark;
    char id;                    // 0x03
    _sceDmaTag *next;           // 0x04
    unsigned int pad[2];
};

class VIColorBuffer {
public:
    VIColorBuffer();

    int unknown0;
    int users;                  // 0x04
    int unknown8[12];
};

class VIRFont {
public:
    VIRFont();

    int unknown0;
    int users;                  // 0x04
    int unknown8[20];
};

extern "C" {
void sceVu0CopyMatrix(float (*to)[4], const float (*from)[4]);
int DisableDmac(int channel);
int RemoveDmacHandler(int channel, int id);
}
int VIEEDMASend(int channel, void *data);
extern int VIEERasterDMACHandlerID;

class VIRaster {
public:
    int Init(void *window);
    int Init(void *window, int width, int height, int mode);
    int SetOverrideMaterial();
    int AddMaterial(int material, _sceDmaTag **tag);
    int FlushDMABufferIfFull();
    int BeginTriStrip();
    int BeginTriFan();
    int UploadRasterMicro(_sceDmaTag **tag);
    void CalcMatrices();
    int UploadMatrices(_sceDmaTag **tag);
    int CreateColorBuffer(int share);
    int CreateFont(int share);
    int Restore2D();
    int SetGSDithering(int on);
    int RemoveDMACHandler();

    char pad0[48];
    int f30;                    // 0x0030
    _sceDmaTag *f34;            // 0x0034
    _sceDmaTag *f38;            // 0x0038
    char pad3C[17584 - 60];
    float view2D[4][4];         // 0x44B0
    float projection2D[4][4];   // 0x44F0
    char f4530, f4531;          // 0x4530
    char pad4532[17804 - 17714];
    int materialReady;          // 0x458C
    int overrideFill;           // 0x4590
    int overrideWire;           // 0x4594
    char pad4598[17828 - 17816];
    int wireMaterial;           // 0x45A4
    char pad45A8[17840 - 17832];
    int fillMaterial;           // 0x45B0
    char pad45B4[17884 - 17844];
    int primitive;              // 0x45DC
    int matricesChanged;        // 0x45E0
    char pad45E4[19356 - 17892];
    VIPool<VIColorBuffer *> colorBuffers;   // 0x4B9C
    char pad4BB4[19492 - 19380];
    _sceDmaTag *dma;            // 0x4C24
    char pad4C28[19508 - 19496];
    VIPool<VIRFont *> fonts;    // 0x4C34
    int micro;                  // 0x4C4C
};

int VIRaster::SetOverrideMaterial()
{
    if (overrideFill) {
        materialReady = 0;
        if (AddMaterial(fillMaterial, &dma) >= 0)
            FlushDMABufferIfFull();
        materialReady = 1;
    } else if (overrideWire) {
        materialReady = 0;
        if (AddMaterial(wireMaterial, &dma) >= 0)
            FlushDMABufferIfFull();
        materialReady = 1;
    } else {
        materialReady = 0;
    }
    return 0;
}

int VIRaster::Init(void *window)
{
    return Init(window, 640, 448, 0);
}

int VIRaster::BeginTriStrip()
{
    if (micro != 1)
        UploadRasterMicro(&dma);
    if (matricesChanged) {
        CalcMatrices();
        UploadMatrices(&dma);
    }
    primitive = 1;
    f30 = 0;
    f38 = dma + 1;
    f34 = dma + 3;
    return 0;
}

int VIRaster::BeginTriFan()
{
    if (micro != 1)
        UploadRasterMicro(&dma);
    if (matricesChanged) {
        CalcMatrices();
        UploadMatrices(&dma);
    }
    f30 = 0;
    f38 = dma + 1;
    primitive = 2;
    f34 = dma + 3;
    return 0;
}

int VIRaster::CreateColorBuffer(int share)
{
    VIColorBuffer *buffer = new VIColorBuffer;
    if (!buffer)
        return -1;
    int index = colorBuffers.Add(buffer);
    if (index < 0)
        return -1;
    if (share)
        buffer->users++;
    return index;
}

int VIRaster::CreateFont(int share)
{
    VIRFont *font = new VIRFont;
    if (!font)
        return -1;
    int index = fonts.Add(font);
    if (index < 0)
        return -1;
    if (share)
        font->users++;
    return index;
}

#define SPR_VIEW ((float (*)[4])0x70000000)
#define SPR_PROJECTION ((float (*)[4])0x70000040)

int VIRaster::Restore2D()
{
    sceVu0CopyMatrix(SPR_VIEW, view2D);
    sceVu0CopyMatrix(SPR_PROJECTION, projection2D);
    *(char *)0x70000220 = f4530;
    *(char *)0x70000221 = f4531;
    matricesChanged = 1;
    return 0;
}

#ifdef NONMATCHING
// 12/32: the order of the stores.
// One register of the GS, through path 2.
static void AddGSRegister(_sceDmaTag **dma, unsigned long address, unsigned long value)
{
    (*dma)->id = 0x10;
    (*dma)->next = 0;
    (*dma)->qwc = 3;
    _sceDmaTag *tag = *dma;
    *dma = tag + 4;
    unsigned int *vif = (unsigned int *)(tag + 1);
    vif[0] = 0;
    vif[1] = 0;
    vif[2] = 0x10000000;
    vif[3] = 0x50000002;
    unsigned long *gif = (unsigned long *)(tag + 2);
    gif[0] = 0x1000000000008001L;
    gif[1] = 14;
    gif = (unsigned long *)(tag + 3);
    gif[0] = value;
    gif[1] = address;
}

int VIRaster::SetGSDithering(int on)
{
    AddGSRegister(&dma, 69, on);
    return 0;
}
#endif

int VIRaster::RemoveDMACHandler()
{
    if (VIEERasterDMACHandlerID != -1) {
        DisableDmac(1);
        RemoveDmacHandler(1, VIEERasterDMACHandlerID);
        VIEERasterDMACHandlerID = -1;
    }
    return 0;
}

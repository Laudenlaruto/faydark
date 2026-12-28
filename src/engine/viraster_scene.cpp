// VIRaster: what is sent to the drawing hardware, and when. The class is partial.
#include "vicontainers.h"
#include "vimath.h"

struct _sceDmaTag {
    unsigned short count;       // 0x00: quadwords
    unsigned char mark;
    unsigned char id;           // 0x03
    _sceDmaTag *next;           // 0x04
    int p[2];                   // 0x08
};

struct VIRasterDBuffer {
    long unknown0[60];
};

extern "C" {
void FlushCache(int operation);
int sceGsSyncV(int mode);
void sceGsResetGraph(int mode, int interlace, int output, int field);
void sceGsSwapDBuffDc(VIRasterDBuffer *buffers, int frame);
}
int VIEEDMASync(int channel);
void VIEEDMASend(int channel, void *tag);

extern char VIDMARasterMicrocode[];
extern char VIDMABillboardMicrocode[];
extern int D_011EDA84;

class VIPrimBuffer {
public:
    ~VIPrimBuffer();

    int unknown0[2];
    int type;                   // 0x08
    int unknownC;
    int frame;                  // 0x10: when it was given back
};

class VISurface {
public:
    ~VISurface();

    int unknown0[9];
    int frame;                  // 0x24: when it was given back
};

class VIRaster {
public:
    int Flush();
    int Flip();
    int FlushDMABufferIfFull();
    int UploadPreTrans(_sceDmaTag **tag);
    int UploadRasterMicro(_sceDmaTag **tag);
    int UploadBillboardMicro(_sceDmaTag **tag);
    int ReleaseDeferred();
    int BeginScene();
    int EndScene();
    int SetGSScissoring();
    int DrawPrimBuffer(int index, int strip, float blend, unsigned int flags);
    int DrawPrimBuffer(int index, int colors, int strip, unsigned int flags);
    int DrawPrimBufferPackVU(int index, int strip, float blend, unsigned int flags);
    int DrawPrimBufferPackVUNC(int index, int colors, int strip, unsigned int flags);

    static VIRasterDBuffer DBuffer;
    static int PreTransBuffer;
    static int PrimBuffer1;
    static int PrimBuffer2;

    char pad0[0x45BC];
    int f45BC;                  // 0x45BC
    int f45C0;                  // 0x45C0
    char pad45C4[0x45D8 - 0x45C4];
    int frame;                  // 0x45D8
    int building;               // 0x45DC
    int lightsDirty;            // 0x45E0
    int matrixDirty;            // 0x45E4
    int preTranslated;          // 0x45E8
    char pad45EC[0x49F8 - 0x45EC];
    VIVect3 translations[32];   // 0x49F8
    VIPool<VIPrimBuffer *> primBuffers;         // 0x4B78
    VIList<VIPrimBuffer *> releasedPrimBuffers; // 0x4B90
    char pad4B9C[0x4BCC - 0x4B9C];
    VIList<VISurface *> releasedSurfaces;       // 0x4BCC
    char pad4BD8[0x4C18 - 0x4BD8];
    int f4C18;                  // 0x4C18
    _sceDmaTag *dmaBuffers[2];  // 0x4C1C
    _sceDmaTag *dmaTag;         // 0x4C24
    _sceDmaTag *dmaStart;       // 0x4C28
    int flushes;                // 0x4C2C
    int flushState;             // 0x4C30
    char pad4C34[0x4C4C - 0x4C34];
    int microcode;              // 0x4C4C: 1 for the one that draws triangles, 2 for billboards
    bool reset;                 // 0x4C50
};

// Before Flush(): retail does not expand it here.
int VIRaster::EndScene()
{
    if (flushState & 1)
        Flush();
    VIEEDMASync(1);
    if (flushState == 2) {
        flushState = 0;
        frame++;
    } else {
        Flip();
    }
    if (!flushState)
        Flush();
    if (flushState == 1)
        flushState = 2;
    else
        flushState = 0;
    f45C0 = 0;
    f45BC = -1;
    return ReleaseDeferred() < 0 ? -1 : 0;
}

int VIRaster::Flush()
{
    if (dmaTag != dmaStart) {
        _sceDmaTag **tag = &dmaTag;
        (*tag)->id = 0x70;
        (*tag)->next = 0;
        (*tag)->count = 0;
        (*tag)++;
        FlushCache(0);
        VIEEDMASync(1);
        VIEEDMASend(1, dmaStart);
        if (dmaStart == dmaBuffers[0])
            dmaStart = dmaTag = dmaBuffers[1];
        else
            dmaStart = dmaTag = dmaBuffers[0];
        f4C18 = 0;
        flushes++;
    }
    return 0;
}

int VIRaster::FlushDMABufferIfFull()
{
    if (dmaTag != dmaStart && (dmaTag - dmaStart > 0x9200 || f4C18 > 820)) {
        if (!flushState) {
            VIEEDMASync(1);
            Flip();
            frame--;
        }
        flushState = 1;
        Flush();
    }
    return 0;
}

#ifdef NONMATCHING
// 32/49: the address of the register is hoisted out of the loop in retail.
int VIRaster::BeginScene()
{
    if (*(unsigned char *)&reset) {
        *(unsigned char *)&reset = 0;
        sceGsResetGraph(0, 1, 2, 0);
        long *mode = (long *)0x12000000;    // GS_PMODE
        for (int i = 2; i >= 0; i--) {
            sceGsSyncV(0);
            sceGsSwapDBuffDc(&DBuffer, frame++);
            *mode = 32544;
        }
    }
    SetGSScissoring();
    D_011EDA84 = 0;
    return 0;
}
#endif

int VIRaster::ReleaseDeferred()
{
    int next;
    for (int i = releasedSurfaces.Begin(); i != releasedSurfaces.End(); i = next) {
        next = releasedSurfaces.Next(i);
        VISurface *surface = *(VISurface **)i;
        if (frame >= surface->frame + 3) {
            delete surface;
            if (releasedSurfaces.Erase(i) < 0)
                return -1;
        }
    }
    for (int i = releasedPrimBuffers.Begin(); i != releasedPrimBuffers.End(); i = next) {
        next = releasedPrimBuffers.Next(i);
        VIPrimBuffer *buffer = *(VIPrimBuffer **)i;
        if (frame >= buffer->frame + 3) {
            delete buffer;
            if (releasedPrimBuffers.Erase(i) < 0)
                return -1;
        }
    }
    return 0;
}

#ifdef NONMATCHING
// Retail steps through the translations with this.
int VIRaster::UploadPreTrans(_sceDmaTag **tag)
{
    (*tag)->id = 0x10;
    (*tag)->next = 0;
    int *data = (int *)(*tag + 1);
    _sceDmaTag *start = *tag;
    *tag += 34;
    start->count = 33;
    data[0] = 0;
    data[1] = 0;
    data[2] = 0x10000000;
    data[3] = PreTransBuffer | 0x6C200000;
    data += 4;
    for (int i = 0; i < 32; i++) {
        ((float *)data)[0] = translations[i].x;
        ((float *)data)[1] = translations[i].y;
        ((float *)data)[2] = translations[i].z;
        ((float *)data)[3] = 0.0f;
        data += 4;
    }
    preTranslated = 0;
    return 0;
}
#endif

#ifdef NONMATCHING
// 43/60: retail tests the types in another order.
int VIRaster::DrawPrimBuffer(int index, int colors, int strip, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    if (microcode != 1)
        UploadRasterMicro(&dmaTag);
    switch (buffer->type) {
    case 2:
        return DrawPrimBufferPackVUNC(index, colors, strip, flags);
    case 4:
    case 5:
        return -1;
    }
    return -1;
}
#endif

int VIRaster::DrawPrimBuffer(int index, int strip, float blend, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    if (microcode != 1)
        UploadRasterMicro(&dmaTag);
    if (buffer->type == 8)
        return DrawPrimBufferPackVU(index, strip, blend, flags);
    return -1;
}

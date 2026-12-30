// VIRaster: drawing a buffer of triangles: one packet for each of its materials, and the vertices by reference. The classes are partial.
#include "vicontainers.h"
#include "vimath.h"

struct _sceDmaTag {
    unsigned short count;       // 0x00: quadwords
    unsigned char mark;
    unsigned char id;           // 0x03
    _sceDmaTag *next;           // 0x04
    int p[2];                   // 0x08
};
#define DMA_REF 0x30
#define DMA_CALL 0x50

// in the scratchpad
#define SPR_MODELVIEW (*(VIMatrix44 *)0x70000100)
#define SPR_LOCALLIGHT (*(VIVect3 *)0x70000190)     // where the point light is for the buffer
#define SPR_LIGHTRADIUS (*(float *)0x700001CC)
#define SPR_PACKSCALE (*(VIVect4 *)0x70000210)      // what the packed numbers are multiplied with
#define SPR_POINTLIGHTS (*(unsigned char *)0x70000222)
#define SPR_BLEND (*(float *)0x70000228)

class VIMaterial {
public:
    int unknown0[15];
    int depthSort;              // 0x3C
};

class VIMaterialPal {
public:
    int unknown0[2];
    VIArray<int> materials;     // 0x08
};

// The part of a buffer with one material.
struct VIPrimPart {
    int material;               // 0x00
    int stripCount;             // 0x04
    int start;                  // 0x08: in quadwords
    int size;                   // 0x0C: in quadwords
};

struct VIPrimStrip {
    int count;                  // 0x00
    VIBBox box;                 // 0x04
};

class VIPrimBuffer {
public:
    int unknown0[2];
    int type;                   // 0x08
    int unknownC[2];
    VIBBox box;                 // 0x14
    int unknown2C;
    VIVect4 packScale;          // 0x30
    int partCount;              // 0x40
    int unknown44[5];
    VIPrimPart *parts;          // 0x58
    VIPrimStrip *strips;        // 0x5C
    unsigned char *data;        // 0x60
};

struct VIColorPart {
    int material;               // 0x00
    int start;                  // 0x04: in quadwords
};

class VIColorBuffer {
public:
    int unknown0[3];
    int primBuffer;             // 0x0C: whose colours these are
    int partCount;              // 0x10
    int unknown14[4];
    VIColorPart *parts;         // 0x24
    unsigned char *data;        // 0x28
};

extern "C" void FlushCache(int operation);
int VIEEDMASync(int channel);
void VIEEDMASend(int channel, void *tag);

class VIRaster {
public:
    int GetMaterialPalEntry(int pal, int i);
    int Flush();
    int Flip();
    int FlushDMABufferIfFull();
    int MaterialHasDepthSort(int material) { return ((VIMaterial *)material)->depthSort == 0; }
    int UploadPreTrans(_sceDmaTag **tag);
    int UploadRasterMicro(_sceDmaTag **tag);
    int UploadMatrices(_sceDmaTag **tag);
    int CalcMatrices();
    int AddMaterial(int material, _sceDmaTag **tag);
    int DrawPrimBuffer(int index, int palette, unsigned int flags);
    int DrawPrimBuffer(int index, int colors, int palette, unsigned int flags);
    int DrawPrimBufferVUNC(int index, int palette, unsigned int flags);
    int DrawPrimBufferPackVUNC(int index, int palette, unsigned int flags);
    int DrawPrimBufferPackVUNC(int index, int colors, int palette, unsigned int flags);
    int DrawPrimBufferPackVUNCG(int index, int palette, unsigned int flags);
    int DrawPrimBufferTessPackVUNCG(int index, int palette, unsigned int flags);
    int DrawPrimBufferPackVUNBW(int index, int palette, unsigned int flags);
    int DrawPrimBufferPackVU(int index, int palette, float blend, unsigned int flags);

    char pad0[0x45C8];
    int pointLit;               // 0x45C8
    char pad45CC[0x45D8 - 0x45CC];
    int frame;                  // 0x45D8
    int unknown45DC;
    int lightsDirty;            // 0x45E0
    int matrixDirty;            // 0x45E4
    int preTranslated;          // 0x45E8
    char pad45EC[0x4B78 - 0x45EC];
    VIPool<VIPrimBuffer *> primBuffers;     // 0x4B78
    char pad4B90[0x4B9C - 0x4B90];
    VIPool<VIColorBuffer *> colorBuffers;   // 0x4B9C
    char pad4BB4[0x4BE4 - 0x4BB4];
    VIPool<VIMaterialPal *> materialPals;   // 0x4BE4
    char pad4BFC[0x4C18 - 0x4BFC];
    int f4C18;                  // 0x4C18
    _sceDmaTag *dmaBuffers[2];  // 0x4C1C
    _sceDmaTag *dmaTag;         // 0x4C24
    _sceDmaTag *dmaStart;       // 0x4C28
    int flushes;                // 0x4C2C
    int flushState;             // 0x4C30
    char pad4C34[0x4C4C - 0x4C34];
    int microcode;              // 0x4C4C: which is loaded, 1 for this one
};

// The material behind a number of a palette.
int VIRaster::GetMaterialPalEntry(int pal, int i)
{
    i = materialPals[pal]->materials[i];
    return i;
}

static inline void AddTag(_sceDmaTag *&tag, int id, int count, void *data)
{
    tag->id = id;
    tag->next = (_sceDmaTag *)data;
    tag->count = count;
    tag++;
}

int VIRaster::DrawPrimBuffer(int index, int palette, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    if (microcode != 1)
        UploadRasterMicro(&dmaTag);
    switch (buffer->type) {
    case 0:
        return DrawPrimBufferVUNC(index, palette, flags);
    case 2:
        return DrawPrimBufferPackVUNC(index, palette, flags);
    case 4:
        return DrawPrimBufferPackVUNCG(index, palette, flags);
    case 5:
        return DrawPrimBufferPackVUNBW(index, palette, flags);
    case 8:
        return DrawPrimBufferPackVU(index, palette, 1.0f, flags);
    }
    return -1;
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

int VIRaster::DrawPrimBufferVUNC(int index, int palette, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    int sorted = 0;
    FlushDMABufferIfFull();
    if (lightsDirty) {
        CalcMatrices();
        UploadMatrices(&dmaTag);
    }
    for (int i = 0; i < buffer->partCount; i++) {
        int material = GetMaterialPalEntry(palette, buffer->parts[i].material);
        int opaque = MaterialHasDepthSort(material);
        if (!opaque)
            sorted = 1;
        if (opaque ? flags & 1 : flags & 2) {
            AddMaterial(material, &dmaTag);
            AddTag(dmaTag, DMA_REF, buffer->parts[i].size, buffer->data + buffer->parts[i].start * 16);
        }
    }
    FlushDMABufferIfFull();
    return sorted;
}

int VIRaster::DrawPrimBufferPackVUNC(int index, int palette, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    int sorted = 0;
    FlushDMABufferIfFull();
    SPR_PACKSCALE = buffer->packScale;
    if (lightsDirty)
        CalcMatrices();
    pointLit = 0;
    if (SPR_POINTLIGHTS) {
        VISphere light;
        light.r = SPR_LIGHTRADIUS * (1.0f / sqrtf(SPR_MODELVIEW.row[0][0] * SPR_MODELVIEW.row[0][0] + SPR_MODELVIEW.row[0][1] * SPR_MODELVIEW.row[0][1] + SPR_MODELVIEW.row[0][2] * SPR_MODELVIEW.row[0][2]));
        light.c = SPR_LOCALLIGHT;
        if (buffer->box.Intersects(light))
            pointLit = 1;
    }
    UploadMatrices(&dmaTag);
    for (int i = 0; i < buffer->partCount; i++) {
        int material = GetMaterialPalEntry(palette, buffer->parts[i].material);
        int opaque = MaterialHasDepthSort(material);
        if (!opaque)
            sorted = 1;
        if (opaque ? flags & 1 : flags & 2) {
            AddMaterial(material, &dmaTag);
            AddTag(dmaTag, DMA_REF, buffer->parts[i].size, buffer->data + buffer->parts[i].start * 16);
        }
    }
    FlushDMABufferIfFull();
    return sorted;
}

int VIRaster::DrawPrimBufferPackVUNCG(int index, int palette, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    int sorted = 0;
    FlushDMABufferIfFull();
    SPR_PACKSCALE = buffer->packScale;
    if (lightsDirty)
        CalcMatrices();
    UploadMatrices(&dmaTag);
    if (preTranslated)
        UploadPreTrans(&dmaTag);
    for (int i = 0; i < buffer->partCount; i++) {
        int material = GetMaterialPalEntry(palette, buffer->parts[i].material);
        int opaque = MaterialHasDepthSort(material);
        if (!opaque)
            sorted = 1;
        if (opaque ? flags & 1 : flags & 2) {
            AddMaterial(material, &dmaTag);
            AddTag(dmaTag, DMA_REF, buffer->parts[i].size, buffer->data + buffer->parts[i].start * 16);
        }
    }
    FlushDMABufferIfFull();
    if (DrawPrimBufferTessPackVUNCG(index, palette, flags))
        sorted = 1;
    return sorted;
}

int VIRaster::DrawPrimBufferPackVUNBW(int index, int palette, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    int sorted = 0;
    FlushDMABufferIfFull();
    SPR_PACKSCALE = buffer->packScale;
    if (lightsDirty)
        CalcMatrices();
    UploadMatrices(&dmaTag);
    for (int i = 0; i < buffer->partCount; i++) {
        int material = GetMaterialPalEntry(palette, buffer->parts[i].material);
        int opaque = MaterialHasDepthSort(material);
        if (!opaque)
            sorted = 1;
        if (opaque ? flags & 1 : flags & 2) {
            AddMaterial(material, &dmaTag);
            AddTag(dmaTag, DMA_REF, buffer->parts[i].size, buffer->data + buffer->parts[i].start * 16);
        }
    }
    FlushDMABufferIfFull();
    return sorted;
}

int VIRaster::DrawPrimBufferPackVU(int index, int palette, float blend, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    int sorted = 0;
    FlushDMABufferIfFull();
    SPR_BLEND = blend;
    SPR_PACKSCALE = buffer->packScale;
    if (lightsDirty)
        CalcMatrices();
    UploadMatrices(&dmaTag);
    for (int i = 0; i < buffer->partCount; i++) {
        int material = GetMaterialPalEntry(palette, buffer->parts[i].material);
        int opaque = MaterialHasDepthSort(material);
        if (!opaque)
            sorted = 1;
        if (opaque ? flags & 1 : flags & 2) {
            AddMaterial(material, &dmaTag);
            AddTag(dmaTag, DMA_REF, buffer->parts[i].size, buffer->data + buffer->parts[i].start * 16);
        }
    }
    FlushDMABufferIfFull();
    return sorted;
}

int VIRaster::DrawPrimBufferPackVUNC(int index, int colors, int palette, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    VIColorBuffer *tint = colorBuffers[colors];
    int sorted = 0;
    FlushDMABufferIfFull();
    if (index != tint->primBuffer)
        return -1;
    SPR_PACKSCALE = buffer->packScale;
    if (lightsDirty)
        CalcMatrices();
    pointLit = 0;
    if (SPR_POINTLIGHTS) {
        VISphere light;
        light.r = SPR_LIGHTRADIUS * (1.0f / sqrtf(SPR_MODELVIEW.row[0][0] * SPR_MODELVIEW.row[0][0] + SPR_MODELVIEW.row[0][1] * SPR_MODELVIEW.row[0][1] + SPR_MODELVIEW.row[0][2] * SPR_MODELVIEW.row[0][2]));
        light.c = SPR_LOCALLIGHT;
        if (buffer->box.Intersects(light))
            pointLit = 1;
    }
    UploadMatrices(&dmaTag);
    for (int i = 0; i < tint->partCount; i++) {
        int material = GetMaterialPalEntry(palette, tint->parts[i].material);
        int opaque = MaterialHasDepthSort(material);
        if (!opaque)
            sorted = 1;
        if (opaque ? flags & 1 : flags & 2) {
            AddMaterial(material, &dmaTag);
            AddTag(dmaTag, DMA_CALL, 0, tint->data + tint->parts[i].start * 16);
        }
    }
    FlushDMABufferIfFull();
    return sorted;
}
int VIRaster::DrawPrimBuffer(int index, int colors, int palette, unsigned int flags)
{
    VIPrimBuffer *buffer = primBuffers[index];
    if (microcode != 1)
        UploadRasterMicro(&dmaTag);
    switch (buffer->type) {
    case 2:
        return DrawPrimBufferPackVUNC(index, colors, palette, flags);
    case 0:
    case 4:
    case 5:
        return -1;
    }
    return -1;
}

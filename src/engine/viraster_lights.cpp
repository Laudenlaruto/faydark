// VIRaster: lights, matrices and the colour of the empty screen. The class is partial.
#include "vimath.h"
#include "vicontainers.h"

class VIPrimBuffer;
class VIColorBuffer;
class VIMaterialPal;

extern "C" {
void FlushCache(int operation);
void *memcpy(void *to, const void *from, unsigned int size);
void sceVu0CopyMatrix(void *to, const void *from);
int sceGsSyncV(int mode);
int sceGsSyncPath(int mode, unsigned short timeout);
void sceGsSwapDBuffDc(struct VIRasterDBuffer *buffers, int frame);
}
extern char VIDMARasterMicrocode[];
extern char VIDMABillboardMicrocode[];

struct _sceDmaTag {
    unsigned short count;       // 0x00: quadwords
    unsigned char mark;
    unsigned char id;           // 0x03
    _sceDmaTag *next;           // 0x04
    int p[2];                   // 0x08
};

// Sixteen bytes of what goes to the graphics chip.
union VIPacketWord {
    int i[4];
    float f[4];
    unsigned long l[2];
};

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    float &operator[](int i) { return (&r)[i]; }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

struct VIColor32 {
    unsigned char r, g, b, a;

    VIColor32() { r = 0; g = 0; b = 0; a = 255; }
    void Set(const VIColor32F &color)
    {
        r = (unsigned int)(color.r * 255.0f + 0.5f);
        g = (unsigned int)(color.g * 255.0f + 0.5f);
        b = (unsigned int)(color.b * 255.0f + 0.5f);
        a = (unsigned int)(color.a * 255.0f + 0.5f);
    }
};

struct VIRasterDirLight {
    VIVect3 direction;          // 0x00
    VIColor32F color;           // 0x0C
};

struct VIRasterPointLight {
    VIVect3 location;           // 0x00
    float range;                // 0x0C
    VIColor32F color;           // 0x10
};

// In the scratchpad.
#define SPR_MODELVIEW ((VIMatrix44 *)0x70000000)
#define SPR_PROJECTION ((VIMatrix44 *)0x70000040)
#define SPR_MODELVIEW_PROJECTION ((VIMatrix44 *)0x70000080)
#define SPR_CLIP_TO_SCREEN ((VIMatrix44 *)0x700000C0)
#define SPR_VIEW_TO_MODEL ((VIMatrix44 *)0x70000100)
#define SPR_MODEL_TO_SCREEN ((VIMatrix44 *)0x70000140)
#define SPR_MODEL_SUN ((VIVect3 *)0x70000180)
#define SPR_MODEL_POINT_LIGHT ((VIVect3 *)0x70000190)
#define SPR_SUN ((VIRasterDirLight *)0x700001A0)
#define SPR_DIR_LIGHTS ((VIRasterDirLight *)0x700001BC)
#define SPR_POINT_LIGHTS ((VIRasterPointLight *)0x700001C0)
#define SPR_FLOAT(offset) (*(float *)(0x70000000 + (offset)))
#define SPR_AMBIENT(i) SPR_FLOAT(0x1E0 + 4 * (i))
#define SPR_FOG(i) SPR_FLOAT(0x1F0 + 4 * (i))
#define SPR_STATIC_LIGHTING(i) SPR_FLOAT(0x200 + 4 * (i))
#define SPR_BIAS(i) SPR_FLOAT(0x210 + 4 * (i))
#define SPR_AMBIENT_ON ((unsigned char *)0x70000220)
#define SPR_SUN_ON ((unsigned char *)0x70000221)
#define SPR_POINT_LIGHT_ON ((unsigned char *)0x70000222)
#define SPR_MATERIAL_COLOR ((VIColor32 *)0x70000224)
#define SPR_BLEND(i) SPR_FLOAT(0x228 + 4 * (i))

class VIPrimBuffer {
public:
    int unknown0[2];
    int type;                   // 0x08
    int unknownC[2];
    VIBBox bounds;              // 0x14
};

class VIPickSegment {
public:
    VIPickSegment();
    int Init(const VIPickSegment &segment, const VIMatrix44 &matrix);

    float unknown0[19];
    VIColor32F color;           // 0x4C
};

struct VIRasterDBuffer {
    struct Frame {
        long clear;             // the colour
        long unknown8[45];
    };

    long unknown0[12];
    long frame0;                // 0x060: FRAME_1, the place of the picture and more
    long unknown68[35];
    Frame frames[2];            // 0x180
};

class VIRaster {
public:
    int SetSunLight(const VIMatrix44 &matrix, const VIRasterDirLight &light);
    int SetDirLight(int index, const VIMatrix44 &matrix, const VIRasterDirLight &light);
    int SetPointLight(int index, const VIMatrix44 &matrix, const VIRasterPointLight &light);
    int CalcMatrices();
    int SetDefaultLights(const VIMatrix44 &matrix);
    int SetClearColor(const VIColor32F &color);
    int SetObjectBlends(int count, VIMatrix44 *blends);
    int SetFogRegisters();
    int EndBillboards();
    void FlushDMABufferIfFull();
    int Flip();
    int BlitBegin(_sceDmaTag **tag);
    int BlitEnd(_sceDmaTag **tag);
    int UploadMatrices(_sceDmaTag **tag);
    int UploadPerMaterial(_sceDmaTag **tag);
    int UploadRasterMicro(_sceDmaTag **tag);
    int UploadBillboardMicro(_sceDmaTag **tag);
    VIPrimBuffer *PrimBuffer(int index);
    VIColorBuffer *ColorBuffer(int index);
    int Cull(VIPickSegment &segment, VIBBox &bounds);
    int PickPrimBuffer(VIPickSegment &segment, int buffer, int pal);
    int PickPrimBuffer(VIPickSegment &segment, int buffer, int colors, int pal);
    int PickPrimBufferVUNC(VIPickSegment &segment, VIPrimBuffer &buffer, VIMaterialPal &pal);
    int PickPrimBufferPackVUNC(VIPickSegment &segment, VIPrimBuffer &buffer, VIMaterialPal &pal);
    int PickPrimBufferPackVUNC(VIPickSegment &segment, VIPrimBuffer &buffer, VIColorBuffer &colors, VIMaterialPal &pal);
    int PickPrimBufferPackVUNCG(VIPickSegment &segment, VIPrimBuffer &buffer, VIMaterialPal &pal);
    int PickPrimBufferPackVUNBW(VIPickSegment &segment, VIPrimBuffer &buffer, VIMaterialPal &pal);
    int SetGSScissoring();
    int InitGSRegisters(_sceDmaTag **tag);
    int SetGSDitherMatrix(int kind, _sceDmaTag **tag);

    static VIRasterDBuffer DBuffer;
    static int ColorMatrix;
    static int ObjectBlendsBuffer;
    static int PrimBuffer1;
    static int PrimBuffer2;
    static int RInitOffset;
    static int RMaterialOffset;
    static int RFanOffset;

    char pad0[0x30];
    int blits;                  // 0x0030
    VIPacketWord *blit;         // 0x0034: the next word
    VIPacketWord *blitStart;    // 0x0038
    char pad3C[0x4498 - 0x3C];
    VIColor32F fogColor;        // 0x4498
    char pad44A8[0x4534 - 0x44A8];
    int viewX;                  // 0x4534
    int viewY;                  // 0x4538
    int viewWidth;              // 0x453C
    int viewHeight;             // 0x4540
    char pad4544[0x457C - 0x4544];
    VIColor32F clearColor;      // 0x457C
    char pad458C[0x459C - 0x458C];
    int ditherMatrix;           // 0x459C
    char pad45A0[0x45C4 - 0x45A0];
    int billboards;             // 0x45C4
    int f45C8;                  // 0x45C8
    char pad45CC[0x45D8 - 0x45CC];
    int frame;                  // 0x45D8
    int building;               // 0x45DC: 2 while there are blits
    int lightsDirty;            // 0x45E0
    int matrixDirty;            // 0x45E4
    int preTranslated;          // 0x45E8
    char pad45EC[0x4BE4 - 0x45EC];
    VIPool<VIMaterialPal *> materialPals;   // 0x4BE4
    char pad4BFC[0x4C24 - 0x4BFC];
    _sceDmaTag *dmaTag;         // 0x4C24
    char pad4C28[0x4C4C - 0x4C28];
    int microcode;              // 0x4C4C: 1 for the one that draws triangles, 2 for billboards
};

int VIRaster::SetSunLight(const VIMatrix44 &matrix, const VIRasterDirLight &light)
{
    SPR_SUN->direction = light.direction;
    SPR_SUN->color = light.color;
    matrix.SubMatrixMul(light.direction, SPR_SUN->direction);
    SPR_SUN->direction.Normalize();
    lightsDirty = 1;
    return 0;
}

int VIRaster::SetDirLight(int index, const VIMatrix44 &matrix, const VIRasterDirLight &light)
{
    SPR_DIR_LIGHTS[index].direction = light.direction;
    SPR_DIR_LIGHTS[index].color = light.color;
    matrix.SubMatrixMul(light.direction, SPR_DIR_LIGHTS[index].direction);
    SPR_DIR_LIGHTS[index].direction.Normalize();
    lightsDirty = 1;
    return 0;
}

int VIRaster::SetPointLight(int index, const VIMatrix44 &matrix, const VIRasterPointLight &light)
{
    SPR_POINT_LIGHTS[index].location = light.location;
    SPR_POINT_LIGHTS[index].range = light.range;
    SPR_POINT_LIGHTS[index].color = light.color;
    matrix.Mul(light.location, SPR_POINT_LIGHTS[index].location);
    lightsDirty = 1;
    return 0;
}

int VIRaster::SetDefaultLights(const VIMatrix44 &matrix)
{
    VIVect3 sun;
    VIVect3 unused;
    ((VIColor32F *)&SPR_AMBIENT(0))->Set(0.4f, 0.4f, 0.4f, 0.0f);
    *SPR_AMBIENT_ON = 1;
    sun.Set(-0.577f, -0.577f, -0.577f);
    unused.Set(0.577f, 0.577f, 0.577f);
    matrix.SubMatrixMul(sun, SPR_SUN->direction);
    SPR_SUN->direction.Normalize();
    SPR_SUN->color.Set(0.8f, 0.8f, 0.8f, 0.0f);
    *SPR_SUN_ON = 1;
    ((VIColor32F *)&SPR_STATIC_LIGHTING(0))->Set(0.0f, 0.0f, 0.0f, 1.0f);
    lightsDirty = 1;
    return 0;
}

int VIRaster::CalcMatrices()
{
    SPR_MODELVIEW_PROJECTION->Mul(*SPR_MODELVIEW, *SPR_PROJECTION);
    SPR_MODEL_TO_SCREEN->Mul(*SPR_MODELVIEW_PROJECTION, *SPR_CLIP_TO_SCREEN);
    SPR_VIEW_TO_MODEL->InvertAffine(*SPR_MODELVIEW);
    SPR_VIEW_TO_MODEL->SubMatrixMul(SPR_SUN->direction, *SPR_MODEL_SUN);
    SPR_MODEL_SUN->Normalize();
    if (*SPR_POINT_LIGHT_ON)
        SPR_VIEW_TO_MODEL->Mul(SPR_POINT_LIGHTS[0].location, *SPR_MODEL_POINT_LIGHT);
    return 0;
}

int VIRaster::SetClearColor(const VIColor32F &color)
{
    VIColor32 c;
    clearColor = color;
    c.Set(clearColor);
    long rgbaq = (unsigned long)c.r | (unsigned long)c.g << 8 | (unsigned long)c.b << 16 | (unsigned long)c.a << 24 | (unsigned long)0x3F800000 << 32;
    VIRasterDBuffer::Frame *frames = DBuffer.frames;
    frames[0].clear = rgbaq;
    frames[1].clear = rgbaq;
    FlushCache(0);
    return 0;
}

int VIRaster::SetFogRegisters()
{
    VIColor32 c;
    _sceDmaTag **tag = &dmaTag;
    (*tag)->id = 16;
    (*tag)->next = 0;
    (*tag)->count = 3;
    VIPacketWord *code = (VIPacketWord *)*tag + 1;
    *tag += 4;
    c.Set(fogColor);
    code->i[0] = 0;
    code->i[1] = 0;
    code->i[2] = 0x10000000;
    code->i[3] = 0x50000000 | 2;
    VIPacketWord *word = code + 1;
    word->l[0] = 1UL << 60 | 0x8001;
    word->l[1] = 14;
    word = code + 2;
    word->l[0] = c.r | (unsigned long)c.g << 8 | (unsigned long)c.b << 16;
    word->l[1] = 61;
    return 0;
}

int VIRaster::SetGSScissoring()
{
    VIVect2I min;
    VIVect2I max;
    min[0] = viewX;
    min[1] = viewY;
    max[0] = viewX + viewWidth - 1;
    max[1] = viewY + viewHeight - 1;
    _sceDmaTag **tag = &dmaTag;
    (*tag)->id = 16;
    (*tag)->next = 0;
    (*tag)->count = 4;
    VIPacketWord *words = (VIPacketWord *)*tag;
    *tag += 5;
    VIPacketWord *code = words + 1;
    code->i[0] = 0;
    code->i[1] = 0;
    code->i[2] = 0x10000000;
    code->i[3] = 0x50000000 | 3;
    VIPacketWord *word = words + 2;
    word->l[0] = 1UL << 60 | 0x8002;
    word->l[1] = 14;
    word = words + 3;
    word->l[0] = (unsigned long)min[0] | (unsigned long)max[0] << 16 | (unsigned long)min[1] << 32 | (unsigned long)max[1] << 48;
    word->l[1] = 64;
    word = words + 4;
    word->l[0] = (unsigned long)min[0] | (unsigned long)max[0] << 16 | (unsigned long)min[1] << 32 | (unsigned long)max[1] << 48;
    word->l[1] = 65;
    return 0;
}

int VIRaster::InitGSRegisters(_sceDmaTag **tag)
{
    (*tag)->id = 16;
    (*tag)->next = 0;
    (*tag)->count = 5;
    VIPacketWord *words = (VIPacketWord *)*tag;
    *tag += 6;
    VIPacketWord *code = words + 1;
    code->i[0] = 0;
    code->i[1] = 0;
    code->i[2] = 0x10000000;
    code->i[3] = 0x50000000 | 4;
    VIPacketWord *word = words + 2;
    word->l[0] = 1UL << 60 | 0x8003;
    word->l[1] = 14;
    word = words + 3;
    word->l[0] = 1;
    word->l[1] = 70;
    word = words + 4;
    word->l[0] = 0x30000;
    word->l[1] = 71;
    word = words + 5;
    word->l[0] = 0x6071243571603524UL;
    word->l[1] = 68;
    ditherMatrix = 1;
    return 0;
}

int VIRaster::SetGSDitherMatrix(int kind, _sceDmaTag **tag)
{
    if (ditherMatrix != kind) {
        (*tag)->id = 16;
        (*tag)->next = 0;
        (*tag)->count = 3;
        VIPacketWord *words = (VIPacketWord *)*tag;
        *tag += 4;
        VIPacketWord *word = words + 1;
        word->i[0] = 0;
        word->i[1] = 0;
        word->i[2] = 0x10000000;
        word->i[3] = 0x50000000 | 2;
        word = words + 2;
        word->l[0] = 1UL << 60 | 0x8001;
        word->l[1] = 14;
        word = words + 3;
        if (kind == 1)
            word->l[0] = 0x6071243571603524UL;
        else
            word->l[0] = 0x2031312020313120UL;
        word->l[1] = 68;
        ditherMatrix = kind;
    }
    return 0;
}

// Room for some words, with their tag before them.
inline VIPacketWord *BeginPacket(_sceDmaTag **tag, int count)
{
    (*tag)->id = 16;
    (*tag)->next = 0;
    (*tag)->count = count;
    VIPacketWord *data = (VIPacketWord *)*tag + 1;
    *tag += count + 1;
    return data;
}

int VIRaster::UploadRasterMicro(_sceDmaTag **tag)
{
    VIPacketWord *code = BeginPacket(tag, 1);
    code->i[0] = 0;
    code->i[1] = 0;
    code->i[2] = 0;
    code->i[3] = 0x13000000;
    (*tag)->id = 80;
    (*tag)->next = (_sceDmaTag *)VIDMARasterMicrocode;
    (*tag)->count = 0;
    *tag += 1;
    code = BeginPacket(tag, 1);
    code->i[0] = 0;
    code->i[1] = 0;
    code->i[2] = PrimBuffer1 | 0x03000000;
    code->i[3] = (PrimBuffer2 - PrimBuffer1) | 0x02000000;
    microcode = 1;
    lightsDirty = 1;
    preTranslated = 1;
    return 0;
}

int VIRaster::UploadBillboardMicro(_sceDmaTag **tag)
{
    VIPacketWord *code = BeginPacket(tag, 1);
    code->i[0] = 0;
    code->i[1] = 0;
    code->i[2] = 0;
    code->i[3] = 0x13000000;
    (*tag)->id = 80;
    (*tag)->next = (_sceDmaTag *)VIDMABillboardMicrocode;
    (*tag)->count = 0;
    *tag += 1;
    code = BeginPacket(tag, 1);
    code->i[0] = 0;
    code->i[1] = 0;
    code->i[2] = 0x0300021A;
    code->i[3] = 0x020000F0;
    microcode = 2;
    matrixDirty = 1;
    return 0;
}

int VIRaster::UploadPerMaterial(_sceDmaTag **tag)
{
    VIColor32F color;
    color.r = SPR_MATERIAL_COLOR->r * (1.0f / 255.0f);
    color.g = SPR_MATERIAL_COLOR->g * (1.0f / 255.0f);
    color.b = SPR_MATERIAL_COLOR->b * (1.0f / 255.0f);
    color.a = SPR_MATERIAL_COLOR->a * (1.0f / 255.0f);
    (*tag)->id = 16;
    (*tag)->next = 0;
    (*tag)->count = 3;
    VIPacketWord *words = (VIPacketWord *)*tag;
    *tag += 4;
    VIPacketWord *code = words + 1;
    code->i[0] = 0;
    code->i[1] = 0;
    code->i[2] = 0;
    code->i[3] = (ColorMatrix + 2) | 0x6C010000;
    VIPacketWord *word = words + 2;
    word->f[0] = color.r + SPR_AMBIENT(0);
    word->f[1] = color.g + SPR_AMBIENT(1);
    word->f[2] = color.b + SPR_AMBIENT(2);
    word->f[3] = color.a + SPR_AMBIENT(3);
    word = words + 3;
    word->i[0] = 0;
    word->i[1] = 0;
    word->i[2] = 0;
    word->i[3] = RMaterialOffset | 0x14000000;
    return 0;
}

#ifdef NONMATCHING
// 125/199: only the register of the pointer and those of the numbers at the start differ.
int VIRaster::UploadMatrices(_sceDmaTag **tag)
{
    (*tag)->id = 16;
    (*tag)->next = 0;
    (*tag)->count = 23;
    VIPacketWord *words = (VIPacketWord *)*tag;
    *tag += 24;
    VIPacketWord *word = words + 1;
    word->i[0] = 0;
    word->i[1] = 0;
    word->i[2] = 0x13000000;
    word->i[3] = 0x6C150000;
    sceVu0CopyMatrix(words + 2, SPR_MODEL_TO_SCREEN);
    sceVu0CopyMatrix(words + 6, SPR_MODELVIEW_PROJECTION);
    sceVu0CopyMatrix(words + 10, SPR_CLIP_TO_SCREEN);
    word = words + 14;
    word->f[0] = SPR_FLOAT(0x180);
    word->f[1] = -SPR_FLOAT(0x188);
    word->f[2] = SPR_FLOAT(0x184);
    word->f[3] = 0.0f;
    word = words + 15;
    word->f[0] = SPR_FLOAT(0x190);
    word->f[1] = SPR_FLOAT(0x194);
    word->f[2] = SPR_FLOAT(0x198);
    word->f[3] = *SPR_POINT_LIGHT_ON ? 1.0f / SPR_FLOAT(0x1CC) : 1.0f;
    word = words + 16;
    word->i[0] = f45C8;
    word->f[1] = SPR_BLEND(1);
    word->f[2] = 0.0f;
    word->f[3] = SPR_BLEND(0);
    word = words + 17;
    if (*SPR_SUN_ON) {
        word->f[0] = SPR_FLOAT(0x1AC);
        word->f[1] = SPR_FLOAT(0x1B0);
        word->f[2] = SPR_FLOAT(0x1B4);
        word->f[3] = SPR_FLOAT(0x1B8);
    } else {
        word->f[0] = 0.0f;
        word->f[1] = 0.0f;
        word->f[2] = 0.0f;
        word->f[3] = 0.0f;
    }
    word++;
    if (*SPR_POINT_LIGHT_ON) {
        const VIRasterPointLight &light = SPR_POINT_LIGHTS[0];
        word->f[0] = light.color.r;
        word->f[1] = light.color.g;
        word->f[2] = light.color.b;
        word->f[3] = 0.0f;
    } else {
        word->f[0] = 0.0f;
        word->f[1] = 0.0f;
        word->f[2] = 0.0f;
        word->f[3] = 0.0f;
    }
    word++;
    if (*SPR_AMBIENT_ON) {
        word->f[0] = SPR_AMBIENT(0);
        word->f[1] = SPR_AMBIENT(1);
        word->f[2] = SPR_AMBIENT(2);
        word->f[3] = SPR_AMBIENT(3);
    } else {
        word->f[0] = 0.0f;
        word->f[1] = 0.0f;
        word->f[2] = 0.0f;
        word->f[3] = 0.0f;
    }
    word++;
    word->f[0] = SPR_BIAS(0);
    word->f[1] = SPR_BIAS(1);
    word->f[2] = SPR_BIAS(2);
    word->f[3] = SPR_BIAS(3);
    word++;
    word->f[0] = SPR_FOG(0);
    word->f[1] = SPR_FOG(1);
    word->f[2] = SPR_FOG(2);
    word->f[3] = SPR_FOG(3);
    word++;
    word->f[0] = SPR_STATIC_LIGHTING(0);
    word->f[1] = SPR_STATIC_LIGHTING(1);
    word->f[2] = SPR_STATIC_LIGHTING(2);
    word->f[3] = SPR_STATIC_LIGHTING(3);
    word++;
    word->i[0] = 0;
    word->i[1] = 0;
    word->i[2] = 0;
    word->i[3] = RInitOffset | 0x14000000;
    lightsDirty = 0;
    SPR_MATERIAL_COLOR->r = 0;
    SPR_MATERIAL_COLOR->g = 0;
    SPR_MATERIAL_COLOR->b = 0;
    SPR_MATERIAL_COLOR->a = 0;
    return 0;
}
#endif

int VIRaster::BlitBegin(_sceDmaTag **tag)
{
    if (lightsDirty) {
        CalcMatrices();
        UploadMatrices(tag);
    }
    blitStart = (VIPacketWord *)*tag + 1;
    blits = 0;
    building = 2;
    blit = (VIPacketWord *)*tag + 3;
    return 0;
}

int VIRaster::BlitEnd(_sceDmaTag **tag)
{
    blit->i[0] = 0;
    blit->i[1] = 0;
    blit->i[2] = 0;
    blit->i[3] = RFanOffset | 0x14000000;
    blit++;
    int count = blit - blitStart;
    blit = blitStart;
    blit->i[0] = 0;
    blit->i[1] = 0;
    blit->i[2] = 0;
    blit->i[3] = (count - 2) << 16 | 0x6C008000;
    blit++;
    blit->i[0] = blits;
    blit->i[1] = 0;
    blit->i[2] = 0;
    blit->i[3] = 0;
    blit++;
    (*tag)->id = 16;
    (*tag)->next = 0;
    (*tag)->count = count;
    *tag += count + 1;
    building = 0;
    return 0;
}

int VIRaster::PickPrimBuffer(VIPickSegment &segment, int buffer, int pal)
{
    int hit = 0;
    VIPickSegment inModel;
    SPR_VIEW_TO_MODEL->Invert(*SPR_MODELVIEW);
    if (inModel.Init(segment, *SPR_VIEW_TO_MODEL) < 0)
        return -1;
    VIMaterialPal *materials = materialPals[pal];
    VIPrimBuffer *primitives = PrimBuffer(buffer);
    if (!Cull(inModel, primitives->bounds)) {
        switch (PrimBuffer(buffer)->type) {
        case 0:
            hit = PickPrimBufferVUNC(inModel, *primitives, *materials);
            if (hit) {
                if (segment.Init(inModel, *SPR_MODELVIEW) < 0)
                    return -1;
                hit = 1;
            }
            break;
        case 2:
            hit = PickPrimBufferPackVUNC(inModel, *primitives, *materials);
            if (hit) {
                if (segment.Init(inModel, *SPR_MODELVIEW) < 0)
                    return -1;
                hit = 1;
            }
            break;
        case 4:
            hit = PickPrimBufferPackVUNCG(inModel, *primitives, *materials);
            if (hit) {
                if (segment.Init(inModel, *SPR_MODELVIEW) < 0)
                    return -1;
                hit = 1;
            }
            break;
        case 5:
            hit = PickPrimBufferPackVUNBW(inModel, *primitives, *materials);
            if (hit) {
                if (segment.Init(inModel, *SPR_MODELVIEW) < 0)
                    return -1;
                hit = 1;
            }
            break;
        }
    }
    if (hit) {
        segment.color[0] += SPR_STATIC_LIGHTING(0);
        segment.color[1] += SPR_STATIC_LIGHTING(1);
        segment.color[2] += SPR_STATIC_LIGHTING(2);
        segment.color[3] *= SPR_STATIC_LIGHTING(3);
    }
    return hit;
}

int VIRaster::PickPrimBuffer(VIPickSegment &segment, int buffer, int colors, int pal)
{
    int hit = 0;
    VIPickSegment inModel;
    SPR_VIEW_TO_MODEL->Invert(*SPR_MODELVIEW);
    if (inModel.Init(segment, *SPR_VIEW_TO_MODEL) < 0)
        return -1;
    VIMaterialPal *materials = materialPals[pal];
    VIPrimBuffer *primitives = PrimBuffer(buffer);
    VIColorBuffer *colorBuffer = ColorBuffer(colors);
    if (!Cull(inModel, primitives->bounds)) {
        if (PrimBuffer(buffer)->type == 2) {
            hit = PickPrimBufferPackVUNC(inModel, *primitives, *colorBuffer, *materials);
            if (hit) {
                if (segment.Init(inModel, *SPR_MODELVIEW) < 0)
                    return -1;
                hit = 1;
            }
        }
    }
    if (hit) {
        segment.color[0] += SPR_STATIC_LIGHTING(0);
        segment.color[1] += SPR_STATIC_LIGHTING(1);
        segment.color[2] += SPR_STATIC_LIGHTING(2);
        segment.color[3] *= SPR_STATIC_LIGHTING(3);
    }
    return hit;
}

// In parts of 32, because so much fits into one packet of the VIF.
int VIRaster::SetObjectBlends(int count, VIMatrix44 *blends)
{
    int done = 0;
    int parts = count / 32;
    int size = count * 4 + parts + 1;
    _sceDmaTag **tag = &dmaTag;
    (*tag)->id = 16;
    (*tag)->next = 0;
    VIPacketWord *word = (VIPacketWord *)*tag + 1;
    (*tag)->count = size;
    *tag += size + 1;
    int part;
    while (parts) {
        word->i[0] = 0;
        word->i[1] = 0;
        word->i[2] = 0x10000000;
        word->i[3] = (ObjectBlendsBuffer + done * 4) | 0x6C800000;
        part = 32;
        word++;
        memcpy(word, &blends[done], part * sizeof(VIMatrix44));
        done += part;
        word += part * 4;
        parts--;
    }
    part = count - done;
    if (part) {
        word->i[0] = 0;
        word->i[1] = 0;
        word->i[2] = 0x10000000;
        word->i[3] = (ObjectBlendsBuffer + done * 4) | part << 18 | 0x6C000000;
        memcpy(word + 1, &blends[done], part * sizeof(VIMatrix44));
    }
    return 0;
}

#define GS_PMODE (*(volatile unsigned long *)0x12000000)
#define GS_DISPFB1 (*(volatile unsigned long *)0x12000070)
#define GS_DISPLAY1 (*(volatile unsigned long *)0x12000080)
#define GS_DISPFB2 (*(volatile unsigned long *)0x12000090)
#define GS_DISPLAY2 (*(volatile unsigned long *)0x120000A0)
#define GS_EXTDATA (*(volatile unsigned long *)0x120000D0)

#ifdef NONMATCHING
// Not retail's code yet: it writes the registers through pointers it has made ready before, but not the two places of the picture.
// The next picture is drawn. Both read circuits show the one that is ready.
int VIRaster::Flip()
{
    sceGsSyncV(0);
    sceGsSwapDBuffDc(&DBuffer, frame);
    int first = DBuffer.frame0 & 511;
    int second = *(long *)((char *)&DBuffer + 464) & 511;
    int even = ~frame & 1;
    GS_PMODE = 0x7F23;
    long shown = (long)second | 0x51400;
    if (!even)
        shown = (long)first | 0x51400;
    GS_DISPFB2 = shown;
    GS_DISPLAY2 = 0x1BF9FF0183227CUL;
    shown = (long)second | 0x51400;
    if (!even)
        shown = (long)first | 0x51400;
    GS_DISPFB1 = shown;
    GS_DISPLAY1 = 0x1BF9FF0183327DUL;
    GS_EXTDATA = 0;
    sceGsSyncPath(0, 0);
    frame++;
    return 0;
}
#endif

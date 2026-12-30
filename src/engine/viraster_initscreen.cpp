// VIRaster::Init for a size of the picture: only 640 by 448 points. The class is partial.
#include "vicolor.h"

// What is known of the environment of one half of the double buffer.
struct GSDrawEnv {
    struct { unsigned long base : 9, rest : 55; } frame;    // 0x00: in pages
    long frameRegister;
    struct { unsigned long base : 9, rest : 55; } zbuffer;  // 0x10
    long unknown18[9];
    long dither;                // 0x60
    long unknown68[3];
};

struct GSClear {
    long unknown0[4];
    long color;                 // 0x20
    long unknown28[7];
};

struct GSShown { unsigned int base : 9, rest : 23; };

struct GSDisplayEnv {
    unsigned int unknown0[4];
    GSShown shown;              // 0x10
    unsigned int unknown14[5];
};

struct sceGsDBuffDc {
    GSDisplayEnv display[2];
    long tag0[2];
    GSDrawEnv draw0[2];         // 0x060
    GSClear clear0;             // 0x160
    long tag1[2];
    GSDrawEnv draw1[2];         // 0x1D0
    GSClear clear1;             // 0x2D0
};

extern "C" {
void sceGsResetGraph(short mode, short interlaced, short system, short field);
int sceGsSetDefDBuffDc(sceGsDBuffDc *buffers, short format, short width, short height, short test, short depthFormat, short clear);
void FlushCache(int operation);
}

class VIRaster {
public:
    int Init(void *memory, int newWidth, int newHeight, int newKeepsPicture);
    int Init();
    int InitSPRDoubleBuffer();

    static sceGsDBuffDc DBuffer;

    char pad0[0x4554];
    int width;                  // 0x4554
    int height;                 // 0x4558
    char pad455C[0x456C - 0x455C];
    float nearZ;                // 0x456C
    float farZ;                 // 0x4570
    char pad4574[8];
    VIColor32F clearColor;      // 0x457C
    char pad458C[0x45D8 - 0x458C];
    int frame;                  // 0x45D8
    char pad45DC[0x4C50 - 0x45DC];
    unsigned char keepsPicture; // 0x4C50
};

int VIRaster::Init(void *memory, int newWidth, int newHeight, int newKeepsPicture)
{
    keepsPicture = newKeepsPicture;
    VIColor32 color;
    color.Set(clearColor);
    if (newWidth != 640 || newHeight != 448)
        return -1;
    frame = 0;
    if (!keepsPicture)
        sceGsResetGraph(0, 1, 2, 0);
    sceGsSetDefDBuffDc(&DBuffer, 10, 640, 448, 3, 49, 1);
    unsigned long clear = (unsigned long)color.r | (unsigned long)color.g << 8 | (unsigned long)color.b << 16 | (unsigned long)color.a << 24 | (unsigned long)0x3F800000 << 32;
    DBuffer.clear0.color = clear;
    DBuffer.clear1.color = clear;
    DBuffer.draw0[0].dither = 1;
    DBuffer.draw0[1].dither = 1;
    DBuffer.draw1[0].dither = 1;
    DBuffer.draw1[1].dither = 1;
    GSDisplayEnv *display = DBuffer.display;
    display->shown.base = 70;
    DBuffer.draw0[0].frame.base = 0;
    DBuffer.draw0[1].frame.base = 0;
    DBuffer.draw1[0].frame.base = 70;
    DBuffer.draw1[1].frame.base = 70;
    DBuffer.draw0[0].zbuffer.base = 140;
    DBuffer.draw0[1].zbuffer.base = 140;
    DBuffer.draw1[0].zbuffer.base = 140;
    DBuffer.draw1[1].zbuffer.base = 140;
    FlushCache(0);
    nearZ = 16.0f;
    farZ = 8388608.0f;
    InitSPRDoubleBuffer();
    width = newWidth;
    height = newHeight;
    return Init() < 0 ? -1 : 0;
}

// Unit main/cacheClear: texture cache helpers.
void textureSmoothBorder(int, int, int, int, int, unsigned int, int, int, int);

void textureDrawBorder(int x, int y, int w, int h, int color, unsigned int flags, char *unused, int a, int b)
{
    textureSmoothBorder(x - 1, y - 4, w + 2, h + 8, color, flags, 2, a, b);
}

unsigned int *skipHuffman(unsigned int *p)
{
    p++;
    while (p[1] != -1) {
        p += 2;
    }
    return p + 2;
}

#include "texture.h"
#include "mem.h"

extern const char D_00463530[];     // "textureCacheBuffer"
extern void *uncompCacheAlloc;
extern char *uncompCacheBuffer;
extern char *uncompCache;

// Gets the buffer the textures are decompressed into (0x500100 bytes, 128-byte aligned; the cache starts 0x70 into it).
void textureAllocateCacheBuffer(void)
{
    if (uncompCacheAlloc)
        memFree(uncompCacheAlloc);
    char *p = (char *)memAlloc(0x500100, (char *)D_00463530);
    uncompCacheAlloc = p;
    uncompCacheBuffer = (char *)(((int)p + 0x7F) & -0x80);
    uncompCache = uncompCacheBuffer + 0x70;
}

struct DecodeRequest {
    _texture *tex;              // 0x00
    int arg;                    // 0x04
};

#ifdef NONMATCHING
extern volatile int decodeQHead;
extern int decodeQTail;
extern DecodeRequest decodeQ[64];   // a ring: the decompression thread takes from the tail

// 11/21 aligned, 8 bytes over: retail reads the volatile head three times as here, but forms the address of the second
// field as (decodeQ + 4) + head * 8 in its own register and stores the new head last; ours stores the head before the arg.
// Asks the decompression thread to unpack the texture (dropped when the queue is full).
void texCacheData(_texture *t, int arg)
{
    int next = (decodeQHead + 1) & 0x3F;
    if (next != decodeQTail) {
        decodeQ[decodeQHead].tex = t;
        decodeQ[decodeQHead].arg = arg;
        decodeQHead = next;
    }
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: matches (exact bytes) only with `volatile` on texDecodeStarted (retail reloads it) and on the two timer
// reads. Both are plausible for thread-shared data and a hardware register, but tools/fakematch.py rejects volatile.
extern _texture *volatile texDecodeStarted;     // set by the decompression thread
extern int drawFrameNm;
extern int decompressThreadid;
extern int texLastDecompressionTime;
extern "C" int WakeupThread(int thread);

// Wakes the decompression thread and records how long (in timer ticks) that took.
void texProcessDecompress(void)
{
    int start = *(volatile int *)0x10000000;
    if (texDecodeStarted)
        texDecodeStarted->drawFrame = drawFrameNm;
    WakeupThread(decompressThreadid);
    texLastDecompressionTime = *(volatile int *)0x10000000 - start;
}
#endif

extern const float D_0047FFF8;      // texture units to pixels
extern const float D_0047FFFC;
void _textureDrawFloat(_texture *t, float x, float y, int a, unsigned int color, float sx, float sy);
void _textureDrawColor(_texture *t, int x, int y, int a, unsigned int color);

// The same, with x and y in fractions of the 640 x 224 screen.
void textureDrawFloat(_texture *t, float x, float y, int a, unsigned int color, float sx, float sy)
{
    _textureDrawFloat(t, x * 640.0f * D_0047FFF8, y * 224.0f * D_0047FFFC, a, color, sx, sy);
}

void textureDrawColor(_texture *t, int x, int y, int a, unsigned int color)
{
    _textureDrawColor(t, x, y, a, color);
}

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
#include "resource.h"       // memAlloc, memFree
#include "light.h"          // Packet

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
// FAKEMATCH: matches (exact bytes) only with `volatile` on texDecodeStarted (retail reloads it, as the decompression
// thread sets it) and on the two timer reads (`*(volatile int *)0x10000000`). Both are plausible for thread-shared data
// and a hardware register, but tools/fakematch.py rejects volatile; written here without it (17/21 aligned).
extern _texture *texDecodeStarted;
extern int drawFrameNm;
extern int decompressThreadid;
extern int texLastDecompressionTime;
extern "C" int WakeupThread(int thread);

// Wakes the decompression thread and records how long (in timer ticks) that took.
void texProcessDecompress(void)
{
    int start = *(int *)0x10000000;
    if (texDecodeStarted)
        texDecodeStarted->drawFrame = drawFrameNm;
    WakeupThread(decompressThreadid);
    texLastDecompressionTime = *(int *)0x10000000 - start;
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

extern "C" void *memset(void *, int, unsigned);
extern char textureUncompBufferLocked;      // 0 free, 1 and 2 on the way to locked, 3 locked
extern UncompEntry uncompMap[0x500];
extern int uncompSpin;
extern _texture *texDecodeStarted;
extern char needToClearCacheBuffer;

#ifdef NONMATCHING
// 35/36 aligned, same size: retail does not fill the delay slot of the `if (needToClearCacheBuffer)` branch with the store
// of texDecodeStarted (it uses the lw of the buffer), as if that store were volatile (the decompression thread owns it);
// FAKEMATCH candidate: `extern _texture *volatile texDecodeStarted` (not tried: fakematch rejects volatile).
// Takes the decompression buffer for the caller once it is locked (3): forgets which textures lived in it and clears it
// when asked. Returns the buffer, or 0 while it is not locked yet.
char *textureLockCacheBuffer(void)
{
    if (!textureUncompBufferLocked)
        textureUncompBufferLocked = 1;
    if (textureUncompBufferLocked < 3)
        return 0;
    for (int i = 0; i < 0x500; i++) {
        if (uncompMap[i].owner)
            uncompMap[i].owner->data = 0;
        uncompMap[i].owner = 0;
    }
    uncompSpin = 0;
    texDecodeStarted = 0;
    if (needToClearCacheBuffer) {
        needToClearCacheBuffer = 0;
        memset(uncompCacheBuffer, 0, 0x500000);
    }
    return uncompCacheBuffer;
}
#endif

#ifdef NONMATCHING
// 38/71 aligned, same size (0x124): retail reloads *s after the store into the codes table (as if they aliased) and
// keeps p in a copy of the argument register; ours holds the value across the store and allocates the loop differently.
// Tried: pointer vs indexed forms, int/unsigned element types, `&gsubtracts[32] - len`; permuter 2 minutes without gain.
extern unsigned int gsubtracts[32];
extern int gbits[64];

// Prepares the decoding tables from a Huffman code description: the first word is the shortest code length, then pairs
// (code, offset) up to a pair whose offset is -1. Fills gsubtracts (indexed from the longest length down) and gbits
// (the codes, 32 slots padded with 0x7FFFFFFF, each group of four reversed).
void processHuffman(unsigned int *p)
{
    int codes[32];
    gsubtracts[0] = 33 - *p;
    int len = *p;
    p++;
    int *c = codes;
    unsigned int *s = &gsubtracts[32] - len;
    while (p[1] != -1) {
        *s = *p >> (32 - len);
        len++;
        *c++ = *p++ >> 2;
        *s -= *p++;
        s--;
    }
    while (c - codes != 32)
        *c++ = 0x7FFFFFFF;
    int *src = codes;
    int *dst = gbits;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++)
            *(dst + 3 - j) = src[j];
        dst += 4;
        src += 4;
    }
}
#endif

// Walks the page chains of the textures in the buffer (a consistency check) while nothing is being decoded.
void checkDecompCache(void)
{
    if (texDecodeStarted)
        return;
    for (int i = 0; i < 0x500; i++) {
        if (uncompMap[i].owner) {
            UncompEntry *e = &uncompMap[(uncompMap[i].owner->data - uncompCache) >> 12];
            if (e) {
                UncompEntry *p = e;
                while ((p = p->next) != 0)
                    ;
            }
        }
    }
}

void rectangleDraw(int x1, int y1, int x2, int y2, int color, unsigned int flags);

// The outline of a rectangle, one pixel thick (with `rounded` the corner pixels are left out).
void boxDraw(int x1, int y1, int x2, int y2, int color, unsigned int flags, int rounded)
{
    if (rounded) {
        rectangleDraw(x1 + 1, y1, x2 - 1, y1 + 1, color, flags);
        rectangleDraw(x1 + 1, y2 - 1, x2 - 1, y2, color, flags);
        rectangleDraw(x1, y1 + 1, x1 + 1, y2 - 1, color, flags);
        rectangleDraw(x2 - 1, y1 + 1, x2, y2 - 1, color, flags);
    } else {
        rectangleDraw(x1, y1, x2, y1 + 1, color, flags);
        rectangleDraw(x1, y2 - 1, x2, y2, color, flags);
        rectangleDraw(x1, y1, x1 + 1, y2, color, flags);
        rectangleDraw(x2 - 1, y1, x2, y2, color, flags);
    }
}

#ifdef NONMATCHING
extern unsigned char unscrambleTable[256];

// Draft. Builds the table that maps the position of a texel in the swizzled texture memory to its place in the image.
void makeUnscrambleTable(void)
{
    int index = 0;
    for (int i = 0; i < 8; i++) {
        int rowBit = (i & 1) << 1;
        int rowBase = (i << 5) & 0xC0;
        for (int j = 0; j < 8; j++) {
            int colBase = rowBase + (((j & 1) | rowBit | ((j & 6) << 1)) << 2);
            for (int k = 0; k < 4; k++) {
                int n = colBase + k;
                int v[2];
                int hi = n >> 2;
                int low = (hi & 2) >> 1 | (n & 1) << 1;
                int top = n >> 6;
                v[0] = ((hi & 1) | ((hi & 0xC) >> 1) | ((n & 2) << 2)) ^ (((top & 1) ^ (low >> 1)) << 2);
                v[1] = ((top & 3) << 2) + low;
                unscrambleTable[index++] = (unsigned char)v[0] + (v[1] << 4);
            }
        }
    }
}
#endif

// An address inside a page: the offset's top bits (above bit 17) number the page in `map`, which is where that one went.
#ifdef NONMATCHING
#define PAGE_ADDRESS(page, map, offset) \
    ((page) + (((map)[(offset) >> 17] << 17) + ((offset) & 0x1FFFF)))

// 86/101 aligned, same size: only register numbering is left (retail loads the page-relative offset into a1 and keeps
// the relocated word of each block in v0/v1; an inline helper for the relocation made it worse, 82/101).
// The same for a page that was loaded with the level's texture pages: the offsets name a page (renumbered by `map`) and a place in it.
void textureInitTexture(_worldHeader *w, _texture *t, unsigned char *map, char *page)
{
    if (t->drawFrame)
        return;
    int addr = t->tableAt;
    t->f0A = -0x5805;
    t->drawFrame = -1;
    addr = (int)PAGE_ADDRESS(page, map, addr);
    int flags = (unsigned short)t->flags;
    t->tableAt = addr;
    int *table = (int *)addr;
    if (flags & 1) {
        *table = (int)PAGE_ADDRESS(page, map, *table);
        return;
    }
    if (!(flags & 0x100))
        return;
    int total = 0x48;
    signed char *q = (signed char *)table;
    *(int *)q = (int)PAGE_ADDRESS(page, map, *(int *)q);
    q += 4;
    while (q[0] != -1) {
        int a = q[0], b = q[1], c = q[2], d = q[3];
        q += 4;
        total += 6 + (((d - b) << 11) + 0x800) * (c - a + 1) / 128;
        for (int i = b; i <= d; i++) {
            for (int j = a; j <= c; j++) {
                *(int *)q = (int)PAGE_ADDRESS(page, map, *(int *)q);
                q += 4;
            }
        }
    }
    t->size6 = total;
}
#endif

// Turns the offsets inside a freshly loaded texture into addresses (once: drawFrame is -1 afterwards) and works
// out the size of its block table in 128-byte units.
void textureInitTexture(_texture *t)
{
    if (t->drawFrame)
        return;
    int *table = (int *)(t->tableAt + (int)t);
    t->drawFrame = -1;
    t->f0A = -0x5805;
    int flags = (unsigned short)t->flags;
    t->tableAt = (int)table;
    if (flags & 1)
        return;
    if (!(flags & 0x100))
        return;
    int total = 0x48;
    signed char *q = (signed char *)table;
    *(int *)q += (int)t;
    q += 4;
    while (q[0] != -1) {
        int a = q[0], b = q[1], c = q[2], d = q[3];
        q += 4;
        total += 6 + (((d - b) << 11) + 0x800) * (c - a + 1) / 128;
        for (int i = b; i <= d; i++) {
            for (int j = a; j <= c; j++) {
                *(int *)q += (int)t;
                q += 4;
            }
        }
    }
    t->size6 = total;
}

extern const char D_00463620[];     // "always loaded page"
extern const char D_00484100[];     // "%s.tex"
extern int nmAlwaysPages;
extern AlwaysLoadedPage alwaysLoadedPage[];
extern _worldHeader *world;
void textureInitTexture(_worldHeader *w, _texture *t, unsigned char *map, char *page);

#ifdef NONMATCHING
// 77/99 aligned, 8 bytes over: register numbering (retail keeps the address of engineCurrentLevelName in fp, loads world
// into a0 first) and the identity-map fill counts with a decrementing pointer instead of an index.
// Loads the textures the level wants resident from the level's .tex file and prepares them.
void texLoadAlwaysLoadedPages(void)
{
    for (int i = 0; i < nmAlwaysPages; i++) {
        int page = alwaysLoadedPage[i].page;
        int size = (world->pages[page - world->firstPage].size + 0x7FF) & -0x800;
        char *data = (char *)memAlloc(size, (char *)D_00463620);
        alwaysLoadedPage[i].data = data;
        texturePageTable[page] = i + 9;
        texturePageLoc[i + 9] = data;
        char name[0x70];
        sprintf(name, D_00484100, engineCurrentLevelName);
        cdLoad(name, data, size, world->pages[page - world->firstPage].offset);
        unsigned char map[256];
        for (int j = 255; j >= 0; j--)
            map[j] = j;
        _texture *tex = (_texture *)(data + 0x40);
        for (int n = *(int *)data; n > 0; n--, tex++)
            textureInitTexture(world, tex, map, data);
    }
}
#endif

extern const char D_004635E8[];     // "Assertion \"%s\" failed in %s:%d  context:%s (%x)\n"
extern const char *context;         // what the game is doing, for the report

// A failed assertion: reports the expression, the place and the context (to all three outputs) and crashes into the
// debugger.
void __assert(const char *file, unsigned int line, const char *expr, int value)
{
    scePrintf(D_004635E8, expr, file, line, context, value);
    scePrintf(D_004635E8, expr, file, line, context, value);
    scePrintf(D_004635E8, expr, file, line, context, value);
    *(int *)0 = 0;
}

extern int cacheHead;
extern int cacheTail;
extern TexCacheEntry cache_006E5D80[16];
extern _texture dummyTex;

// Empties the ring of cached textures: every texture in it is marked as not cached, every slot points at the dummy.
void cacheClear(void)
{
    int i = cacheTail;
    int head = cacheHead;
    cache_006E5D80[i].tex->flag18 = 0;
    while (i != head) {
        i = (i + 1) & 0xF;
        cache_006E5D80[i].tex->flag18 = 0;
    }
    cacheTail = 0;
    cacheHead = 0;
    for (int j = 0; j < 16; j++) {
        cache_006E5D80[j].tex = &dummyTex;
        cache_006E5D80[j].f04 = 0;
        cache_006E5D80[j].f06 = 0;
        cache_006E5D80[j].refs = 0;
    }
}

#ifdef NONMATCHING
// FAKEMATCH: 95/97 with decodeQTail and texDecodeStarted declared `volatile` (the decompression thread shares them):
// retail re-reads decodeQTail for `decodeQHead = decodeQTail` and keeps the texDecodeStarted store after the head store.
// Without volatile (written here) the compiler stores the constants and reorders them.
extern char texturesAreLoading;
extern char texturesAreDecompressing;
extern char loadInProgress;
extern int decompressThreadid;
extern unsigned char segmentUsed[256];
extern unsigned char texturePageSegLoc[17][128];
extern int texturePageBlock[17];
extern "C" int TerminateThread(int thread);
extern "C" int StartThread(int thread, void *arg);
void textureInternalInit(void);

// Forgets everything loaded: the queues, the always-loaded pages, the decompression buffer's owners and the page tables,
// then restarts the decompression thread.
void textureClear(void)
{
    decodeQTail = 0;
    texturesAreLoading = 0;
    decodeQHead = decodeQTail;
    texturesAreDecompressing = 0;
    for (int i = 0; i < nmAlwaysPages; i++) {
        if (alwaysLoadedPage[i].data) {
            memFree(alwaysLoadedPage[i].data);
            alwaysLoadedPage[i].data = 0;
        }
    }
    for (int i = 0; i < 0x500; i++) {
        if (uncompMap[i].owner)
            uncompMap[i].owner->data = 0;
        uncompMap[i].owner = 0;
    }
    uncompSpin = 0;
    for (int i = 0; i < 0x9C40; i++)
        texturePageTable[i] = 0xFF;
    for (int i = 0; i < 17; i++) {
        texturePageBlock[i] = -1;
        for (int j = 127; j >= 0; j--)
            texturePageSegLoc[i][j] = 0xFF;
    }
    unsigned char *used = segmentUsed;
    used += 255;
    for (int i = 255; i >= 0; i--)
        *used-- = 0;
    decodeQTail = 0;
    decodeQHead = decodeQTail;
    texDecodeStarted = 0;
    TerminateThread(decompressThreadid);
    StartThread(decompressThreadid, 0);
    loadInProgress = 0;
    cacheClear();
    textureInternalInit();
    textureUncompBufferLocked = 0;
}
#endif

#ifdef NONMATCHING
// Everything is retail's (the loops as in textureClear) except where the thread's gp comes from: retail reads the $gp
// register itself (`add a2,zero,gp`, a hand-written instruction: inline asm in the original), ours loads the address of
// _gp (lui/addiu) and so schedules the constants around it differently. No plain C++ spelling reads $gp.
struct ThreadParam {
    unsigned status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    char rest[0x18];
};
extern ThreadParam texdecompress;
extern char decompressStack[];
extern "C" int CreateThread(ThreadParam *param);
extern "C" int StartThread(int thread, void *arg);
extern char _gp[];
void texDecompressThread(void *arg);
void makeUnscrambleTable(void);

// Sets the texture caches up empty: the ring of cached textures, the decompression buffer's owners, the page tables, and
// starts the decompression thread once.
void textureInternalInit(void)
{
    cacheTail = 0;
    cacheHead = 0;
    for (int j = 0; j < 16; j++) {
        cache_006E5D80[j].tex = &dummyTex;
        cache_006E5D80[j].f04 = 0;
        cache_006E5D80[j].f06 = 0;
        cache_006E5D80[j].refs = 0;
    }
    for (int i = 0x4FF; i >= 0; i--)
        uncompMap[i].owner = 0;
    uncompSpin = 0;
    for (int i = 0; i < 0x9C40; i++)
        texturePageTable[i] = 0xFF;
    for (int i = 0; i < 17; i++) {
        texturePageBlock[i] = -1;
        for (int j = 127; j >= 0; j--)
            texturePageSegLoc[i][j] = 0xFF;
    }
    unsigned char *used = segmentUsed;
    used += 255;
    for (int i = 255; i >= 0; i--)
        *used-- = 0;
    memset(texturePageLoc, 0, 0x44);
    makeUnscrambleTable();
    if (!decompressThreadid) {
        texdecompress.entry = texDecompressThread;
        texdecompress.stack = decompressStack;
        texdecompress.stackSize = 0x4000;
        texdecompress.gpReg = _gp;
        texdecompress.initPriority = 6;
        int id = CreateThread(&texdecompress);
        decompressThreadid = id;
        StartThread(id, 0);
    }
}
#endif

#ifdef NONMATCHING
// 58/144 aligned, 0x230 vs 0x240: the logic is retail's (refs is a signed short: lh). Retail walks the ring with two
// registers (the entry index `i`, and a1 = the new tail written to cacheTail, copied to i at the loop end) and keeps the
// newest entry's address in a register across the loops; ours uses one variable and recomputes it.
extern int textureBufferSize;
extern unsigned short textureBufferStartAddress asm("textureBufferStartAddress_0048695C");

// Gives the texture a place in the cache buffer: right after the newest cached texture when it fits, else at the start
// of the buffer. Textures in the way (from the oldest on) are dropped from the ring; one still in use (refs) makes it
// give up and leave the texture uncached.
void textureCacheIn(_texture *t)
{
    int size = t->blockSize;
    if (!size)
        size = 1;
    int head = cacheHead;
    int tail = cacheTail;
    int start;
    if (head != tail && textureBufferSize - cache_006E5D80[(head - 1) & 0xF].f06 >= size) {
        start = cache_006E5D80[(head - 1) & 0xF].f06;
    } else {
        start = 0;
        TexCacheEntry *newest = &cache_006E5D80[(head - 1) & 0xF];
        while (newest->f04 < cache_006E5D80[tail].f04) {
            if (cache_006E5D80[tail].refs)
                return;
            cache_006E5D80[tail].tex->flag18 = 0;
            tail = (tail + 1) & 0xF;
            cacheTail = tail;
        }
        head = cacheHead;
    }
    if (tail != head && cache_006E5D80[tail].f04 >= start) {
        while (cache_006E5D80[tail].f04 < start + size) {
            if (cache_006E5D80[tail].refs)
                return;
            cache_006E5D80[tail].tex->flag18 = 0;
            tail = (tail + 1) & 0xF;
            cacheTail = tail;
            if (tail == head || cache_006E5D80[tail].f04 < start)
                break;
        }
        head = cacheHead;
    }
    int next = (head + 1) & 0xF;
    if (next == tail) {
        if (cache_006E5D80[next].refs)
            return;
        cache_006E5D80[next].tex->flag18 = 0;
        cacheTail = (next + 1) & 0xF;
    }
    TexCacheEntry *e = &cache_006E5D80[head];
    e->f06 = start + size;
    e->f04 = start;
    e->refs = 0;
    e->tex = t;
    t->cacheIndex = cacheHead;
    t->flag18 = textureBufferStartAddress + start;
    cacheHead = next;
}
#endif

#ifdef NONMATCHING
extern int GLISTSIZE;
extern unsigned long long *glistp;
extern unsigned long long *gstart;
struct _drawRecord;
void drawTexture(Packet &p, _texture *t, int x, int y, int a, int b, int c, int d);
void drawAddToList(void *list, int color, _texture *t, _drawRecord *rec, int mode);

// Draft: queues a textured quad at (x, y) tinted with `color` as a GS packet at the end of the display list.
void _textureDrawColor(_texture *t, int x, int y, int a, unsigned int color)
{
    if (GLISTSIZE - (glistp - gstart) >= 3000) {
        Packet pk;
        unsigned long long *g = glistp;
        unsigned *w32 = (unsigned *)g;
        w32[2] = 0x11000000;
        pk.tag = w32;
        w32 = (unsigned *)g + 3;
        *w32 = 0x50000000;
        pk.vif = w32;
        unsigned long long *w = g + 2;
        w[1] = 0xE;
        w[0] = ((unsigned long long)0x10000000 << 32) | 0x8000;
        pk.gif = (unsigned *)w;
        w = g + 4;
        w[1] = 0x3F;
        w[0] = 0;
        w = g + 6;
        w[1] = 6;
        w[0] = 0;
        w = g + 8;
        w[1] = 0x14;
        w[0] = 1;
        w = g + 10;
        w[1] = 1;
        w32 = (unsigned *)w;
        w32[0] = color;
        w32[1] = 0;
        w = g + 12;
        w[1] = 0x42;
        w[0] = 0x44;
        w = g + 14;
        w[0] = 0x156;
        w[1] = 0;
        w = g + 16;
        w[0] = 0x3001D;
        w[1] = 0x47;
        pk.cur = (unsigned *)(g + 18);
        drawTexture(pk, t, x, y + 1, 0, 0, t->width, t->height);
        // (unfinished: after the call the tag, GIF and DIRECT sizes are patched in from pk, then
        // drawAddToList(glistp, color, t, 0, 1) and glistp = pk.cur)
    }
}
// FAKEMATCH: retail writes the packet words strictly in source order, each through a fresh `glistp + n` address (as if
// the display list were volatile; the upstream C uses volatile pointers for it), where this compiler schedules the stores
// freely (2/129 aligned). Every texture draw function of this unit (0x16D6D8..0x16F5E8) builds its packet this way.
#endif

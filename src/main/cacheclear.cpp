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

// The decode ring is shared with the decompression thread (texDecompressThread takes from the tail): its indices
// and texDecodeStarted are volatile in the original (retail re-reads them; config/volatile_globals.txt).
extern volatile int decodeQHead;
extern volatile int decodeQTail;
extern DecodeRequest decodeQ[64];   // a ring: the decompression thread takes from the tail

#ifdef NONMATCHING
// FAKEMATCH: matches (21/21) with the two slot words stored through `*(volatile int *)((char *)decodeQ + head * 8 [+ 4])`:
// the queue is shared with the decompression thread, so its stores are volatile for real, but decodeQ is not in
// config/volatile_globals.txt (a file this run may not edit), so a plain declaration gives 13/21 (the head is stored before
// the argument and the second field's address is formed from the base). The upstream C has the same volatile stores.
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

extern _texture *volatile texDecodeStarted;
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
extern _texture *volatile texDecodeStarted;
extern char needToClearCacheBuffer;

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

// decodeQTail, decodeQHead and texDecodeStarted are volatile (shared with the decompression thread): retail re-reads
// decodeQTail for `decodeQHead = decodeQTail` and keeps the texDecodeStarted store after the head store.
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

// Draft, 23/168 aligned, 0x7C bytes short (same FAKEMATCH caveat as above). Queues the texture as a flat quad at (x, y) with the colour
// word `color` and no dithering: a GS packet at the end of the display list holding the fixed state registers, the
// colour, the rectangle (position in 1/16 pixel steps, the size from the texture) and the closing GIF/VIF sizes.
void textureDrawColorND(_texture *t, int x, int y, int a, unsigned int color)
{
    if (GLISTSIZE - (glistp - gstart) >= 3000) {
        unsigned long long *g = glistp;
        short w = t->width;
        long long y0 = y * 16 + 0x7200;
        int h16 = t->height * 16;
        int x0 = (x << 5) + 0x5800;
        g[2] = ((unsigned long long)0x10000000 << 32) | 0x8000;
        unsigned long long *end = g + 26;
        unsigned long long tag = ((((end - g) * 8) >> 3) - 2) >> 1 | 0x10000000;
        g[3] = 0xE;
        g[5] = 0x3F;
        g[4] = 0;
        g[7] = 6;
        g[6] = 0;
        g[9] = 0x14;
        g[8] = 0x61;
        g[11] = 1;
        ((unsigned *)g)[20] = color;
        g[13] = 0x42;
        g[12] = 0x2A;
        g[14] = 0x156;
        g[15] = 0;
        g[17] = 0x47;
        g[16] = 0x3001C;
        g[18] = 0x40004;
        g[19] = 3;
        unsigned long long z = 0xA000ULL << 20;
        g[21] = 5;
        g[20] = x0 | (y0 << 16) | z;
        g[23] = 3;
        g[22] = (((h16 + 4) << 16) | (w * 16 + 4));
        g[25] = 5;
        g[24] = (x0 + (w << 5)) | ((y0 + h16) << 16) | z;
        ((unsigned *)g)[2] = 0x11000000;
        ((unsigned *)g)[3] = 0x5000000C;
        unsigned long long *gif = g + 2;
        ((unsigned *)g)[21] = 0;
        *gif |= (((end - gif) * 8 >> 3) - 2) >> 1;
        *g = tag;
        unsigned long long *next = end;
        if (((tag >> 0x1C) & 7) == 1) {
            *g = (tag & 0x8FFFFFFF) | 0x60000000;
        } else {
            *end = 0x60000000;
            end[1] = 0;
            next = g + 28;
        }
        unsigned long long *list = glistp;
        glistp = next;
        drawAddToList(list, a, t, 0, 0);
    }
}

// Draft, 11/186 aligned, 0xEC bytes short (same FAKEMATCH caveat as above). Retail also turns the float position into
// x * 32 + 22528 and y * 16 + 29184 and the call to drawAddToList takes them (m2c shows two float arguments); the last
// two floats are not understood and left out. A quad of the whole texture at the float position (x, y) in the
// colour word `color`, with the fixed 0x46E40000 corner words: a GS packet like textureDrawColorND's.
void _textureDrawFloat(_texture *t, float x, float y, int a, unsigned int color, float u, float v)
{
    if (GLISTSIZE - (glistp - gstart) >= 3000) {
        unsigned long long *g = glistp;
        g[2] = ((unsigned long long)0x10000000 << 32) | 0x8000;
        unsigned long long *end = g + 26;
        unsigned long long tag = ((((end - g) * 8) >> 3) - 2) >> 1 | 0x10000000;
        g[3] = 0xE;
        g[5] = 0x3F;
        g[4] = 0;
        g[7] = 6;
        g[6] = 0;
        g[9] = 0x14;
        g[8] = 0x61;
        g[11] = 1;
        g[12] = 0x44;
        g[13] = 0x42;
        g[14] = 0x156;
        g[15] = 0;
        g[17] = 0x47;
        g[16] = 0x3001D;
        g[18] = 0x80008;
        g[19] = 3;
        g[21] = 5;
        unsigned long long corner = 0x46E40000ULL | (0x46E40000ULL << 16) | (0xA000ULL << 20);
        g[20] = corner;
        g[23] = 3;
        g[22] = ((unsigned long long)t->height << 20) | (t->width * 16);
        g[24] = corner;
        g[25] = 5;
        ((unsigned *)g)[2] = 0x11000000;
        ((unsigned *)g)[3] = 0x5000000C;
        ((unsigned *)g)[20] = color;
        ((unsigned *)g)[21] = 0;
        g[2] |= (((end - (g + 2)) * 8 >> 3) - 2) >> 1;
        *g = tag;
        unsigned long long *next = end;
        if (((tag >> 0x1C) & 7) == 1) {
            *g = (tag & 0x8FFFFFFF) | 0x60000000;
        } else {
            *end = 0x60000000;
            end[1] = 0;
            next = g + 28;
        }
        unsigned long long *list = glistp;
        glistp = next;
        drawAddToList(list, a, t, 0, 0);
    }
}

extern int engineScissory1;
extern int engineScissory2;
extern int engineScreenSlide;
extern char supersampleMode;
int engineGetField();

// Draft, 48/254 aligned, 0x54 bytes short (same FAKEMATCH caveat as above). Draws the texture at (x, y) in `color` as a halo (the
// special blend word `halo`), clipped to the scissor rectangle (x1, y1)-(x2, y2) (screen slide taken off y, doubled
// when supersampling) which is put back to the full screen afterwards.
void textureDrawColorSpecialHalo(_texture *t, int x, int y, int a, unsigned int color, int halo, int x1, int y1, int x2,
                                 int y2)
{
    if (GLISTSIZE - (glistp - gstart) >= 3000) {
        Packet pk;
        unsigned long long *g = glistp;
        unsigned long long blend = (halo * 16) | 0x1000C | 0x20001;
        g[2] = ((unsigned long long)0x10000000 << 32) | 0x8000;
        g[3] = 0xE;
        g[5] = 0x3F;
        ((unsigned *)g)[2] = 0x11000000;
        int cx2 = x2 >= 0x280 ? 0x27F : x2;
        g[4] = 0;
        g[7] = 6;
        g[6] = 0;
        g[9] = 0x14;
        g[8] = 1;
        g[11] = 1;
        g[13] = 0x42;
        g[12] = 0x48;
        g[15] = 0x3D;
        g[14] = 0xFFFFFF & color;
        g[17] = 0xA;
        g[16] = 0;
        g[18] = 0x176;
        g[19] = 0;
        g[20] = 0x1212303012123030ULL;
        ((unsigned *)g)[3] = 0x50000000;
        g[21] = 0x44;
        ((unsigned *)g)[20] = 0x80808080;
        int cx1 = x1 < 0 ? 0 : x1;
        ((unsigned *)g)[21] = 0;
        g[23] = 0x47;
        g[22] = blend;
        pk.tag = (unsigned *)g;
        pk.gif = (unsigned *)(g + 2);
        pk.vif = (unsigned *)g + 3;
        long long cy1 = y1 - engineScreenSlide;
        long long cy2 = y2 - engineScreenSlide;
        if (cy2 >= 0x1C0)
            cy2 = 0x1BF;
        if (cy1 < 0)
            cy1 = 0;
        unsigned long long *c = g + 24;
        if (supersampleMode) {
            int extra = (engineGetField() & 1) * (cy2 & 1);
            c[1] = 0x40;
            c[0] = (cx1 * 2) | (((((cy2 >> 1) + extra) * 2) - 1) << 0x30) | (cy1 << 0x20) | (((cx2 * 2) - 1) << 0x10);
        } else {
            c[0] = cx1 | (cy2 << 0x30) | (cy1 << 0x20) | ((long long)cx2 << 0x10);
            c[1] = 0x40;
        }
        pk.cur = (unsigned *)(c + 2);
        drawTexture(pk, t, x, y, 0, 0, t->width, t->height);
        unsigned long long *q = (unsigned long long *)pk.cur;
        q[0] = 0x3131757531317575ULL;
        q[1] = 0x44;
        q[2] = ((unsigned long long)engineScissory2 << 0x30) | ((unsigned long long)engineScissory1 << 0x20) |
               0x04FF0000;
        q[3] = 0x40;
        unsigned *e = (unsigned *)(q + 4);
        unsigned long long tag = ((((e - (unsigned *)g) * 4) >> 3) - 2) >> 1 | 0x10000000;
        *(unsigned long long *)pk.gif |= (((e - pk.gif) * 4 >> 3) - 2) >> 1;
        *pk.vif |= ((e - pk.vif) * 4 - 4) >> 4;
        *g = tag;
        if (((tag >> 0x1C) & 7) == 1) {
            *g = (tag & 0x8FFFFFFF) | 0x60000000;
        } else {
            e[0] = 0x60000000;
            e[2] = 0;
            e += 4;
        }
        unsigned long long *list = glistp;
        glistp = (unsigned long long *)e;
        drawAddToList(list, a, t, 0, 0);
    }
}

// Draft, 31/234 aligned, 0x5C bytes short (same FAKEMATCH caveat as above; the retail swap is a template `swap`). Draws the texture at (x, y) in `color` clipped to the
// scissor rectangle (x1, y1)-(x2, y2), flipped in u and/or v (with a swap of the texel corners) as asked, and puts the
// full-screen scissor back.
void textureDrawSuperColor(_texture *t, int x, int y, int a, unsigned int color, int x1, int y1, int x2, int y2,
                           char flipU, char flipV)
{
    if (GLISTSIZE - (glistp - gstart) >= 3000) {
        Packet pk;
        unsigned long long *g = glistp;
        g[2] = ((unsigned long long)0x10000000 << 32) | 0x8000;
        g[3] = 0xE;
        long long cy2 = y2 - engineScreenSlide;
        g[5] = 0x3F;
        long long cy1 = y1 - engineScreenSlide;
        int cx2 = x2 > 0x280 ? 0x280 : x2;
        g[4] = 0;
        g[7] = 6;
        g[6] = 0;
        if (cy2 >= 0x1C0)
            cy2 = 0x1BF;
        g[9] = 0x14;
        g[8] = 1;
        g[11] = 1;
        g[13] = 0x42;
        g[12] = 0x44;
        ((unsigned *)g)[2] = 0x11000000;
        g[14] = 0x156;
        g[15] = 0;
        ((unsigned *)g)[3] = 0x50000000;
        int cx1 = x1 < 0 ? 0 : x1;
        ((unsigned *)g)[20] = color;
        if (cy1 < 0)
            cy1 = 0;
        g[17] = 0x47;
        g[16] = 0x3001D;
        ((unsigned *)g)[21] = 0;
        pk.tag = (unsigned *)g;
        pk.gif = (unsigned *)(g + 2);
        pk.vif = (unsigned *)g + 3;
        unsigned long long *c = g + 18;
        if (supersampleMode) {
            int extra = (engineGetField() & 1) * (cy2 & 1);
            c[1] = 0x40;
            c[0] = (cx1 * 2) | (((((cy2 >> 1) + extra) * 2) - 1) << 0x30) | (cy1 << 0x20) | (((cx2 * 2) - 1) << 0x10);
            pk.cur = (unsigned *)(c + 2);
        } else {
            c[0] = cx1 | (cy2 << 0x30) | (cy1 << 0x20) | ((long long)cx2 << 0x10);
            c[1] = 0x40;
            pk.cur = (unsigned *)(c + 2);
        }
        int u0 = 0;
        int u1 = t->width;
        int v0 = 0;
        int v1 = t->height;
        if (flipU) {
            int tmp = u0;
            u0 = u1;
            u1 = tmp;
        }
        if (flipV) {
            int tmp = v0;
            v0 = v1;
            v1 = tmp;
        }
        drawTexture(pk, t, x, y, u0, v0, u1, v1);
        unsigned long long *q = (unsigned long long *)pk.cur;
        q[0] = ((unsigned long long)engineScissory2 << 0x30) | ((unsigned long long)engineScissory1 << 0x20) | 0x04FF0000;
        q[1] = 0x40;
        unsigned *e = (unsigned *)(q + 2);
        unsigned long long tag = ((((e - (unsigned *)g) * 4) >> 3) - 2) >> 1 | 0x10000000;
        *(unsigned long long *)pk.gif |= (((e - pk.gif) * 4 >> 3) - 2) >> 1;
        *pk.vif |= ((e - pk.vif) * 4 - 4) >> 4;
        *g = tag;
        if (((tag >> 0x1C) & 7) == 1) {
            *g = (tag & 0x8FFFFFFF) | 0x60000000;
        } else {
            e[0] = 0x60000000;
            e[2] = 0;
            e += 4;
        }
        unsigned long long *list = glistp;
        glistp = (unsigned long long *)e;
        drawAddToList(list, a, t, 0, 0);
    }
}

// The texture of a lump entry (lumpInitNames has made `offset` a pointer).
inline _texture *lumpTexture(void *lump, char *name) { return (_texture *)lumpFind(lump, name)->offset; }
extern const char D_00463548[];     // "interfac.lmp"
extern const char D_00463558[];     // "%stopleft.tex"
extern const char D_00463568[];     // "%stopright.tex"
extern const char D_00463578[];     // "%sbotleft.tex"
extern const char D_00463588[];     // "%sbotright.tex"
extern const char D_00463598[];     // "%sleft.tex"
extern const char D_004635A8[];     // "%sright.tex"
extern const char D_004635B8[];     // "%sbot.tex"
extern const char D_004635C8[];     // "%stop.tex"
extern const char D_004635D8[];     // "%scenter.tex"
extern const char D_004840B8[];     // "tile"
extern const char D_004840C0[];     // "btile"
extern const char D_004840C8[];     // "ctile"
extern "C" int sprintf(char *buf, const char *fmt, ...);

// Draft, 141/388 aligned, 0x4C bytes short (same FAKEMATCH caveat as above; read from the m2c output, whose last arguments of the
// textureDrawSuperColor calls are partly lost, so the scissor values passed there are a guess). Draws a frame of
// interface tiles ("tile", "btile" or "ctile" by `kind`) around the rectangle (x, y, w, h): the four corners, the edges
// repeated along the sides and (unless `noCenter`) the centre tile repeated over the inside; `skipEdges` leaves out
// the corners and edges.
void textureSmoothBorder(int x, int y, int w, int h, int a, unsigned int color, int kind, int noCenter, int skipEdges)
{
    if (GLISTSIZE - (glistp - gstart) < 3000)
        return;
    void *lump = lumpLoad((char *)D_00463548);
    const char *style;
    switch (kind) {
    case 2:
        style = D_004840B8;
        break;
    case 1:
        style = D_004840C0;
        break;
    default:
        style = D_004840C8;
        break;
    }
    char topleft[64], topright[64], botleft[64], botright[64], bot[64], top[64], left[64], right[64], center[64];
    sprintf(topleft, D_00463558, style);
    sprintf(topright, D_00463568, style);
    sprintf(botleft, D_00463578, style);
    sprintf(botright, D_00463588, style);
    sprintf(left, D_00463598, style);
    sprintf(right, D_004635A8, style);
    sprintf(bot, D_004635B8, style);
    sprintf(top, D_004635C8, style);
    sprintf(center, D_004635D8, style);
    int c = lumpTexture(lump, topleft)->width;
    int inner = c * 2;
    if (!skipEdges) {
        int bottom = y + h;
        int xr = x + w - c;
        int yb = bottom - c;
        _textureDrawColor(lumpTexture(lump, botleft), x, yb - 1, a, color);
        _textureDrawColor(lumpTexture(lump, botright), xr, yb - 1, a, color);
        _textureDrawColor(lumpTexture(lump, topleft), x, y - 1, a, color);
        _textureDrawColor(lumpTexture(lump, topright), xr, y - 1, a, color);
        for (int i = 0; i < w - inner; i += c) {
            textureDrawSuperColor(lumpTexture(lump, top), x + c + i, y, a, color, 0, 0, 0x280, yb, 0, 0);
            textureDrawSuperColor(lumpTexture(lump, bot), x + c + i, yb, a, color, 0, 0, 0x280, bottom, 0, 0);
        }
        for (int i = 0; i < h - inner; i += c) {
            textureDrawSuperColor(lumpTexture(lump, left), x, y + c + i, a, color, 0, 0, 0x280, bottom - c, 0, 0);
            textureDrawSuperColor(lumpTexture(lump, right), x + w - c, y + c + i, a, color, 0, 0, 0x280, bottom - c,
                                  0, 0);
        }
    }
    _texture *tile = lumpTexture(lump, center);
    int tw = tile->width;
    int th = tile->height;
    if (!noCenter) {
        if (kind == 2) {
            int inset = c - 0x19;
            for (int j = 0; j <= h - inner + 0x32; j += th)
                for (int i = 0; i < w - inner + 0x34; i += tw)
                    textureDrawSuperColor(tile, x + inset + i, y + (c - 0x1A) + j, a, color, 0, 0, 0x280,
                                          (y + h) - (c - 0x1A), 0, 0);
        } else {
            for (int j = 0; j < h - inner; j += th)
                for (int i = 0; i < w - inner; i += tw)
                    textureDrawSuperColor(tile, x + c + i, y + c + j, a, color, 0, 0, 0x280, (y + h) - c, 0, 0);
        }
    }
}

extern "C" void *memcpy(void *, const void *, unsigned);
extern UncompEntry *uncompMapEnd[];     // &D_006E5E84: the page list heads, 8 bytes per page

// Draft, 89/173 aligned, 0x34 bytes short. Sends the scratchpad bytes up to p->cur (the DMA tag chain being collected at 0x70000000) to
// one 4 KB page of the decompression ring (the oldest page not used in the last 3 frames is freed first), in at most
// 0xFF0 bytes; the rest is moved down to the scratchpad start and p->cur follows. The page is chained after *prevLink,
// its DMA tag goes into **prevTag (ending the chain when `last` is set and nothing is left over).
void putBlock(_texture *t, Packet *p, struct uncompMap ***prevLinkArg, int **prevTag, int last)
{
    // retail's name for UncompEntry is `uncompMap` (it shows in the mangled name)
    UncompEntry ***prevLink = (UncompEntry ***)prevLinkArg;
    t->drawFrame = drawFrameNm;
    int slot = uncompSpin;
    if (uncompMap[slot].owner && drawFrameNm - 3 < uncompMap[slot].owner->drawFrame) {
        do {
            slot++;
            if (slot >= 0x500)
                slot = 0;
            uncompSpin = slot;
        } while (uncompMap[slot].owner && drawFrameNm - 3 < uncompMap[slot].owner->drawFrame);
    }
    _texture *old = uncompMap[slot].owner;
    if (old) {
        UncompEntry *e = &uncompMap[(old->data - uncompCache) >> 12];
        old->data = 0;
        for (; e; e = e->next)
            e->owner = 0;
        slot = uncompSpin;
    }
    int cur = (int)p->cur;
    *(volatile int *)0x1000E010 = 0x100;
    int used = cur - 0x70000000;
    *(volatile int *)0x1000D010 = (int)uncompCache + (slot << 12) + 0x10;
    int sent = used > 0xFF0 ? 0xFF0 : used;
    *(volatile int *)0x1000D080 = 0x70000000;
    *(volatile int *)0x1000D020 = (sent + 15) >> 4;
    uncompMap[slot].owner = t;
    *(volatile int *)0x1000D000 = 0x100;
    int left;
    do {
        left = cur - sent;
    } while (!(*(volatile int *)0x1000E010 & 0x100));
    int rest = left - 0x70000000;
    if (rest > 0)
        memcpy((void *)0x70000000, (void *)(sent + 0x70000000), rest);
    p->cur = (unsigned *)left;
    if (*prevLink)
        **prevLink = &uncompMap[uncompSpin];
    **prevTag = (int)uncompCache + (uncompSpin << 12);
    *prevLink = (UncompEntry **)((char *)uncompMapEnd + uncompSpin * 8);
    unsigned *tag = (unsigned *)(((int)uncompCache + (uncompSpin << 12)) | 0x20000000);
    unsigned id = 0x20000000;
    if (last && rest == 0)
        id = 0x60000000;
    *tag = (sent >> 4) | id;
    *prevTag = (int *)tag;
    uncompSpin = uncompSpin + 1 >= 0x500 ? 0 : uncompSpin + 1;
}

// Draft, 41/131 aligned, 0x10 bytes short (same FAKEMATCH caveat as above). Queues the texture at (x, y) drawn with subtractive blending
// in `color` (a GS packet with the blend state, then drawTexture for the quad, then the closing sizes).
void textureDrawColorSubtractive(_texture *t, int x, int y, int a, unsigned int color)
{
    if (GLISTSIZE - (glistp - gstart) >= 3000) {
        Packet pk;
        unsigned long long *g = glistp;
        ((unsigned *)g)[2] = 0x11000000;
        pk.tag = (unsigned *)g;
        ((unsigned *)g)[3] = 0x50000000;
        pk.vif = (unsigned *)g + 3;
        g[3] = 0xE;
        g[2] = ((unsigned long long)0x10000000 << 32) | 0x8000;
        pk.gif = (unsigned *)(g + 2);
        g[5] = 0x3F;
        g[4] = 0;
        g[7] = 6;
        g[6] = 0;
        g[9] = 0x14;
        g[8] = 1;
        g[11] = 1;
        ((unsigned *)g)[20] = color;
        ((unsigned *)g)[21] = 0;
        g[13] = 0x42;
        g[12] = ((unsigned long long)0x80 << 32) | 0xA1;
        g[14] = 0x156;
        g[15] = 0;
        g[16] = 0x3001D;
        g[17] = 0x47;
        pk.cur = (unsigned *)(g + 18);
        drawTexture(pk, t, x, y + 1, 0, 0, t->width, t->height);
        unsigned *e = pk.cur;
        unsigned long long tag = ((((e - (unsigned *)g) * 4) >> 3) - 2) >> 1 | 0x10000000;
        *(unsigned long long *)pk.gif |= (((e - pk.gif) * 4 >> 3) - 2) >> 1;
        *pk.vif |= ((e - pk.vif) * 4 - 4) >> 4;
        *g = tag;
        if (((tag >> 0x1C) & 7) == 1) {
            *g = (tag & 0x8FFFFFFF) | 0x60000000;
        } else {
            e[2] = 0;
            e[0] = 0x60000000;
            e += 4;
        }
        unsigned long long *list = glistp;
        glistp = (unsigned long long *)e;
        drawAddToList(list, a, t, 0, 0);
    }
}

extern char supersampleMode;
extern int engineFullFrameMode;
int engineGetField();

// Draft, 48/252 aligned, 0x64 bytes short (same FAKEMATCH caveat as above). Appends to the packet the GS registers of a textured quad:
// the texture's w x h at (x, y) with the texel rectangle (u0, v0)-(u1, v1). Full-frame (interlaced) mode draws it as
// two field-sized strips, supersampling moves it by a field's worth of lines, the plain mode is one sprite.
void drawTexture(Packet &pk, _texture *t, int x, int y, int u0, int v0, int u1, int v1)
{
    unsigned long long z = 0xA000ULL << 20;
    unsigned long long *c = (unsigned long long *)pk.cur;
    long long yy = y * 16 + 0x7200;
    if (engineFullFrameMode) {
        int h = t->height << 16;
        int x0 = (x << 5) + 0x5800;
        int half = ((h >> 17) * 16);
        int bit = yy & 0x10;
        int ua = u0 * 16 + 4;
        int ub = u1 * 16 + 4;
        unsigned long long p1 = x0 | (yy << 16) | z;
        unsigned long long p2 = (x0 + (t->width << 5)) | ((yy + (h >> 12)) << 16) | z;
        c[0] = bit ? 2 : 3;
        c[1] = 0x22;
        c[2] = ua | ((v0 * 8 + 4) << 16);
        c[3] = 3;
        c[5] = 5;
        c[4] = p1;
        pk.cur = (unsigned *)(c + 22);
        c[6] = ub | ((v1 * 8 + 4) << 16);
        c[7] = 3;
        c[9] = 5;
        c[8] = p2;
        c[11] = 0x22;
        c[10] = bit ? 3 : 2;
        c[12] = ua | ((half + v0 * 8) << 16);
        c[13] = 3;
        c[14] = p1;
        c[15] = 5;
        c[17] = 3;
        c[16] = ub | ((half + v1 * 8) << 16);
        c[19] = 5;
        c[18] = p2;
        c[21] = 0x22;
        c[20] = 0;
        return;
    }
    if (!supersampleMode) {
        long long sx = x * 16 + 0x6C00;
        c[0] = (u0 * 16 + 8) | ((v0 << 20) + 0x80000);
        c[1] = 3;
        pk.cur = (unsigned *)(c + 8);
        c[2] = sx | (yy << 16) | z;
        c[3] = 5;
        c[5] = 3;
        c[4] = (u1 * 16 + 8) | ((v1 << 20) + 0x80000);
        c[7] = 5;
        c[6] = (sx + t->width * 16) | ((yy + t->height * 16) << 16) | z;
        return;
    }
    int sx = (x << 5) + 0x5800;
    int dv;
    if (yy & 0x10) {
        long long next = yy + 0x10;
        yy = !(engineGetField() & 1) ? yy - 0x10 : next;
        dv = !(engineGetField() & 1) ? -4 : (t->height >> 1) * 16;
    } else if (!(engineGetField() & 1)) {
        dv = (t->height >> 1) * 16 - 4;
    } else {
        dv = 0;
    }
    c[0] = (u0 * 16 + 4) | (((v0 * 8) + dv + 4) << 16);
    c[1] = 3;
    pk.cur = (unsigned *)(c + 8);
    c[2] = sx | (yy << 16) | z;
    c[3] = 5;
    c[5] = 3;
    c[4] = (u1 * 16 + 4) | (((v1 * 8) + dv + 4) << 16);
    c[7] = 5;
    c[6] = (sx + (t->width << 5)) | ((yy + t->height * 16) << 16) | z;
}

// Draft, 25/150 aligned, 0x7C bytes short (same FAKEMATCH caveat as above). Queues a filled rectangle from (x0, y0) to (x1, y1) in the
// colour word `color` (positions in 1/16 pixels; doubled in x with supersampling) as a GS packet.
void rectangleDraw(int x0, int y0, int x1, int y1, int a, unsigned int color)
{
    if (GLISTSIZE - (glistp - gstart) >= 3000) {
        unsigned long long *g = glistp;
        g[2] = ((unsigned long long)0x10000000 << 32) | 0x8000;
        g[3] = 0xE;
        ((unsigned *)g)[2] = 0x11000000;
        g[5] = 1;
        ((unsigned *)g)[3] = 0x50000007;
        g[7] = 0x42;
        g[6] = 0x44;
        ((unsigned *)g)[8] = color;
        g[8] = 0x46;
        g[9] = 0;
        ((unsigned *)g)[9] = 0;
        g[11] = 0x47;
        g[10] = 0x31001;
        long long px, py, qx, qy;
        if (supersampleMode) {
            px = (x0 << 5) + 0x5800;
            py = y0 * 16 + 0x7200;
            qx = (x1 << 5) + 0x5800;
        } else {
            px = x0 * 16 + 0x6C00;
            py = y0 * 16 + 0x7200;
            qx = x1 * 16 + 0x6C00;
        }
        qy = y1 * 16 + 0x7200;
        unsigned long long z = 0xA000ULL << 20;
        g[12] = px | (py << 16) | z;
        g[13] = 5;
        g[14] = qx | (qy << 16) | z;
        g[15] = 5;
        unsigned long long *end = g + 16;
        unsigned long long tag = ((((end - g) * 8) >> 3) - 2) >> 1 | 0x10000000;
        g[2] |= (((end - (g + 2)) * 8 >> 3) - 2) >> 1;
        *g = tag;
        unsigned long long *next = end;
        if (((tag >> 0x1C) & 7) == 1) {
            *g = (tag & 0x8FFFFFFF) | 0x60000000;
        } else {
            *end = 0x60000000;
            end[1] = 0;
            next = g + 18;
        }
        unsigned long long *list = glistp;
        glistp = next;
        drawAddToList(list, a, 0, 0, 0);
    }
}
#endif

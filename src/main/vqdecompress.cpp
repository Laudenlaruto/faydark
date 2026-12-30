// vqDecompress (unit main/textureDrawBorder): the texture codec, run by the decompression thread.
#ifdef NONMATCHING
#define PACKET_BUILDER
#include "light.h"          // Packet
#include "texture.h"

extern _worldHeader *world;
extern unsigned char texturePageSegLoc[17][128];
extern UncompEntry uncompMap[0x500];
extern int uncompSpin;
extern char *uncompCache;
extern int drawFrameNm;
extern _texture *volatile texDecodeStarted;
extern char texturesAreDecompressing;
extern char textureUncompBufferLocked;
extern char clearing;
extern int engineFullFrameMode;
extern unsigned short *curVqPalette;
extern unsigned char huffmanTemp[];         // the 2x2 blocks: four palette numbers each
extern unsigned char unscrambleTable[256];
extern int gsubtracts[32];
extern int gbits[64];
extern "C" int SleepThread();
extern "C" void *memset(void *, int, unsigned);
void processHuffman(unsigned int *p);
void putBlock(_texture *t, Packet *p, struct uncompMap ***prevLink, int **prevTag, int last);

union Rgba {
    unsigned all;
    unsigned char part[4];
};

// Bits read from the top of a 64-bit word that is filled byte by byte.
struct BitReader {
    unsigned long bits;             // 0x00
    int count;                      // 0x08
    unsigned char *p;               // 0x0C

    BitReader() {}
    BitReader(unsigned char *start) { bits = 0; count = 0; p = start; }
    int get(const int n)
    {
        if (n == 0)
            return 0;
        while (count < n) {
            bits |= (unsigned long)*p++ << (56 - count);
            count += 8;
        }
        int v = (int)(bits >> (64 - n));
        count -= n;
        bits <<= n;
        return v;
    }
    void unget(unsigned v, int n)
    {
        if (n) {
            bits = (bits >> n) | ((unsigned long)v << (64 - n));
            count += n;
        }
    }
};

// How many bits the Huffman code at the top of `v` has more than the shortest one: the first of the eight groups of four codes with a smaller
// one ends the search.
static inline int codeLength(unsigned v)
{
    int *codes = gbits;
    int n = 0;
    asm volatile("pextlw %1,%1,%1
	.set noreorder
	lq $7,0(%2)
	pextlw %1,%1,%1
	addi %2,%2,16
0:	pcgtw $8,$7,%1
	ppach $8,$0,$8
	ppacb $8,$0,$8
	lq $7,0(%2)
	dsrl $8,$8,1
	plzcw $8,$8
	addi %2,%2,16
	addiu $8,$8,1
	srl $8,$8,3
	add %0,%0,$8
	addi $8,$8,-4
	bgez $8,0b
	nop
	.set reorder" : "=r" (n), "=r" (v), "=r" (codes) : "0" (n), "1" (v), "2" (codes) : "$7", "$8");
    return n;
}
// The next symbol of a stream packed with the tables processHuffman has made.
static inline int getSymbol(BitReader &b)
{
    int top = b.get(32);
    int left = gsubtracts[0] - codeLength((unsigned)top >> 2);
    unsigned low = top & ~(-1 << left);
    int symbol = ((unsigned)top >> left) - gsubtracts[left];
    b.unget(low, left);
    return symbol;
}

// The frame has used up its time (H-blank counter of the engine), unless somebody waits for the buffer.
static inline int outOfTime()
{
    if (textureUncompBufferLocked)
        return 0;
    if (clearing)
        return 0;
    unsigned limit = 18780;
    if (!engineFullFrameMode)
        limit /= 2;
    return *(volatile unsigned *)0x10000000 > limit;
}
static inline void waitForTime()
{
    while (outOfTime())
        SleepThread();
}

static inline int minInt(int a, int b) { return a < b ? a : b; }

// A GIF tag for `size` quadwords of image data.
static inline void openImage(Packet &p, int size)
{
    ((unsigned long *)p.cur)[0] = size | (1UL << 15) | (2UL << 58);
    ((unsigned long *)p.cur)[1] = 0;
    p.cur += 4;
}

// Draft, complete: 630 of 1169 aligned (581 before), 18 instructions short. Open: the loops that use getSymbol, and the order in the first GS packet. Retail
// counts the loop over j up (slti v0,s1,4 at 0x171890), and has -1 and 64 inside both loops but the high half of &gsubtracts outside: GCC's loop pass does that
// when the loop has more than about 114 instructions, so getSymbol was longer before the later passes shortened it (or held a call that went away);
// ours has 84 in the loop over px. `li t5,0` (0x1717e8) next to a compiler that writes `move` for a zero may be a line of assembly of its own. Retail has the MMI code of codeLength at 0x1717e0..0x171834 and 0x172254..0x1722a4 (pcgtw, ppach, ppacb, plzcw): inline assembly.
// Unpacks a texture into the decompression ring as a chain of GS packets (putBlock sends each part): its palette, then every rectangle of 16x16
// blocks its block table lists. A block is either stored in the texture itself or in the texture page (24 bits: byte and bit offset); the picture
// is built from 2x2 blocks, whose numbers are Huffman packed. Returns 0 when no room was found in the ring.
int vqDecompress(_texture *t, int page)
{
    _texture *first = t;
    while (first->tableAt)
        first--;
    Packet pk((void *)0x70000000);
    texDecodeStarted = t;
    int spin = uncompSpin;
    int tries = 0;
    for (int i = 64; i > 0; i--) {
        while (uncompMap[spin].owner && uncompMap[spin].owner->drawFrame > drawFrameNm - 3) {
            spin++;
            if (spin >= 0x500)
                spin = 0;
            if (tries++ >= 0x4FF) {
                texDecodeStarted = 0;
                return 0;
            }
        }
        _texture *old = uncompMap[spin].owner;
        if (old) {
            UncompEntry *e = &uncompMap[(old->data - uncompCache) >> 12];
            old->data = 0;
            while (e) {
                e->owner = 0;
                e = e->next;
            }
        }
        spin++;
        if (spin >= 0x500)
            spin = 0;
        if (tries++ >= 0x4FF) {
            texDecodeStarted = 0;
            return 0;
        }
    }
    texturesAreDecompressing = 1;
    int data;
    int *prevTag = &data;
    unsigned *src = *(unsigned **)t->tableAt;
    curVqPalette = (unsigned short *)src;
    pk.openGif(0, 1);
    pk.setReg(80, 0x1000000000000);
    pk.setReg(81, 0);
    pk.setReg(82, 0x1000000010);
    pk.setReg(83, 0);
    struct uncompMap **prevLink = 0;
    pk.closeGif();
    openImage(pk, 64);
    int colors = ((unsigned short *)src)[0];
    int blocks = ((unsigned short *)src)[1];
    src++;
    int n = 0;
    unsigned *to = pk.cur;
    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++)
            to[(x & 7) + ((y >> 1) << 5) + (((y & 1) << 3) + ((x >> 3) << 4))] = src[n++];
    }
    pk.cur += 256;
    src += colors;
    waitForTime();
    unsigned *tables = src;
    unsigned *symbols = src;                // the second table: behind the first one's end, a pair with -1
    symbols++;
    while (symbols[1] != -1)
        symbols += 2;
    symbols += 2;
    src = symbols;
    src++;
    while (src[1] != -1)
        src += 2;
    src += 2;
    processHuffman(tables);
    BitReader codes((unsigned char *)src);
    if (*tables == 0) {
        memset(huffmanTemp, 0, blocks * 4);
    } else {
        for (int i = 0; i < blocks; i++) {
            waitForTime();
            for (int j = 0; j < 4; j++)
                huffmanTemp[i * 4 + j] = getSymbol(codes);
        }
    }
    processHuffman(symbols);
    pk.openGif(0, 1);
    pk.setReg(80, (long)((t->width + 127) >> 7) << 48);
    pk.closeGif();
    waitForTime();
    int columns = (t->width + 15) / 16;
    int rows = (t->height + 15) / 16;
    int xBits = 1;
    while (columns >= 1 << xBits)
        xBits++;
    int yBits = 1;
    while (rows >= 1 << yBits)
        yBits++;
    BitReader in((unsigned char *)t->tableAt + 4);
    while (1) {
        int x0 = in.get(xBits);
        int y0 = in.get(yBits);
        int x1 = in.get(xBits);
        int y1 = in.get(yBits);
        if (x1 < x0)
            break;
        int w = x1 - x0;
        int h = y1 - y0;
        int stride = w * 8;
        pk.openGif(0, 1);
        pk.setReg(82, (long)(w * 8) | ((long)(h * 8) << 32));
        pk.setReg(81, ((long)(x0 * 8) << 32) | ((long)(y0 * 8) << 48));
        pk.setReg(83, 0);
        pk.closeGif();
        openImage(pk, w * h * 16);
        for (int y = y0; y < y1; y++) {
            waitForTime();
            unsigned char *out = (unsigned char *)pk.cur;
            pk.cur = (unsigned *)(out + w * 256);
            int i = 0;
            for (int x = x0; x < x1; x++) {
                int endX = minInt(x * 16 + 16, t->width);
                int endY = minInt(y * 16 + 16, t->height);
                int row = 0;
                BitReader *b;
                BitReader far;
                unsigned char block[256];
                if (in.get(1)) {
                    int at = in.get(24);
                    int bit = at & 7;
                    at >>= 3;
                    int slot = texturePageTable[page];
                    unsigned char *p;
                    if (slot < 9)
                        p = (unsigned char *)world->segmentCache + (texturePageSegLoc[slot][at >> 17] << 17) + (at & 0x1FFFF);
                    else
                        p = (unsigned char *)texturePageLoc[slot] + at;
                    far = BitReader(p);
                    far.get(bit);
                    far.get(1);
                    b = &far;
                } else
                    b = &in;
                if (*symbols == 0) {
                    for (int py = y * 16; py < endY; py += 2) {
                        int a = row * 32;
                        int c = a + 16;
                        row++;
                        for (int px = x * 16; px < endX; px += 2) {
                            block[a++] = huffmanTemp[0];
                            block[a++] = huffmanTemp[1];
                            block[c++] = huffmanTemp[2];
                            block[c++] = huffmanTemp[3];
                        }
                    }
                } else {
                    for (int py = y * 16; py < endY; py += 2) {
                        int a = row * 32;
                        int c = a + 16;
                        row++;
                        for (int px = x * 16; px < endX; px += 2) {
                            unsigned char *four = &huffmanTemp[getSymbol(*b) * 4];
                            block[a++] = four[0];
                            block[a++] = four[1];
                            block[c++] = four[2];
                            block[c++] = four[3];
                        }
                    }
                }
                int k = 0;
                for (int r = 0; r < 8; r++) {
                    int o = i * 8 + r * stride;
                    for (int m = 0; m < 8; m++) {
                        unsigned char *d = (unsigned char *)&((unsigned *)out)[o];
                        d[0] = block[unscrambleTable[k++]];
                        d[1] = block[unscrambleTable[k++]];
                        d[2] = block[unscrambleTable[k++]];
                        d[3] = block[unscrambleTable[k++]];
                        o++;
                    }
                }
                i++;
            }
            while ((int)pk.cur - 0x70000000 > 0x1000)
                putBlock(t, &pk, &prevLink, &prevTag, 0);
        }
    }
    putBlock(t, &pk, &prevLink, &prevTag, 1);
    while ((int)pk.cur - 0x70000000 > 0)
        putBlock(t, &pk, &prevLink, &prevTag, 1);
    t->data = (char *)data;
    *prevLink = 0;
    texDecodeStarted = 0;
    return 1;
}
#endif

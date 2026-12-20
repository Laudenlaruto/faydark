// Unit main/drawAddToList: the draw record lists (two buffers of 2048 records, eight list heads each).
#include "texture.h"

struct _drawRecord {
    unsigned int tag;               // 0x00: the caller's sort key (28 bits)
    int flags;                      // 0x04: bit 0 = draw first, bit 1 = another record follows that belongs with this one
    _texture *texture;              // 0x08
    _drawRecord *next;              // 0x0C
};

extern int writeBuffer;             // which of the two record buffers is being filled
extern int nmDrawUsed;
extern int drawFrameNm;
extern int textureMaxBlockSize;
extern _drawRecord drawRecords[2 * 2048];
extern _drawRecord *drawHead[2][8];

// Takes the next record of the current buffer and links it into list `slot`:
// after `after` when given (the two stay together), else behind the texture's previous record for this list unless
// bit 0 of `flags` is set, else at the head. Returns the record, or 0 when the buffer is full.
_drawRecord *drawAddToList(void *tag, int slot, _texture *tex, _drawRecord *after, int flags)
{
    if (nmDrawUsed >= 2048)
        return 0;
    _drawRecord *rec = &drawRecords[(writeBuffer << 11) + nmDrawUsed++];
    if (tex && tex->blockSize >= textureMaxBlockSize)
        tex = 0;
    rec->flags = flags;
    rec->texture = tex;
    rec->tag = (unsigned int)tag & 0x0FFFFFFF;
    _drawRecord *prev;
    if (tex) {
        if (tex->drawFrame == drawFrameNm) {
            prev = tex->drawn[slot];
        } else {
            prev = 0;
            for (int i = 7; i >= 0; i--)
                tex->drawn[i] = 0;
            tex->drawFrame = drawFrameNm;
        }
        tex->drawn[slot] = rec;
    } else {
        prev = 0;
    }
    if (after) {
        if (after->flags & 2)
            rec->flags |= 2;
        else
            after->flags |= 2;
        rec->next = after->next;
        after->next = rec;
        return rec;
    }
    if (prev && ((flags ^ 1) & 1)) {
        while (prev->flags & 2)
            prev = prev->next;
        rec->next = prev->next;
        prev->next = rec;
        return rec;
    }
    _drawRecord *head = drawHead[writeBuffer][slot];
    rec->next = head->next;
    head->next = rec;
    return rec;
}

extern "C" int DIntr();
extern "C" int EIntr();
int reloadDMA(int arg);
int gsIntHandler(int cause);

struct sceDmaChan {
    unsigned int chcr;              // 0x00: channel control (bit 6 = TTE, tag transfer enable)
};
extern "C" sceDmaChan *sceDmaGetChan(int ch);
extern "C" void FlushCache(int mode);
extern "C" int AddDmacHandler(int ch, int (*handler)(int), int next);
extern "C" int EnableDmac(int ch);
extern "C" int AddIntcHandler(int cause, int (*handler)(int), int next);
extern "C" int EnableIntc(int cause);

extern sceDmaChan *dmaVif0_004868D8;
extern sceDmaChan *dmaVif1_004868DC;
extern sceDmaChan *dmaGif_004868D4;
extern int vif0HID;
extern int vif1HID;
extern int gifHID;

#ifdef NONMATCHING
// FAKEMATCH: matches byte-for-byte with the SDK's inline ExitHandler() (`sync; ei`) written as one asm statement
// (a separate asm per instruction schedules `li v0,1` after the reload of ra), but instruction asm has no C++ spelling.
// The GS interrupt handler: lets reloadDMA(-2) continue the transfer, then leaves the handler.
int gsIntHandler(int cause)
{
    reloadDMA(-2);
    asm("sync\n\tei");
    return 1;
}
#endif

#ifdef NONMATCHING
// 116/146 aligned, same size: what is left is register numbering and where the constants are loaded (retail loads the
// a3/t0/a1/a2/t1 constants before the packet stores in a different order). The cursor struct is reached through a
// pointer, which keeps retail's stores to it (`d->cur = start` first, `d->cur += 10`, then the byte-padded end).
// Builds the end-of-frame packet in endTagVU1 (a DMA tag, a VIF DIRECT
// with one GIF A+D FINISH write, padded to a quadword), hooks up the three DMA channels, resets the record lists to the
// second buffer, creates the end-of-draw semaphore and installs reloadDMA/gsIntHandler like drawRestoreInterrupts.
struct DmaCursor {
    unsigned int *cur;              // 0x00
    unsigned int *base;             // 0x04
};

struct SemaParam {
    int count;                      // 0x00
    int max;                        // 0x04: 100000
    int initCount;                  // 0x08
    char pad[0x18 - 0x0C];
};

extern unsigned long long endTagVU1[16];
extern int endDrawSemaphore;
extern "C" void *memset(void *p, int c, unsigned int n);
extern "C" int CreateSema(SemaParam *p);

void drawInit()
{
    SemaParam sema;
    DmaCursor dma;
    DmaCursor *d = &dma;
    d->cur = (unsigned int *)endTagVU1;
    d->base = d->cur;
    unsigned int *p = d->cur + 2;
    p[0] = 0x11000000;
    p[1] = 0x50000002;
    p[2] = 0x8001;
    p[3] = 0x10000000;
    p[4] = 0xE;
    p[7] = 2;
    p[8] = 0x61;
    p[5] = 0;
    p[6] = 0;
    p[9] = 0;
    d->cur = p + 10;
    char *q = (char *)p + 40;
    while (((unsigned int)q & 0xF) != 0)
        *q++ = 0;
    d->cur = (unsigned int *)q;
    *(unsigned long long *)d->base = (((unsigned long long *)d->cur - (unsigned long long *)d->base) - 2 >> 1) | 0x10000000;
    dmaVif0_004868D8 = sceDmaGetChan(0);
    dmaVif0_004868D8->chcr |= 0x40;
    FlushCache(0);
    dmaVif1_004868DC = sceDmaGetChan(1);
    dmaVif1_004868DC->chcr |= 0x40;
    FlushCache(0);
    dmaGif_004868D4 = sceDmaGetChan(2);
    dmaGif_004868D4->chcr &= ~0x40;
    FlushCache(0);
    writeBuffer = 1;
    nmDrawUsed = 0;
    for (int i = 0; i < 8; i++) {
        _drawRecord *r = &drawRecords[(writeBuffer << 11) + nmDrawUsed++];
        r->next = 0;
        drawHead[writeBuffer][i] = r;
    }
    memset(&sema, 0, 0x18);
    sema.max = 100000;
    sema.initCount = 0;
    endDrawSemaphore = CreateSema(&sema);
    vif0HID = AddDmacHandler(0, reloadDMA, 0);
    EnableDmac(0);
    vif1HID = AddDmacHandler(1, reloadDMA, 0);
    EnableDmac(1);
    gifHID = AddDmacHandler(2, reloadDMA, 0);
    EnableDmac(2);
    AddIntcHandler(0, gsIntHandler, 0);
    EnableIntc(0);
    *(volatile unsigned long long *)0x12001010 = 0x7D00;
    *(volatile unsigned int *)0x10003010 = 4;
}
#endif

// Hooks the VIF0/VIF1/GIF DMA channels to reloadDMA (VIF with tag transfer on, GIF off) and the GS interrupt to
// gsIntHandler, then unmasks the GS and starts the GIF.
void drawRestoreInterrupts()
{
    dmaVif0_004868D8 = sceDmaGetChan(0);
    dmaVif0_004868D8->chcr |= 0x40;
    FlushCache(0);
    dmaVif1_004868DC = sceDmaGetChan(1);
    dmaVif1_004868DC->chcr |= 0x40;
    FlushCache(0);
    dmaGif_004868D4 = sceDmaGetChan(2);
    dmaGif_004868D4->chcr &= ~0x40;
    FlushCache(0);
    vif0HID = AddDmacHandler(0, reloadDMA, 0);
    EnableDmac(0);
    vif1HID = AddDmacHandler(1, reloadDMA, 0);
    EnableDmac(1);
    gifHID = AddDmacHandler(2, reloadDMA, 0);
    EnableDmac(2);
    AddIntcHandler(0, gsIntHandler, 0);
    EnableIntc(0);
    *(volatile unsigned long long *)0x12001010 = 0x7D00;     // hardware registers (GS IMR, GIF CTRL): volatile by nature
    *(volatile unsigned int *)0x10003010 = 4;
}

// The loops take each record from nmDrawUsed++ (the counter stays in a register and is stored after the loop, which
// is how retail's address arithmetic comes out); the record's link is cleared before the head is set.
// Points the eight list heads of the current buffer at their first record and empties the lists.
void drawListClear()
{
    int buf = writeBuffer;
    nmDrawUsed = 0;
    for (int i = 0; i < 8; i++) {
        _drawRecord *r = &drawRecords[(buf << 11) + nmDrawUsed++];
        r->next = 0;
        drawHead[buf][i] = r;
    }
}

// Switches to the other record buffer, clears its lists and starts the DMA with interrupts off.
void drawStart()
{
    writeBuffer ^= 1;
    nmDrawUsed = 0;
    int buf = writeBuffer;
    for (int i = 0; i < 8; i++) {
        _drawRecord *r = &drawRecords[(buf << 11) + nmDrawUsed++];
        r->next = 0;
        drawHead[buf][i] = r;
    }
    DIntr();
    reloadDMA(-1);
    EIntr();
}

extern "C" int WaitSema(int sema);
extern "C" int RemoveDmacHandler(int ch, int id);
extern "C" int DisableDmac(int ch);
extern "C" int RemoveIntcHandler(int cause, int id);
extern "C" int DisableIntc(int cause);
extern int endDrawSemaphore;
extern int gsHID;

// Waits until the GS has finished the last frame's packet (the end-of-draw semaphore is signalled by reloadDMA).
void drawWaitFinished() { WaitSema(endDrawSemaphore); }

void drawDumpLog() {}

// Unhooks the three DMA channels and the GS interrupt again.
void drawRemoveInterrupts()
{
    RemoveDmacHandler(0, vif0HID);
    DisableDmac(0);
    RemoveDmacHandler(1, vif1HID);
    DisableDmac(1);
    RemoveDmacHandler(2, gifHID);
    DisableDmac(2);
    RemoveIntcHandler(0, gsHID);
    DisableIntc(0);
}

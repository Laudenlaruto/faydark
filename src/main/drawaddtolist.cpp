// Unit main/drawAddToList: the draw record lists (two buffers of 2048 records, eight list heads each).
struct _drawRecord {
    char pad00[0xC];
    _drawRecord *next;              // 0x0C
};

extern int writeBuffer;             // which of the two record buffers is being filled
extern int nmDrawUsed;
extern _drawRecord drawRecords[2 * 2048];
extern _drawRecord *drawHead[2][8];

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
    *(volatile unsigned long long *)0x12001010 = 0x7D00;
    *(volatile unsigned int *)0x10003010 = 4;
}

#ifdef NONMATCHING
// drawListClear 5/23 and drawStart 17/34 aligned. The two loops are the same: retail keeps the counter i in a register
// (it is stored in nmDrawUsed afterwards) and computes each record address from it ((writeBuffer << 11) + i, shifted
// by 4) with a separate count-down register for the loop test, while only the drawHead pointer is incremented. Ours
// reduces both addresses to pointer increments and stores the constant 8 after the loop. Index, pointer and while
// forms of the loop all compile to our version.
// Points the eight list heads of the current buffer at their first record and empties the lists.
static inline void initLists(int buf)
{
    int i;
    for (i = 0; i < 8; i++) {
        _drawRecord *r = &drawRecords[(buf << 11) + i];
        drawHead[buf][i] = r;
        r->next = 0;
    }
    nmDrawUsed = i;
}

void drawListClear()
{
    nmDrawUsed = 0;
    initLists(writeBuffer);
}

// Switches to the other record buffer, clears its lists and starts the DMA with interrupts off.
void drawStart()
{
    writeBuffer ^= 1;
    nmDrawUsed = 0;
    int i;
    for (i = 0; i < 8; i++) {
        _drawRecord *r = &drawRecords[(writeBuffer << 11) + i];
        drawHead[writeBuffer][i] = r;
        r->next = 0;
    }
    DIntr();
    nmDrawUsed = i;
    reloadDMA(-1);
    EIntr();
}
#endif

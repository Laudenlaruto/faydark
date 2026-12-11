// MC_NetPack (unit main/convertPointersToIndicies): packs the RAM slot's level entities into the network game buffer.
struct Camera {
    int GetSaveFootPrint(void);
};

struct NetRec {
    char name[0x14];
    int size;
};

extern char ramSlot[];
extern char D_00839AD8[];
extern Camera *gameCam;
int jumpGateSaveFootPrint(void);
short getPackChecksum(void);
extern "C" void *memcpy(void *dst, const void *src, unsigned int n);

#ifdef NONMATCHING
// NONMATCHING: 59/115 aligned. Retail pads its short bnel loops (the alignment loops, the player pointer loop, which survives
// empty) with three nops before the branch, which this compiler does not emit for the same loops; the 0x18 record copy is a
// struct copy there (ldl/ldr/sdl/sdr x3) and the record count is a counting loop that stops at 0x1A.
int MC_NetPack(void)
{
    char *dst;
    char *src;
    char *base = ramSlot;
    NetRec *rec;
    int i, j, n, total;

    *(short *)(base + 0x6E) = getPackChecksum();
    dst = base + 0x70;
    dst = dst + gameCam->GetSaveFootPrint();
    dst = dst + jumpGateSaveFootPrint();
    dst += 0x6DC6;
    for (i = 2; i >= 0; i--)
        ;
    src = dst + 0x1193A;
    while ((src - base) & 3)
        src++;
    while ((dst - base) & 3)
        dst++;
    for (;;) {
        for (j = 0; j < 0x24; j++)
            dst[j] = src[j];
        dst += 0x24;
        if (*src == 0)
            break;
        src += 0x24;
    }
    while ((dst - base) & 3)
        dst++;
    rec = (NetRec *)(base + 0x1B610);
    n = 0;
    total = 0;
    if (rec->name[0] != 0) {
        NetRec *q = rec;
        n++;
        while (n < 0x1A && (++q)->name[0] != 0)
            n++;
    }
    *(int *)dst = n;
    dst += 4;
    if (rec->name[0] != 0) {
        do {
            *(NetRec *)dst = *rec;
            dst += sizeof(NetRec);
            total += rec->size;
            rec++;
        } while (rec->name[0] != 0);
    }
    while ((dst - base) & 3)
        dst++;
    memcpy(dst, D_00839AD8, total);
    dst += total;
    return dst - base;
}
#endif

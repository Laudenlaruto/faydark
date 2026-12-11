// MC_NetUnPack (unit main/convertPointersToIndicies): unpacks the network game buffer back into the RAM slot's level entities.
struct Camera {
    int GetSaveFootPrint(void);
};

struct NetRec {
    char name[0x14];
    int size;
};

struct NetEnt {
    char b[0x24];
};

extern char ramSlot[];
extern char D_00839850[];
extern char D_00839AD8[];
extern Camera *gameCam;
int jumpGateSaveFootPrint(void);
extern "C" void *memset(void *dst, int c, unsigned int n);

#ifdef NONMATCHING
// NONMATCHING draft, 41/208 aligned (0x378 vs 0x354; frame 0x8f40 vs 0x8f60): mirrors MC_NetPack. Retail pads its short alignment loops with three nops (known
// blocker) and copies the 0x18 records and the 0x24 entries as struct copies (ldl/ldr/sdl/sdr).
void MC_NetUnPack(void)
{
    char *base = ramSlot;
    char *a, *b, *s;
    NetEnt ents[1000];
    NetRec recs[0x1A];
    int i, n, total = 0;

    a = base + 0x70;
    a = a + gameCam->GetSaveFootPrint();
    a = a + jumpGateSaveFootPrint();
    a += 0x6DC6;
    b = a;
    for (i = 2; i >= 0; i--)
        b += 0x5DBE;
    while ((b - base) & 3)
        b++;
    while ((a - base) & 3)
        a++;
    s = a;
    NetEnt *e = ents;
    for (;;) {
        *e = *(NetEnt *)s;
        s += sizeof(NetEnt);
        if (*(char *)e == 0)
            break;
        e++;
    }
    while ((long)s & 3)
        s++;
    n = *(int *)s;
    s += 4;
    for (i = 0; i < n; i++) {
        recs[i] = ((NetRec *)s)[i];
        total += recs[i].size;
    }
    s += n * sizeof(NetRec);
    while ((long)s & 3)
        s++;
    for (i = total - 1; i >= 0; i--)
        D_00839AD8[i] = s[i];
    memset(D_00839850, 0, 0x288);
    for (i = 0; i < n; i++)
        ((NetRec *)D_00839850)[i] = recs[i];
    e = ents;
    s = b;
    do {
        *(NetEnt *)s = *e;
        s += sizeof(NetEnt);
    } while ((e++)->b[0] != 0);
}
#endif

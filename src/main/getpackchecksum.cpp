// getPackChecksum (unit main/convertPointersToIndicies): checksum of the RAM slot's saved game, its entity records and the level
// entity data.
struct Camera {
    int GetSaveFootPrint(void);
};

struct PackRec {
    char name[0x14];
    int size;
};

extern char ramSlot[];
extern char D_0081E2B0[];
extern PackRec D_00839850[];
extern Camera *gameCam;
int jumpGateSaveFootPrint(void);
extern "C" unsigned int strlen(const char *s);

#ifdef NONMATCHING
// NONMATCHING: 38/144 aligned (0x268 vs 0x210). Retail keeps the three-pass 0x5DBE advance as a counted loop (padded with nops,
// as in MC_NetPack) and carries two strength-reduced record offsets (24*k and 2*k) across the strlen call, spilled with sq/lq;
// the string loop runs strlen in its condition. Not reproduced here.
short getPackChecksum(void)
{
    short sum = 0;
    int n, i, k, len, total;
    char *p;
    char *q;

    n = gameCam->GetSaveFootPrint();
    n = n + jumpGateSaveFootPrint() + 0x6DC6;
    for (i = 0; i < n; i++)
        sum = sum + (D_0081E2B0[i] - i);
    for (i = 2; i >= 0; i--)
        n += 0x5DBE;
    p = D_0081E2B0 + n;
    while ((p - ramSlot) & 3)
        p++;
    q = p;
    n = 0x24;
    while (*q != 0) {
        q += 0x24;
        n += 0x24;
    }
    for (i = 0; i < n; i++)
        sum = sum + (p[i] - i);
    total = 0;
    PackRec *r = D_00839850;
    if (r->name[0] != 0) {
        for (k = 0; k < 0x1A && r->name[0] != 0; k++, r++) {
            for (i = 0; i < (int)strlen(r->name); i++)
                sum = sum + i * r->name[i];
            sum = sum - (unsigned short)r->size;
            total += r->size;
        }
    }
    for (i = 0; i < total; i++)
        sum = sum + ramSlot[0x1B898 + i] * i;
    return sum;
}
#endif

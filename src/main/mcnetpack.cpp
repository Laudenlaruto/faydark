// MC_NetPack (unit main/convertPointersToIndicies): packs the RAM slot's level entities into the network game buffer.
struct Camera {
    int GetSaveFootPrint(void);
};

inline void MC_ByteCopy(void *d, void *s, int n)
{
    for (int i = 0; i < n; i++)
        ((char *)d)[i] = ((char *)s)[i];
}

struct PackRec {
    char name[0x14];
    int size;
};
struct SaveTail {               // the end of a save: which levels it holds, then their data
    PackRec rec[26];
    char data[4];
};
struct GameState {              // a script variable
    char name[0x20];
    int value;
};

extern char ramSlot[];
extern char D_00839AD8[];
extern Camera *gameCam;
int jumpGateSaveFootPrint(void);
short getPackChecksum(void);
extern "C" void *memcpy(void *dst, const void *src, unsigned int n);

int MC_NetPack(void)
{
    char *base = ramSlot;
    *(short *)(base + 0x6E) = getPackChecksum();
    char *dst = base + 0x70;
    dst = gameCam->GetSaveFootPrint() + dst;
    dst += jumpGateSaveFootPrint();
    dst += 0x1008;
    dst += 0x5DBE;
    char *src = dst;
    for (int i = 0; i < 3; i++) {
        src += 0xE;
        src += 0x5DB0;
    }
    while ((src - ramSlot) & 3)
        src++;
    while ((dst - ramSlot) & 3)
        dst++;
    GameState *s = (GameState *)src;
    for (;;) {
        MC_ByteCopy(dst, s, sizeof(GameState));
        dst += sizeof(GameState);
        if (!s->name[0])
            break;
        s++;
    }
    while ((dst - ramSlot) & 3)
        dst++;
    SaveTail *t = (SaveTail *)&ramSlot[0x1B610];
    int total = 0;
    int n;
    for (n = 0; n < 26 && t->rec[n].name[0]; n++)
        ;
    *(int *)dst = n;
    dst += 4;
    for (int i = 0; t->rec[i].name[0]; i++) {
        *(PackRec *)dst = t->rec[i];
        dst += sizeof(PackRec);
        total += t->rec[i].size;
    }
    while ((dst - ramSlot) & 3)
        dst++;
    memcpy(dst, D_00839AD8, total);
    dst += total;
    return dst - ramSlot;
}

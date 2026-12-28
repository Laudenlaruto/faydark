// MC_NetUnPack (unit main/convertPointersToIndicies): unpacks the network game buffer back into the RAM slot's level entities.
struct Camera {
    int GetSaveFootPrint(void);
};

// From the end, for copies whose areas may overlap.
inline void MC_ByteCopyBack(void *d, void *s, int n)
{
    for (int i = n - 1; i >= 0; i--)
        ((char *)d)[i] = ((char *)s)[i];
}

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
    char value[4];
};

extern char ramSlot[];
extern char D_00839850[];
extern char D_00839AD8[];
extern Camera *gameCam;
int jumpGateSaveFootPrint(void);
extern "C" void *memset(void *dst, int c, unsigned int n);

void MC_NetUnPack(void)
{
    PackRec recs[27];
    GameState states[1000];
    char *src = ramSlot + 0x70;
    src = gameCam->GetSaveFootPrint() + src;
    src += jumpGateSaveFootPrint();
    src += 0x1008;
    src += 0x5DBE;
    char *dst = src;
    for (int i = 0; i < 3; i++) {
        dst += 0xE;
        dst += 0x5DB0;
    }
    while ((dst - ramSlot) & 3)
        dst++;
    while ((src - ramSlot) & 3)
        src++;
    GameState *s = states;
    GameState *in = (GameState *)src;
    for (;;) {
        MC_ByteCopy(s, in, sizeof(GameState));
        src += sizeof(GameState);
        if (!in->name[0])
            break;
        in++;
        s++;
    }
    while ((int)src & 3)
        src++;
    src += 4;
    int n = *(int *)(src - 4);
    int total = 0;
    for (int i = 0; i < n; i++) {
        recs[i] = ((PackRec *)src)[i];
        total += recs[i].size;
    }
    src += n * sizeof(PackRec);
    while ((int)src & 3)
        src++;
    MC_ByteCopyBack(D_00839AD8, src, total);
    PackRec *rec = (PackRec *)D_00839850;
    memset(rec, 0, 0x288);
    for (int i = 0; i < n; i++)
        rec[i] = recs[i];
    for (int i = 0;; i++) {
        *(GameState *)dst = states[i];
        if (!states[i].name[0])
            break;
        dst += sizeof(GameState);
    }
}

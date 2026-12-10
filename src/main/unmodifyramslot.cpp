// unModifyRamSlotForNetSave (unit main/convertPointersToIndicies), on its own: puts the network game's player 0 slot, player
// count, and the four start bytes/positions back into the RAM slot.
struct Point3U {
    float x, y, z;
} __attribute__((packed));
struct Point3 {
    float x, y, z;
};
class Camera {
public:
    int GetSaveFootPrint();
};
extern Camera *gameCam;
extern char ramSlot[];
extern char tempPlayerStruct[];
extern Point3 originalPos[];
extern signed char netStartBytes[8];
extern int nmPlayers;
int jumpGateSaveFootPrint(void);

inline void MC_ByteCopy(void *d, void *s, int n)
{
    for (int i = 0; i < n; i++)
        ((char *)d)[i] = ((char *)s)[i];
}

inline char *MC_GetRamPlayerPtr0(void)
{
    char *p = ramSlot + 0x70;
    p = gameCam->GetSaveFootPrint() + p;
    p += jumpGateSaveFootPrint();
    p += 0x1008;
    for (int k = 0; k < 4; k++) {
        p += 0xE;
        if (k == 0)
            return p;
        p += 0x5DB0;
    }
    return 0;
}

inline void MC_SetRamNmPlayers(int n)
{
    char *p = ramSlot;
    *(unsigned short *)(p + 0x6A) = n;
    p += 0x70;
    p = gameCam->GetSaveFootPrint() + p;
    p += jumpGateSaveFootPrint();
    MC_ByteCopy(p + 0x1004, &n, 4);
}

// NONMATCHING draft, 64/93 aligned (0x17c vs 0x174): retail reads the start bytes through gp+index (lb -7680(a1)) with a counted-down
// loop and the nmPlayers copy in v1/v0; netStartBytes is a guess for the gp-relative array at gp-0x1E00 (no symbol yet).
#ifdef NONMATCHING
void unModifyRamSlotForNetSave(void)
{
    MC_ByteCopy(MC_GetRamPlayerPtr0(), tempPlayerStruct, 0x5DB0);
    MC_SetRamNmPlayers(nmPlayers);

    char *p = ramSlot + 0x70;
    p = gameCam->GetSaveFootPrint() + p;
    p += jumpGateSaveFootPrint();
    p += 0x1008;
    Point3 *q = originalPos;
    int j = 0;
    for (int i = 3; i >= 0; i--) {
        signed char a = netStartBytes[j];
        signed char b = netStartBytes[j + 1];
        p[0] = a;
        p[1] = b;
        p += 2;
        j += 2;
        *(Point3U *)p = *(Point3U *)q;
        p += 0x5DBC;
        q++;
    }
}
#endif

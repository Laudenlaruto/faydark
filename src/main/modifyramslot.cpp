// modifyRamSlotForNetSave (unit main/convertPointersToIndicies), on its own: turns the RAM slot into a one player save for a
// network game (keeps the start bytes and positions, player 0 becomes the local player, the player count becomes 1).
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
struct Blob13 {
    char b[13];
};
extern Camera *gameCam;
extern char ramSlot[];
extern char tempPlayerStruct[];
extern Point3 originalPos[];
extern signed char netStartBytes[8];
extern unsigned char gameOver;
extern char D_00474A68[];
int jumpGateSaveFootPrint(void);
int netGetLocalPlayerNm(int i);

inline void MC_ByteCopy(void *d, void *s, int n)
{
    for (int i = 0; i < n; i++)
        ((char *)d)[i] = ((char *)s)[i];
}

inline char *MC_GetRamPlayerPtr(int i)
{
    char *p = ramSlot + 0x70;
    p = gameCam->GetSaveFootPrint() + p;
    p += jumpGateSaveFootPrint();
    p += 0x1008;
    for (int k = 0; k < 4; k++) {
        p += 0xE;
        if (k == i)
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

#ifdef NONMATCHING
signed char netStartBytes[8]; // comparison only: retail's is the gp-relative array at gp-0x1E00 (no symbol yet)
// NONMATCHING draft, 113/201 aligned (0x33c vs 0x2f4): gameCam, gameOver and netStartBytes are gp-relative in retail (small data)
// but our externs use lui/addiu, so the whole body drifts; the player-ptr inlines also keep a spare saved register. Retail reads the four start bytes/positions with a counted-down loop
// over a pointer saved in a1, then rewrites the first record from the local player's entries.
void modifyRamSlotForNetSave(void)
{
    char *p = ramSlot + 0x70;
    p = gameCam->GetSaveFootPrint() + p;
    p += jumpGateSaveFootPrint();
    p += 0x1008;
    char *base = p;
    Point3 *q = originalPos;
    int j = 0;
    for (int i = 3; i >= 0; i--) {
        signed char a = p[0];
        signed char b = p[1];
        netStartBytes[j] = a;
        netStartBytes[j + 1] = b;
        p += 2;
        j += 2;
        *(Point3U *)q = *(Point3U *)p;
        p += 0x5DBC;
        q++;
    }
    p = base;
    int n = netGetLocalPlayerNm(0);
    signed char a = netStartBytes[n * 2];
    signed char b = netStartBytes[n * 2 + 1];
    p[0] = a;
    p[1] = b;
    p += 2;
    *(Point3U *)p = *(Point3U *)&originalPos[netGetLocalPlayerNm(0)];
    MC_ByteCopy(tempPlayerStruct, MC_GetRamPlayerPtr(0), 0x5DB0);
    MC_ByteCopy(MC_GetRamPlayerPtr(0), MC_GetRamPlayerPtr(netGetLocalPlayerNm(0)), 0x5DB0);
    MC_SetRamNmPlayers(1);
    if (gameOver)
        *(struct Blob13 *)ramSlot = *(struct Blob13 *)D_00474A68;
}
#endif

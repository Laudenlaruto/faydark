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
struct Hdr2 {
    signed char a, b;
};
struct Blob13 {
    char b[13];
};
extern Camera *gameCam;
struct SaveSlot {
    char level[0x64];
    int f64;
    char pad[0xB2960];
};
extern SaveSlot ramSlot;
extern char tempPlayerStruct[];
extern Point3 originalPos[];
extern short originalYaw[4];
extern unsigned char gameOver;
extern char D_00474A68[];
int jumpGateSaveFootPrint(void);
extern "C" char *strcpy(char *, const char *);
int netGetLocalPlayerNm(int i);

inline void MC_ByteCopy(void *d, void *s, int n)
{
    for (int i = 0; i < n; i++)
        ((char *)d)[i] = ((char *)s)[i];
}

inline char *MC_GetRamPlayerPtr(const int i)
{
    char *p = (char *)&ramSlot + 0x70;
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
    char *p = (char *)&ramSlot;
    *(unsigned short *)(p + 0x6A) = n;
    p += 0x70;
    p = gameCam->GetSaveFootPrint() + p;
    p += jumpGateSaveFootPrint();
    p += 0x1004;
    MC_ByteCopy(p, &n, 4);
    p += 4;
}

void modifyRamSlotForNetSave(void)
{
    char *p = (char *)&ramSlot + 0x70;
    p = gameCam->GetSaveFootPrint() + p;
    p += jumpGateSaveFootPrint();
    p += 0x1008;
    char *first = p;
    for (int i = 0; i < 4; i++) {
        *(Hdr2 *)&originalYaw[i] = *(Hdr2 *)p;
        p += 2;
        *(Point3U *)&originalPos[i] = *(Point3U *)p;
        p += 12;
        p += 0x5DB0;
    }
    p = first;
    *(Hdr2 *)p = *(Hdr2 *)&originalYaw[netGetLocalPlayerNm(0)];
    p += 2;
    *(Point3U *)p = *(Point3U *)&originalPos[netGetLocalPlayerNm(0)];
    char *src = MC_GetRamPlayerPtr(0);
    MC_ByteCopy(tempPlayerStruct, src, 0x5DB0);
    MC_ByteCopy(MC_GetRamPlayerPtr(0), MC_GetRamPlayerPtr(netGetLocalPlayerNm(0)), 0x5DB0);
    MC_SetRamNmPlayers(1);
    if (gameOver)
        strcpy(ramSlot.level, "gameComplete");
}

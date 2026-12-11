// loadRamSlot (unit main/convertPointersToIndicies): restores the game from the RAM slot: the info header, the camera, the jump
// gates, the level seeds, every player and the script game state.
#include "net.h"

int cameraLoad(Camera *c, char *p) asm("Load__6CameraPc");
struct InfoHeader {
    char name[0x14];
    char sub[0x50];
    int playSeconds;
    int pad;
    int difficulty;
    int pad2;
};
struct Str24 {
    char b[0x24];
};
struct Pt12 {
    int a, b, c;
};

extern char ramSlot[];
extern InfoHeader newInfoHeader_1280 asm("newInfoHeader.1280");
extern char playerStartYaw[];
struct Blob4 {
    char b[4];
};
struct Seeds {
    char b[0x1000];
};
struct PBlob {
    char b[0x5DB0];
};
extern Seeds levelSeeds;
extern Point3 playerStartPos[];
extern char levelName[];
extern char loadName[];
extern char D_00485BC8[];
extern char D_00485BD0[];
extern Camera *gameCam;
extern int gameAutoMapMode;
extern int gameDifficulty;
extern int curPlaySeconds;
extern int gameNetReplicateQuestItems;
extern int saveCheckPointCount;
extern char keepPlayerPositions;
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
extern "C" unsigned int strlen(const char *);
int jumpGateLoad(char *p);
void convertIndiciesToPointers(int p);
void scriptClearAllGameState(void);
void scriptSetGameState(char *name, int v);
void inventorySyncQuestItems(int a);

#ifdef NONMATCHING
// NONMATCHING draft, 234/311 aligned (0x508 vs 0x518): the unaligned/aligned copy pairs (ldl/ldr/sdl/sdr vs ld/sd) are char-struct
// copies. Retail keeps the ramSlot base in s7/s8 (ours swaps the saved registers) and walks the players with the pointer, offset
// and index kept apart; Camera::Load is not declared in net.h, so it is called through its mangled name.
void loadRamSlot(void)
{
    char *p = ramSlot;
    char *s;
    int i;

    newInfoHeader_1280 = *(InfoHeader *)p;
    p += 0x70;
    p += cameraLoad(gameCam, p);
    p += jumpGateLoad(p);
    levelSeeds = *(Seeds *)p;
    p += 0x1000;
    *(Blob4 *)&gameAutoMapMode = *(Blob4 *)p;
    *(Blob4 *)&nmPlayers = *(Blob4 *)(p + 4);
    s = p + 8;
    for (i = 0; i < 4; i++) {
        if (i >= nmPlayers) {
            s += 0x5DBE;
        } else {
            playerStartYaw[i * 2] = s[0];
            playerStartYaw[i * 2 + 1] = s[1];
            s += 2;
            playerStartPos[i] = *(Point3 *)s;
            s += 0xC;
            *(PBlob *)&player[i] = *(PBlob *)s;
            s += sizeof(PBlob);
            convertIndiciesToPointers(i);
            player[i].creature = 0;
        }
    }
    while ((s - ramSlot) & 3)
        s++;
    scriptClearAllGameState();
    while (*s != 0) {
        scriptSetGameState(s, *(int *)(s + 0x20));
        s += 0x24;
    }
    keepPlayerPositions = 1;
    gameDifficulty = newInfoHeader_1280.difficulty;
    curPlaySeconds = newInfoHeader_1280.playSeconds;
    if (strlen(newInfoHeader_1280.sub) != 0)
        sprintf(levelName, D_00485BC8, newInfoHeader_1280.name, newInfoHeader_1280.sub);
    else
        strcpy(levelName, newInfoHeader_1280.name);
    levelName[0x50] = -3;
    for (i = 0; i < (int)strlen(newInfoHeader_1280.name) + 1; i++)
        loadName[i] = newInfoHeader_1280.name[i];
    if (strlen(newInfoHeader_1280.sub) != 0) {
        strcat(loadName, D_00485BD0);
        strcat(loadName, newInfoHeader_1280.sub);
    }
    if (gameNetReplicateQuestItems == 1) {
        inventorySyncQuestItems(0);
        gameNetReplicateQuestItems = 0;
    }
    saveCheckPointCount = 0x63;
}
#endif

// loadRamSlot (unit main/convertPointersToIndicies): restores the game from the RAM slot: the info header, the camera, the jump
// gates, the level seeds, every player and the script game state.
#define CAMERA_METHODS
#include "net.h"

struct InfoHeader {
    char name[0x14];
    char sub[0x50];
    int playSeconds;            // 0x64
    int pad;
    signed char difficulty;     // 0x6C
    char pad6D[3];
};
struct Str24 {
    char b[0x24];
};
struct Pt12 {
    int a, b, c;
};

extern char ramSlot[];
extern InfoHeader newInfoHeader_1280 asm("newInfoHeader.1280");
struct Hdr2 {
    signed char a, b;
};
struct __attribute__((packed)) Hdr12 {
    float x, y, z;
};
extern short playerStartYaw[4];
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

void loadRamSlot(void)
{
    char *base = ramSlot;
    char *p = base;
    newInfoHeader_1280 = *(InfoHeader *)p;
    p += sizeof(InfoHeader);
    p += gameCam->Load(p);
    p += jumpGateLoad(p);
    levelSeeds = *(Seeds *)p;
    p += sizeof(Seeds);
    *(Blob4 *)&gameAutoMapMode = *(Blob4 *)p;
    p += 4;
    *(Blob4 *)&nmPlayers = *(Blob4 *)p;
    p += 4;
    for (int i = 0; i < 4; i++) {
        if (i < nmPlayers) {
            *(Hdr2 *)&playerStartYaw[i] = *(Hdr2 *)p;
            p += 2;
            *(Hdr12 *)&playerStartPos[i] = *(Hdr12 *)p;
            p += 12;
            *(PBlob *)&player[i] = *(PBlob *)p;
            p += sizeof(PBlob);
            convertIndiciesToPointers(i);
            player[i].creature = 0;
        } else {
            p += 2;
            p += 12;
            p += sizeof(PBlob);
        }
    }
    while ((p - base) & 3)
        p++;
    scriptClearAllGameState();
    while (*p) {
        scriptSetGameState(p, *(int *)(p + 0x20));
        p += 0x24;
    }
    keepPlayerPositions = 1;
    gameDifficulty = newInfoHeader_1280.difficulty;
    curPlaySeconds = newInfoHeader_1280.playSeconds;
    if (strlen(newInfoHeader_1280.sub) != 0)
        sprintf(levelName, "%s_%s", newInfoHeader_1280.name, newInfoHeader_1280.sub);
    else
        strcpy(levelName, newInfoHeader_1280.name);
    levelName[0x50] = -3;
    for (int i = 0; i < (int)strlen(newInfoHeader_1280.name) + 1; i++)
        loadName[i] = newInfoHeader_1280.name[i];
    if (strlen(newInfoHeader_1280.sub) != 0) {
        strcat(loadName, "_");
        strcat(loadName, newInfoHeader_1280.sub);
    }
    if (gameNetReplicateQuestItems == 1) {
        inventorySyncQuestItems(0);
        gameNetReplicateQuestItems = 0;
    }
    saveCheckPointCount = 0x63;
}

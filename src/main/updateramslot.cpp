// updateRamSlot (unit main/convertPointersToIndicies): snapshots the running game into the RAM slot: the info header, the camera, the
// jump gates, the level seeds, every player and the script game state, then the level entities.
#include "net.h"

int cameraSave(Camera *c, char *p) asm("Save__6CameraPc");
struct ActLevel {
    char *name;
    int size;
};
struct Blob4 {
    char b[4];
};
struct Seeds {
    char b[0x1000];
};
struct PBlob {
    char b[0x5DB0];
};
struct Name13 {
    char b[13];
};

extern char ramSlot[];
extern char playerStartYaw[];
extern Point3 playerStartPos[];
extern Seeds levelSeeds;
extern PBlob tempPlayerStruct[];
extern Name13 D_00474A68;
extern int actCount;
extern int actLevelCount[];
extern ActLevel *allActs[];
extern char levelName[];
extern Camera *gameCam;
extern int gameAutoMapMode;
extern int curPlaySeconds;
extern unsigned char gameOver;
extern int validLocalPlayer;
extern "C" int strncmp(const char *, const char *, unsigned int);
extern "C" char *strcpy(char *, const char *);
extern "C" unsigned int strlen(const char *);
int jumpGateSave(char *p);
void convertPointersToIndicies(int p);
int netPlayerIsLocal(int i);
void gameGetFullLevelName(char *buf);
char *scriptGameStateEntry(int i, int *v);
void MC_SaveLevelEntities(char *name);

#ifdef NONMATCHING
// NONMATCHING draft, 120/438 aligned (0x660 vs 0x720; low: the player loop and the creature fallback to validLocalPlayer are not
// reproduced, so ours is shorter): written from the asm (find the current level in allActs, then fill the info header,
// camera, jump gates, seeds, the players (only the local one when b is set, the others padded by 0x5DBE bytes) and the script game
// state entries). The unaligned/aligned copy pairs are char-struct copies as in loadRamSlot.
void updateRamSlot(int a, int b)
{
    char name[0x100];
    char *p;
    int i, j;

    if (gameOver != 0)
        *(Name13 *)name = D_00474A68;
    else
        gameGetFullLevelName(name);
    for (i = 0; i < actCount; i++) {
        for (j = 0; j < actLevelCount[i]; j++) {
            if (strncmp(allActs[i][j].name, name, strlen(allActs[i][j].name)) == 0)
                goto found;
        }
    }
found:
    if (i == actCount)
        return;
    if (gameOver != 0)
        *(Name13 *)ramSlot = D_00474A68;
    else
        strcpy(ramSlot, levelName + 0x51);
    strcpy(ramSlot + 0x14, levelName + 0xA1);
    *(int *)(ramSlot + 0x64) = curPlaySeconds;
    *(short *)(ramSlot + 0x6A) = b ? 1 : nmPlayers;
    *(char *)(ramSlot + 0x6D) = a;
    *(char *)(ramSlot + 0x6C) = gameDifficulty;
    *(short *)(ramSlot + 0x68) = 0x5DB0;
    p = ramSlot + 0x70;
    p += cameraSave(gameCam, p);
    p += jumpGateSave(p);
    *(Seeds *)p = levelSeeds;
    p += 0x1000;
    *(Blob4 *)p = *(Blob4 *)&gameAutoMapMode;
    p += 4;
    if (b != 0) {
        *(int *)p = 1;
        p += 4;
        for (i = 0; i < 4; i++) {
            if (netPlayerIsLocal(i) == 0) {
                p += 0x5DBE;
                continue;
            }
            convertPointersToIndicies(i);
            p[0] = playerStartYaw[i * 2];
            p[1] = playerStartYaw[i * 2 + 1];
            p += 2;
            *(Point3 *)p = playerStartPos[i];
            p += 0xC;
            *(PBlob *)p = tempPlayerStruct[i];
            p += sizeof(PBlob);
        }
    } else {
        *(int *)p = nmPlayers;
        p += 4;
        for (i = 0; i < 4; i++) {
            if (i >= nmPlayers) {
                p += 0x5DBE;
                continue;
            }
            convertPointersToIndicies(i);
            p[0] = playerStartYaw[i * 2];
            p[1] = playerStartYaw[i * 2 + 1];
            p += 2;
            *(Point3 *)p = playerStartPos[i];
            p += 0xC;
            *(PBlob *)p = tempPlayerStruct[i];
            p += sizeof(PBlob);
        }
    }
    while ((p - ramSlot) & 3)
        p++;
    {
        int v;
        char *e;
        for (i = 0; (e = scriptGameStateEntry(i, &v)) != 0; i++) {
            strcpy(p, e);
            *(int *)(p + 0x20) = v;
            p += 0x24;
        }
    }
    MC_SaveLevelEntities(name);
}
#endif

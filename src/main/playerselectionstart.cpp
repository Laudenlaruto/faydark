// main/playerSelectionStart: the character selection screen (the rest of the unit is in stubs2.cpp and friends).
#include "gameobject.h"
#include "net.h"

extern int needEnforce;
extern int nmPlayers;
extern signed char playerSelectInfo[];   // 0x29 bytes per player: name[0x20], class, a, b, d, c, e[4]
void playerInit(int index, int cls, char *name, signed char a, signed char b, signed char c, signed char d, char *e);

extern int selectMode;
extern int curPlayer;
extern int src;
extern int dst;
extern float delta;
extern const char D_00485F58[];     // "name"
extern "C" int strcmp(const char *, const char *);

struct SelectTarget {
    char *name;
    char pad[0x27C - 4];
};
extern SelectTarget targets[];

// Whether the NPC is shown in the character selection: it also sets or clears the NPC's 0x200000 flag.
int playerSelectionNPCVisible(NPC *npc)
{
    if ((unsigned)(selectMode - 7) < 2)
        return 1;
    int i = 0;
    char *name = npc->findTagString((char *)D_00485F58, 0);
    while (i < 10 && strcmp(targets[i].name, name) != 0)
        i++;
    npc->flags64 &= ~0x200000LL;
    if (i == 8 && playerSelectInfo[curPlayer * 0x29 + 0x20] < 8)
        npc->flags64 |= 0x200000;
    if (delta != 0.0f && src == 7 && dst == 8 && i == 9)
        npc->flags64 |= 0x200000;
    if (i == 10)
        return 1;
    return (unsigned)(i - playerSelectInfo[curPlayer * 0x29 + 0x20] + 1) < 3;
}

extern int playerSelRunning;
extern int engineDisable30fps;
extern int gameBailFromGameLoop;
extern signed char playerSelectSuccessful;
extern char playerSelectPrevName[];
extern char playerSelectNextName[];
extern const char D_004765D8[];     // "needPlayers"
extern const char D_00485FE8[];
extern "C" char *strcpy(char *, const char *);
void playerSelectionTask();
void engineRemoveTask(void (*task)(void));
void lightPopSceneLights();
void engineSetDisplayDisable(int v);
int engineSyncVBlank();
void scriptSetGameState(char *name, int value);
extern char levelName[];

// Leaves the selection screen: back to the previous level when cancelled (cancelled != 0), else on to the next one.
void allDone(int cancelled)
{
    gameCam->Pop();
    gameCam->SetMode(1);
    playerSelRunning = 0;
    engineDisable30fps = 0;
    engineRemoveTask(playerSelectionTask);
    lightPopSceneLights();
    engineSetDisplayDisable(10);
    engineSyncVBlank();
    if (cancelled) {
        needEnforce = 0;
        if (strcmp(playerSelectPrevName, D_00485FE8) != 0) {
            levelName[0x50] = -1;
            strcpy(levelName, playerSelectPrevName);
        } else {
            gameBailFromGameLoop = 1;
        }
    } else {
        scriptSetGameState((char *)D_004765D8, 0);
        playerSelectSuccessful = 1;
        if (strcmp(playerSelectNextName, D_00485FE8) == 0) {
            gameBailFromGameLoop = 1;
        } else {
            levelName[0x50] = -1;
            strcpy(levelName, playerSelectNextName);
        }
    }
}

extern Point3 hvecs[];
extern Point3 hpos[];
extern Point3 v1, v2, p1, p2;
extern short pitch1, pitch2;

#ifdef NONMATCHING
// 34/80 aligned, same size: the four Point3 copies and the scalings are retail's; registers (retail loads hvecs into a3, hpos
// into t1) and the order of the final stores differ. Moving the pitch/src/dst stores first gained 6 instructions.
// Sets up the camera path between the two slots: the position and the direction of each, scaled.
void initPosition(int from, int to)
{
    v1 = hvecs[from];
    v2 = hvecs[to];
    p1 = hpos[from];
    p2 = hpos[to];
    pitch2 = 0x714;
    src = from;
    dst = to;
    pitch1 = 0x714;
    v1.x *= 15.0f;
    v1.y *= 15.0f;
    v1.z *= 15.0f;
    v2.x *= 15.0f;
    v2.y *= 15.0f;
    v2.z *= 15.0f;
    p1.z += 61.0f;
    p2.z += 61.0f;
}
#endif

#ifdef NONMATCHING
// 20/67 aligned, 0xc0 vs retail 0x10c: retail keeps the byte offsets of playerSelectInfo (i*41 + 0x20/0x21/0x25) in separate
// registers (s0, s1, s3, s4), builds the -1 with `xor` + `movz` and saves s0-s6; struct and flat-char forms both give the lean loop.
// Re-applies the selection to every player once, after the lobby changed it.
void playerSelectionEnforce()
{
    if (needEnforce) {
        for (int i = 0; i < nmPlayers; i++) {
            signed char *s = playerSelectInfo + i * 0x29;
            signed char *t = (signed char *)targets + s[0x20] * 0x27C + 0x10;
            playerInit(i, t[0], (char *)s, t[9] != t[2] ? s[0x21] : -1, s[0x22], s[0x24], s[0x23], (char *)s + 0x25);
        }
        needEnforce = 0;
    }
}
#endif

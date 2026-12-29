// startNewWorld (unit main/startNewWorld), on its own.
#include "creature.h"
#include "player.h"

extern int gamePlayersPresent;
extern int frontEndRunning;

extern char levelName[];
extern char engineCurrentLevelName[];
extern signed char playerRecalled;
extern signed char gotPlayerStartThisLevel;
extern Point3 playerStartPos[];
extern Point3 recallPos[];
extern short playerStartYaw[4];
extern char recallEnter;
extern int commEnable;
extern int coreLevelCommentTimer;
extern int coreHeadsetResetTimer;
extern struct _worldHeader *world;
extern char D_0047AAB0[];
extern char D_004866A0[];
extern char D_004866A8[];
extern char D_004866B0[];
extern "C" char *strcpy(char *a, const char *b);
extern "C" unsigned int strlen(const char *s);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" void scePrintf(const char *fmt, ...);
void _engineCheckStack(const char *file, int line);
void *engineTaskActive(char *name);
void gameGetFullLevelName(char *out);
int MC_SaveLevelEntities(char *name);
int MC_SetActByLevelName(char *name);
void MC_CheckPlayerImportOrChange();
void playerSelectionEnforce();
void soundDisable(float f);
void gameLoadWorld(char *name);
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);
Point3 objectFindEmptySpot(Point3 near, int radius, int step, char *found);
int netPlayerIsConnected(int i);
void *blockAlloc(int n);
int MC_GetAsyncMode();
void removeAllQuestsFromLog();
int MC_HasThisLevelBeenSaved();

struct PlayerVitals {
    int pad0, pad4, pad8;
    float health;                   // 0x0C
};
struct PlayerSlot {                 // 0x5DB0 bytes: what a player has beside the creature in the world
    char pad000[0x24];
    char savedLevel[0x20];          // 0x24: the level the character was saved in
    char pad044[0xA0 - 0x44];
    PlayerVitals vitals;            // 0xA0
    char pad0B0[0x5DB0 - 0xB0];
};
extern PlayerSlot player[];

// The vitals of the player in slot i of the list.
static inline PlayerVitals *vitalsOf(PlayerSlot *list, int i) { return &list[i].vitals; }

// Loads the world whose name is in levelName and puts the players in it. levelName holds four names: 0x00 the level asked for, 0x51 the level now (up to a
// '_' in the name asked for), 0xA1 what stood behind the '_', and from 0xF2 on the level before.
void startNewWorld()
{
    char buf[0x100];
    int act;
    int i;
    _engineCheckStack(D_004866A0, 0x11D);
    if (levelName[0x51]) {
        void *task = engineTaskActive(D_0047AAB0);
        if (!task) {
            gameGetFullLevelName(buf);
            if (MC_SaveLevelEntities(buf)) {
                *(int *)task = 0;
                levelName[0] = 0;
                return;
            }
        }
    }
    _engineCheckStack(D_004866A0, 0x12E);
    act = 0;
    if (!frontEndRunning)
        act = MC_SetActByLevelName(levelName);
    MC_CheckPlayerImportOrChange();
    playerSelectionEnforce();
    if (levelName[0xA1])
        sprintf(levelName + 0xF2, D_004866A8, levelName + 0x51, levelName + 0xA1);
    else
        strcpy(levelName + 0xF2, levelName + 0x51);
    int len = strlen(levelName);
    for (i = 0; i < len && levelName[i] != '_'; i++)
        levelName[i + 0x51] = levelName[i];
    char *name = levelName;
    char *next = name + 1;
    int end = i + 0x50;
    next[end] = 0;
    if (name[i] == '_')
        strcpy(name + 0xA1, &next[i]);
    else
        name[0xA1] = 0;
    levelName[0] = 0;
    strcpy(engineCurrentLevelName, levelName + 0x51);
    unsigned char c = levelName[0x50];
    levelName[0x50] = -2;
    levelName[0xF1] = c;
    soundDisable(0.05f);
    _engineCheckStack(D_004866A0, 0x15D);
    gameLoadWorld(levelName + 0x51);
    _engineCheckStack(D_004866A0, 0x15F);
    if (playerRecalled) {
        for (i = 0; i < nmPlayers; i++) {
            playerStartPos[i].x = recallPos[i].x;
            playerStartPos[i].y = recallPos[i].y;
            playerRecalled = 0;
        }
    }
    for (i = 0; i < nmPlayers; i++)
        playerStartPos[i].z = worldFindHeight(world, playerStartPos[i], 12.0f);
    scePrintf(">>  %d %d\n", gamePlayersPresent, nmPlayers);
    if (gamePlayersPresent) {
        for (i = 0; i < nmPlayers; i++) {
            if (i != 0 && gotPlayerStartThisLevel != 3) {
                playerStartPos[i] = objectFindEmptySpot(playerStartPos[i], 0x24, 0xE, 0);
                playerStartYaw[i] += 0x1F40;
                playerStartPos[i].z = worldFindHeight(world, playerStartPos[i], 12.0f);
            }
            scePrintf(D_004866B0, vitalsOf(player, i)->health);
            if (vitalsOf(player, i)->health > 0.0f && netPlayerIsConnected(i)) {
                void *m = blockAlloc(0x580);
                if (m)
                    new (m) Player(playerStartPos[i], playerStartYaw[i], i, 0);
            }
            if (act && MC_GetAsyncMode() != 3 && !engineTaskActive(D_0047AAB0)) {
                strcpy(player[i].savedLevel, "None");
                removeAllQuestsFromLog();
            }
        }
    }
    recallEnter = 0;
    if (!MC_HasThisLevelBeenSaved())
        coreLevelCommentTimer = 300;
    if (commEnable) {
        commEnable = 0;
        coreHeadsetResetTimer = 20;
    }
}

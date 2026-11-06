// Unit main/debugRecall: the debug and pause menu helpers.
#include "creature.h"
#include "debugrecall.h"

extern "C" char *strcpy(char *, const char *);
extern char levelName[];
extern int gamePause;
extern int gameControlPaused;
extern char particlesPaused;
extern char startMenuState_004841C8;
extern char debugPauseMenuOn;
extern char exitToMenuMode;
int soundGetStreamPlayStatus(int stream);
void soundFadeStream(int stream);
void msgHudSetPlayerBusy(char player, char busy);
int netGetLocalPlayerNm(int i);
void pauseMenuFrameRun(void);
void engineRemoveTask(void (*task)(void));

// An object with flag 0x1000 set and 0x100000 clear is removed.
void killExpendableFunc(GameObject *o)
{
    if ((o->flags & 0x101000) == 0x1000)
        delete o;
}

// Closes the debug pause menu, giving the game back to the player.
void debugClearStartMenu(void)
{
    if (debugPauseMenuOn) {
        startMenuState_004841C8 = 0;
        exitToMenuMode = 0;
        if (!netNetworkMode) {
            gamePause = 0;
            particlesPaused = 0;
        }
        debugPauseMenuOn = 0;
        msgHudSetPlayerBusy(netGetLocalPlayerNm(0), 0);
        engineRemoveTask(pauseMenuFrameRun);
    }
}

void debugClearStartMenu(void);

#ifdef NONMATCHING
// 31/40 aligned: retail reloads `menu->name` for the call argument in the jal delay slot (no sharing with the loop test)
// and builds the colour as `v0 = 0; movn v0, 6, act ^ current` after the call; ours shares the load and uses movz.
// Colours the lines of a level list: the level being played (7 when a line is no level, 6 for the other levels, 0 for the
// current one).
void colorLevelNames(Menu *menu)
{
    int current = MC_NameToAct(levelName + 0x51);
    for (; menu->name; menu++) {
        int act = MC_NameToAct(menu->name);
        if (act == -1) {
            menu->color = 7;
        } else {
            int color = 0;
            if (act != current)
                color = 6;
            menu->color = color;
        }
    }
}
#endif

// Starts the level `name` from the debug menu.
void newLevel(char *name)
{
    strcpy(levelName, name);
    levelName[0x50] = -1;
    debugClearStartMenu();
    gamePause = 0;
    gameControlPaused = 0x3C;
    particlesPaused = 0;
    startMenuState_004841C8 = 0;
    if (soundGetStreamPlayStatus(0) & 0x40)
        soundFadeStream(0);
}

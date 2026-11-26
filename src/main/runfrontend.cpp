// Unit main/runFrontEnd: the front end (title, menus, controller configuration, credits).
#include "net.h"
#include "netlobby.h"

extern "C" void *memset(void *dst, int c, unsigned int n);

extern char netAttemptLaunch;
extern int gameNoDraw;
extern int frontEndRunning;
extern char frontEndSuspend;
extern char hudNoDraw;
extern char attemptLoadGame;
extern char frontEndStartInCredits;
extern int isNetGame;
extern int menuNm_00484BA0;             // the current front-end menu: its entry count...
extern void *menu_00484BA4;             // ...and its entries
extern char frontMenu[];
extern char menuNetClientServer[];
extern int creditsPosY;
extern int endTimer;
extern int endInit;
extern int lineShift;
extern int curFocus;
extern int frontendControllerConfigRunning;
extern int curSel;
extern int newSel;
extern int t_00484C80;
extern int configMode;
extern int inGameConfigShuttingDown;
extern int askedForConfigLoad;
extern char configLumpLoaded;
extern int initializedLump;
extern int myLumpBuffer;
extern int finishFrameCount;
extern const char D_0046BEC8[];         // "mx_mainmenu_l.vag"

class Camera;
extern Camera *gameCam;
void engineSetDisplayDisable(int v);
int engineSyncVBlank(void);
void engineRemoveTask(void (*task)(void));
void cutStop(void);
void soundFadeStream(int stream);
void soundStartGlobalMusic(char *name, int loop);
void texturePrepareToLockCacheBuffer(void);
void runFrontEnd(void);

// Restarts the credits: the music of the main menu plays again and the main menu is the current one.
void stopCredits(void)
{
    soundFadeStream(0);
    creditsPosY = 0x1C0;
    endTimer = 1;
    endInit = 0;
    lineShift = 0;
    frontEndStartInCredits = 0;
    soundStartGlobalMusic((char *)D_0046BEC8, 1);
    menuNm_00484BA0 = 0;
    menu_00484BA4 = frontMenu;
}

// Leaves the front end: its task is removed and the camera goes back to the game's mode.
void frontEndCleanUp(int suspend)
{
    cutStop();
    engineRemoveTask(runFrontEnd);
    gameCam->SetMode(1);
    frontEndRunning = 0;
    frontEndSuspend = suspend;
    hudNoDraw = 0;
    attemptLoadGame = 0;
}

// Starts a network game from the lobby: the display is blanked for a moment and the launch information is reset.
void startNetLaunch(void)
{
    netAttemptLaunch = 1;
    netBroadCastStart = 0;
    engineSetDisplayDisable(10);
    engineSyncVBlank();
    netInit();
    netGameLaunchInfo.hostIndex = 0;
    netStartNetworkGameInit();
}

// Opens the front end in the menu where a network game is chosen as client or server.
void frontEndStartInNetMenu(void)
{
    isNetGame = 1;
    menuNm_00484BA0 = 2;
    menu_00484BA4 = menuNetClientServer;
    memset(&netGameLaunchInfo, 0, 0x148);
}

// Prepares the controller configuration screen of the front end for player `focus`.
void frontendInitControllerConfig(int focus)
{
    curFocus = focus;
    gameNoDraw = 1;
    frontendControllerConfigRunning = 1;
    curSel = 0;
    newSel = 0;
    t_00484C80 = 0;
    configMode = 0;
    inGameConfigShuttingDown = 0;
    askedForConfigLoad = 0;
    configLumpLoaded = 0;
    initializedLump = 0;
    myLumpBuffer = 0;
    finishFrameCount = 0;
    texturePrepareToLockCacheBuffer();
}

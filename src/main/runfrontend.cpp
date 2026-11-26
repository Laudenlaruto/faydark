// Unit main/runFrontEnd: the front end (title, menus, controller configuration, credits).
#include "net.h"
#include "netlobby.h"
#include "debugrecall.h"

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
extern Menu *menu_00484BA4;             // ...and its entries
extern Menu frontMenu[];
extern Menu menuNetClientServer[];
extern Menu creditMenu[];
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

extern char MC_LastModeSuccessful;
extern int autodemoTimer;
extern int musicPlaying;
extern int expWarnAlpha;
extern int gamePause;
extern char floorDrawEnable;
extern char objectDrawEnable;
extern int engineHoldMpeg;
extern int emergencyMusicWaitAbort;
extern const char D_0046C2C0[];         // "frontend"
extern const char D_00484C20[];         // "fx.lmp"
extern const char D_0046BF10[];         // "frontend.lmp"
void MC_GetReadyForMainMenu(void);
void MC_LoadGameBrowser(int a, int b);
void padInitPadIndexMap(void);
void engineAddTask(void (*task)(void), int priority, char *name, int flags);
struct LumpHeader;
LumpHeader *lumpLoad(char *name);
extern char playerSelectNextName[0x40];
extern char playerSelectPrevName[0x40];
extern char D_00484BA8[];               // the default (empty) player name
extern unsigned short *playerSelectExitMessage;
extern char playerSelectCount;
extern char playerSelectStartPlayer;
extern char playerSelectEnforce;
extern const char D_0046C2D0[];         // "exitToMenuMsg"
extern const char D_0046C2E0[];         // "needPlayers"
unsigned short *textGetString(char *name);
void scriptSetGameState(char *name, int value);
extern "C" char *strcpy(char *dst, const char *src);

// Starts the front end: the main menu (or the one of the load browser after a failed memory card mode), the credits when
// `credits` is set, the front end's task and its resources.
void frontEndInit(int credits)
{
    MC_GetReadyForMainMenu();
    netNetworkMode = 0;
    hudNoDraw = nmPlayers = 1;
    musicPlaying = 0;
    if (!frontEndSuspend) {
        if (attemptLoadGame && !MC_LastModeSuccessful) {
            if (menuNm_00484BA0)
                menuNm_00484BA0 = 15;
            attemptLoadGame = 0;
            MC_LoadGameBrowser(0, 1);
        } else {
            menu_00484BA4 = frontMenu;
            menuSetPos(frontMenu, 0);
            menuNm_00484BA0 = 0;
        }
    }
    padInitPadIndexMap();
    autodemoTimer = 0;
    strcpy(levelName, "intro");
    levelName[0x50] = -1;
    frontEndStartInCredits = credits;
    frontendControllerConfigRunning = 0;
    frontEndRunning = 1;
    lineShift = 0;
    expWarnAlpha = 0;
    gamePause = 0;
    gameNoDraw = 0;
    floorDrawEnable = 1;
    objectDrawEnable = 1;
    frontEndSuspend = 0;
    engineAddTask(runFrontEnd, 0x19, (char *)D_0046C2C0, 0);
    if (frontEndStartInCredits) {
        creditsPosY = 0x1C0;
        menu_00484BA4 = creditMenu;
        menuNm_00484BA0 = 0x3C;
    } else {
        engineHoldMpeg = 1;
        emergencyMusicWaitAbort = 0;
    }
    lumpLoad((char *)D_00484C20);
    lumpLoad((char *)D_0046BF10);
}

// Leaves the front end for the player selection screen, which starts with one player and the "exit to menu" message.
void launchPlayerSelect(void)
{
    cutStop();
    engineRemoveTask(runFrontEnd);
    gameCam->SetMode(1);
    frontEndRunning = 0;
    playerSelectNextName[0] = D_00484BA8[0];
    playerSelectPrevName[0] = D_00484BA8[0];
    frontEndSuspend = 1;
    hudNoDraw = 0;
    attemptLoadGame = 0;
    playerSelectExitMessage = textGetString((char *)D_0046C2D0);
    playerSelectCount = 1;
    playerSelectStartPlayer = 0;
    playerSelectEnforce = 0;
    scriptSetGameState((char *)D_0046C2E0, 1);
    engineSetDisplayDisable(10);
    engineSyncVBlank();
    strcpy(levelName, "kelsel2");
    levelName[0x50] = -1;
}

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

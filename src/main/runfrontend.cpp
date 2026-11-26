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

extern const char D_0046C500[];         // "Kelethin"
extern const char D_0046C510[];         // "Courageous"
extern const char D_0046C520[];         // "Champion"
extern const char D_00484C58[];         // "%s"
extern const char D_00484C60[];         // "(%s)"
extern const char D_00484C68[];         // "..."
extern "C" int sprintf(char *dst, const char *fmt, ...);
extern "C" char *strcpy(char *dst, const char *src);
extern "C" char *strcat(char *dst, const char *src);
extern "C" unsigned int strlen(const char *s);
void MC_GetNetGameInfo(int *a, int *b, char *name);

#ifdef NONMATCHING
// Draft, 97/195 aligned (0x2a0 vs 0x324: the emptying of the item slots, which retail leaves in as plain loops over the 2 pages
// of 64 slots with the attribute and field stores of item::description's constructor, is dropped by the compiler here). Fills the strings the launch screen shows about the game being started (the level's name, the
// host's character name and race, the difficulty in brackets after the level, each cut to the width of the screen with "...")
// into netGameLaunchInfo, from the character chosen on this machine (the player select entry when joining, the memory card's
// character when loading a game, the ram character otherwise). The character is a PlayerGold on the stack whose item slots are
// first emptied.
void setSRSInfo(void)
{
    static const char *raceStrings[] = {0};
    char name[0x100];
    int info0 = 1, difficulty = 1;
    PlayerGold g;
    for (int page = 0; page < 2; page++) {
        for (int i = 0; i < 64; i++)
            new (&g.pages[page].slots[i]) item::description();
    }
    char *info = (char *)&netGameLaunchInfo;
    sprintf(info + 7, D_0046C500);
    char *title = info + 7;
    if (info[0] & 2) {
        char *entry = (char *)playerSelectInfo;     // playerEntry is still opaque here: name at 0, race at 0x20
        strcpy(info + 0x87, entry);
        strcpy(info + 0xC7, raceStrings[(signed char)entry[0x20]]);
        info[0x127] = 1;
    } else {
        PlayerGold *src;
        if (info[0] & 4) {
            src = MC_GetTempPlayerStorage(0);
            MC_ByteCopy(&g, src, 0x5DB0);
            difficulty = gameDifficulty;
        } else {
            src = MC_GetRamPlayerPtr(0);
            MC_ByteCopy(&g, src, 0x5DB0);
            MC_GetNetGameInfo(&info0, &difficulty, name);
            sprintf(info + 7, D_00484C58, name);
        }
        strcpy(info + 0x87, g.name);
        strcpy(info + 0xC7, raceStrings[(int)g.look0]);
        info[0x127] = g.look1;
    }
    if (difficulty >= 2) {
        char text[0x40];
        sprintf(text, D_00484C60, difficulty == 2 ? D_0046C510 : D_0046C520);
        strcat(text, title);
        strcpy(title, text);
    }
    if (strlen(title) >= 0x17) {
        title[0x16] = 0;
        strcat(title, D_00484C68);
    }
    if (strlen(title + 0x80) >= 10) {
        title[0x89] = 0;
        strcat(title + 0x80, D_00484C68);
    }
}
#endif

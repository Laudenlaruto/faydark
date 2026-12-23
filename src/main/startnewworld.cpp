// Unit main/startNewWorld: game startup and core loop helpers.
#include "pad.h"
#include "texture.h"
extern float coreInterfaceBrightness[4];
extern char cutMode;
void worldPlotRouteProcess(int);

void coreInterfaceFlare(int n)
{
    coreInterfaceBrightness[n] = 2.0f;
}

void plotRouteTask()
{
    if (cutMode != 0) {
        return;
    }
    worldPlotRouteProcess(0);
}

struct _texture;
void textureDrawColor(_texture *tex, int x, int y, int z, unsigned int color);
void *lumpFindResource(char *lump, char *name);
extern int frameNm;
extern char language;
extern char D_0047AAD0[];
extern char D_0047AAE0[];
extern char D_0047AAF0[];
extern char D_0047AB08[];
extern char D_0047AB28[];
extern char D_0047AB48[];
extern char D_0047AB68[];

// Shows the legal text picture for the current language over the legal screen; true once ten seconds have passed.
int displayLegalScreen()
{
    textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AAE0), 0, 0, 3, 0x80808080);
    switch (language) {
    case 0:
    case 5:
        textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AAF0), 0, 0x100, 3, 0x80808080);
        break;
    case 1:
        textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AB08), 0, 0x100, 3, 0x80808080);
        break;
    case 3:
        textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AB28), 0, 0x100, 3, 0x80808080);
        break;
    case 4:
        textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AB48), 0, 0x100, 3, 0x80808080);
        break;
    case 2:
        textureDrawColor((_texture *)lumpFindResource(D_0047AAD0, D_0047AB68), 0, 0x100, 3, 0x80808080);
        break;
    }
    if (frameNm > 600)
        return 1;
    return 0;
}

extern char D_0047ABA8[];
extern char D_0047ABB8[];
extern char D_0047ABD0[];
extern int skipIntro;
extern struct pad pad[4];

// Shows the studio logo; true once it has been up for five seconds or the first two pads pressed something.
int displaySOELogo()
{
    textureDrawColor((_texture *)lumpFindResource(D_0047ABA8, D_0047ABB8), 0xC0, 0x14A, 3, 0x80808080);
    textureDrawColor((_texture *)lumpFindResource(D_0047ABA8, D_0047ABD0), 0x40, 0x32, 3, 0x80808080);
    if (frameNm >= 0x12D)
        return 1;
    if (pad[0].pressed | pad[1].pressed) {
        skipIntro = 1;
        return 1;
    }
    return 0;
}

struct Menu;
struct Font;
extern Menu languageMenu;
extern Font *defaultFont;
extern char D_0047ADE0[];
extern char D_0047ADF0[];
extern char D_0047AE00[];
extern char D_00486770[];
extern char language;
void menuDraw(int x, int y, Menu *menu, unsigned color, unsigned selColor, Font *font, _texture *tex, int sel);
int menuRun(Menu *menu, struct pad *p, int *sel);

// Draws the language menu and runs it; true once a language is picked with the confirm button on the first two pads.
int runLanguageMenu()
{
    unsigned n;
    textureDrawColor((_texture *)lumpFindResource(D_0047ADE0, D_0047ADF0), 0, 0, 0, 0x80808080);
    menuDraw(0x140, 0x162, &languageMenu, 0x80464646, 0x80408080, defaultFont, (_texture *)lumpFindResource(D_00486770, D_0047AE00), 0);
    n = menuRun(&languageMenu, 0, 0);
    if ((pad[0].pressed | pad[1].pressed) & 0x40) {
        switch (n) {
        case 0:
            language = 0;
            break;
        case 1:
            language = 3;
            break;
        case 2:
            language = 4;
            break;
        case 3:
            language = 1;
            break;
        case 4:
            language = 2;
            break;
        }
        return 1;
    }
    return 0;
}

extern char D_0047ABE0[];
extern char D_0047ABF0[];

// Shows the SB logo; true once it has been up for five seconds or one of the first two pads pressed something.
int displaySBLogoScreen()
{
    textureDrawColor((_texture *)lumpFindResource(D_0047ABE0, D_0047ABF0), 0, 0, 3, 0x80808080);
    if (frameNm >= 0x12D)
        return 1;
    if (pad[0].pressed | pad[1].pressed) {
        skipIntro = 1;
        return 1;
    }
    return 0;
}

void mcHeartBeat();
extern int gameBailFromGameLoop;
extern char MC_KickProtect;

int mcProcess()
{
    mcHeartBeat();
    return gameBailFromGameLoop != 0;
}

int mcProcessKick()
{
    mcHeartBeat();
    return MC_KickProtect == 0;
}

extern "C" int strcmp(const char *a, const char *b);

// The argument that equals key, or (when wantNext) the one after it; 0 when absent.
char *findArg(int argc, char **argv, char *key, bool wantNext)
{
    for (int i = 1; i < argc; i++) {
        if (strcmp(key, argv[i]) == 0) {
            if (wantNext) {
                if (i < argc - 1)
                    return argv[i + 1];
                return 0;
            }
            return argv[i];
        }
    }
    return 0;
}

extern char netNetworkMode;
extern int gameControlPaused;
extern int gameControlDontResetPause;
extern int frontEndRunning;
extern int nmPlayers;
extern int gamePlayersPresent;
extern int coreLoading;
void engineRunTasks(int a, int b);
int gameIsPaused();
void enumerateAlivePlayers();
void gameCheckForDeathScreen();
void padRunFrame();

// Runs the game for n frames, keeping the pads' fresh presses out of the frames after the first and counting the pause down.
void coreGameStep(int n, int unused)
{
    int saved0[4];
    int saved1[4];
    gameControlPaused = (netNetworkMode != 0) ? 0 : gameControlPaused;
    for (int i = 0; i < 4; i++) {
        saved0[i] = pad[i].pressed;
        saved1[i] = pad[i].repeat;
    }
    if (n > 0) {
        int cnt = n;
        do {
            engineRunTasks(1, -1);
            if (netNetworkMode == 0) {
                if (gameIsPaused() == 0) {
                    if (coreLoading == 0)
                        frameNm++;
                }
            }
            for (int k = 0; k < 4; k++) {
                pad[k].pressed = 0;
                pad[k].repeat = 0;
            }
            enumerateAlivePlayers();
            gameCheckForDeathScreen();
            if (gamePlayersPresent != 0 && frontEndRunning == 0 && nmPlayers > 0) {
                int c = nmPlayers;
                do {
                } while (--c != 0);
            }
            cnt--;
            padRunFrame();
        } while (cnt != 0);
    }
    if (gameControlPaused > 0 && gameControlDontResetPause == 0) {
        int v = gameControlPaused;
        if (!((pad[0].buttons & 0xFF0FFFFF) || (pad[1].buttons & 0xFF0FFFFF) || (pad[2].buttons & 0xFF0FFFFF)
              || (pad[3].buttons & 0xFF0FFFFF)))
            gameControlPaused = 0;
        else
            gameControlPaused = v - 1;
    }
    for (int j = 0; j < 4; j++) {
        pad[j].pressed = saved0[j];
        pad[j].repeat = saved1[j];
    }
}

extern int coreClearColor;
extern char supersampleMode;
void engineSetDisplayDisable(int mode);
void engineFrameStart(unsigned int clearColor, bool wait);
void engineFrameEnd(bool wait);
void padProcess();
void cdProcess();
void soundFrame();
void soundResetStream(int stream);
void gameClear(int mode);
void lumpClear(int level);

// Runs frames until the callback (when given) returns nonzero, then clears the game and the lumps.
void simpleDrawLoop(int (*callback)())
{
    int done;
    frameNm = 0;
    engineSetDisplayDisable(2);
    done = 0;
    supersampleMode = 1;
    do {
        engineFrameStart(coreClearColor, false);
        padProcess();
        if (callback != 0)
            done = callback();
        cdProcess();
        if (gameControlPaused > 0) {
            if (!(pad[0].buttons & 0xFF0FFFFF) && !(pad[1].buttons & 0xFF0FFFFF))
                gameControlPaused--;
        }
        frameNm++;
        engineFrameEnd(false);
        soundFrame();
    } while (done == 0);
    gameClear(1);
    engineSetDisplayDisable(1);
    soundResetStream(0);
    soundResetStream(1);
    soundResetStream(2);
    lumpClear(1);
}

// simpleDrawLoop without the clean-up afterwards.
void subDrawLoop(int (*callback)())
{
    int done;
    frameNm = 0;
    engineSetDisplayDisable(2);
    done = 0;
    supersampleMode = 1;
    do {
        engineFrameStart(coreClearColor, false);
        padProcess();
        if (callback != 0)
            done = callback();
        cdProcess();
        if (gameControlPaused > 0) {
            if (!(pad[0].buttons & 0xFF0FFFFF) && !(pad[1].buttons & 0xFF0FFFFF))
                gameControlPaused--;
        }
        frameNm++;
        engineFrameEnd(false);
        soundFrame();
    } while (done == 0);
    engineSetDisplayDisable(1);
}

void MC_Configure();

void prepareMemoryCard()
{
    MC_Configure();
    simpleDrawLoop(mcProcess);
}

#ifdef NONMATCHING
// FAKEMATCH: retail has a 0x10-byte frame; only an unused local (`char name[16];`) reproduces it.
void rejectForeignModules()
{
}
#endif

extern int loadThreadID;
extern char coreLoadingScreenRunning;
extern volatile unsigned char loadingScreenRequestExit;     // the loading thread waits for it
extern "C" int ReferThreadStatus(int id, void *info);

extern int engineDisplayDisable;
extern int drawFrameNm;
extern _texture titleloadTexCopy;
extern _texture blackoutTexCopy;
extern _texture foregrndTexCopy[2];
extern _texture scrollmapTexCopy[2];
int texNormalizedWidth(_texture *tex);
int texNormalizedHeight(_texture *tex);
void textureDrawFloat(_texture *t, float x, float y, int a, unsigned int color, float sx, float sy);
void textureDrawSuperColor(_texture *t, int x, int y, int a, unsigned int color, int x1, int y1, int x2, int y2, char flipU,
                           char flipV);

struct LinkIncluded {
    char pad[0x48];
    virtual ~LinkIncluded();
};
extern LinkIncluded player[];
extern "C" {
int sceGsSwapDBuffDc(int, int);
int sceGsSetDefDBuffDc(int, int, int, int, int, int, int);
int sceSifRebootIop(int);
int sceSifSyncIop(void);
int sceCdPowerOff(int);
int sceCdReadClock(int);
int sceLibnetHtonl(int);
double log10(double);
int sceScfGetLocalTimefromRTC(int);
int __fixsfdi(void);
int fileno(int);
int __srget(int);
}

// Never called: references the SDK and libc entry points so the linker keeps them.
void extraSrsLinkIncluder()
{
    LinkIncluded *p = player;
    delete[] p;
    sceGsSwapDBuffDc(0, 0);
    sceGsSetDefDBuffDc(0, 0, 0, 0, 0, 0, 0);
    sceSifRebootIop(0);
    sceSifSyncIop();
    sceCdPowerOff(0);
    sceCdReadClock(0);
    sceLibnetHtonl(0);
    sceLibnetHtonl(0);
    log10(0.0);
    sceScfGetLocalTimefromRTC(0);
    __fixsfdi();
    fileno(0);
    __srget(0);
}

#ifdef NONMATCHING
// NONMATCHING 155/204 aligned: the logic and frame (0x90) are retail's, with findArg inlined three times. Retail
// rebuilds the address of "--char" ($hi/$lo) in each of the first two expansions after the loop guard; ours CSEs it into one
// register hoisted above the first guard, which shifts every register after it.
extern "C" void exit(int status);
extern char D_0047AE68[];
extern char D_0047AE78[];
extern char D_0047AEA0[];
extern char D_00486778[];
extern char *raceNames[] asm("raceNames.1194");
extern int playerRace[] asm("playerRace.1193");
extern int gameDifficulty;
void playerInit(int slot, int race, char *name, signed char a, signed char b, signed char c, signed char d, char *e);

// findArg again, inlined in retail's initChars.
static inline char *findArgInline(int argc, char **argv, char *key, bool wantNext)
{
    for (int i = 1; i < argc; i++) {
        if (strcmp(key, argv[i]) == 0) {
            if (wantNext) {
                if (i < argc - 1)
                    return argv[i + 1];
                return 0;
            }
            return argv[i];
        }
    }
    return 0;
}

struct CharClassTable {
    int v[10];
};
struct CharNameTable {
    char *name[4];
};

// Picks the race of the first player from "--char <race>" ("--female" for the second sprite set) and starts the players.
void initChars(int argc, char **argv)
{
    if (netNetworkMode == 0)
        nmPlayers = 2;
    gameDifficulty = 1;
    if (findArgInline(argc, argv, D_00486778, true) != 0) {
        char *want = findArgInline(argc, argv, D_00486778, true);
        int i = 0;
        while (raceNames[i] != 0) {
            if (strcmp(want, raceNames[i]) == 0) {
                playerRace[0] = i * 2;
                if (findArgInline(argc, argv, D_0047AE68, false) != 0)
                    playerRace[0]++;
                break;
            }
            i++;
        }
        if (raceNames[i] == 0) {
            for (int k = 0; raceNames[k] != 0; k++) {
            }
            exit(-1);
        }
    }
    CharClassTable classes = *(CharClassTable *)D_0047AE78;
    CharNameTable names = *(CharNameTable *)D_0047AEA0;
    for (int p = 0; p < nmPlayers; p++)
        playerInit(p, playerRace[p], names.name[p], (signed char)classes.v[playerRace[p]], 1, -1, 0, 0);
}
#endif

// Body of the loading-screen thread: draws the title, the black bars and the two scrolling layers until asked to exit.
void loadThreadMain(void *arg)
{
    engineDisplayDisable = 4;
    while (!loadingScreenRequestExit) {
        engineFrameStart(0x80000000, true);
        textureDrawColor(&titleloadTexCopy, 0x140 - texNormalizedWidth(&titleloadTexCopy) / 2,
                         0xC2 - texNormalizedHeight(&titleloadTexCopy) / 2, 6, 0x80808080);
        textureDrawColor(&blackoutTexCopy, 0, 0xE0 - texNormalizedHeight(&blackoutTexCopy) / 2, 6, 0x80808080);
        textureDrawSuperColor(&blackoutTexCopy, 0x140, 0xE0 - texNormalizedHeight(&blackoutTexCopy) / 2, 6, 0x80808080,
                              0x141, 0, 0x282, 0x1BF, 1, 0);
        for (int i = 0; i < 2; i++) {
            int x = i * foregrndTexCopy[0].width * 2 - drawFrameNm % 0x5F0 + 0x280;
            if (x >= -foregrndTexCopy[i].width * 2 && x <= 0x280)
                textureDrawFloat(&foregrndTexCopy[i & 1], x, 0xE0 - foregrndTexCopy[0].height / 2, 6, 0x80808080, 2.0f,
                                 0.99f);
        }
        int q = drawFrameNm * 100 / 0x8C;
        int n = q / 0x280;
        for (int x = -(q % 0x280); x < 0x280; x += 0x280) {
            textureDrawFloat(&scrollmapTexCopy[n & 1], x, 0xE0 - scrollmapTexCopy[n & 1].height / 2, 6, 0x80808080, 2.0f,
                             0.99f);
            n++;
        }
        engineFrameEnd(true);
    }
    engineSetDisplayDisable(1);
}

struct Point3 {
    float x, y, z;
};
class Player {
public:
    Player(Point3 pos, short heading, int slot, int extra);
};
inline void *operator new(unsigned int size, void *place) throw() { return place; }
extern char levelName[];
extern char engineCurrentLevelName[];
extern signed char playerRecalled;
extern signed char gotPlayerStartThisLevel;
extern Point3 playerStartPos[];
extern Point3 recallPos[];
extern short playerStartYaw[];
extern char recallEnter;
extern int commEnable;
extern int coreLevelCommentTimer;
extern int coreHeadsetResetTimer;
extern struct _worldHeader *world;
extern char D_0047AAB0[];
extern char D_0047AAC0[];
extern char D_004866A0[];
extern char D_004866A8[];
extern char D_004866B0[];
extern char D_004866B8[];
extern "C" char *strcpy(char *a, const char *b);
extern "C" unsigned int strlen(const char *s);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int scePrintf(const char *fmt, ...);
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

// NONMATCHING 212/311 aligned (same size): the playerRecalled copy loop keeps a redundant entry guard (retail has none and
// jumps straight past the clear when nmPlayers <= 0), the levelName split loop addresses levelName+i+1 differently, and
// the register assignment of the player loop's pointers differs.
#ifdef NONMATCHING
// FAKEMATCH: `player` is a LinkIncluded[] in this file, so the Player array is reached through a raw alias.
extern char playerRaw[] asm("player");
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
    i = 0;
    int len = strlen(levelName);
    while (i < len && levelName[i] != '_') {
        levelName[0x51 + i] = levelName[i];
        i++;
    }
    levelName[i + 0x51] = 0;
    if (levelName[i] == '_')
        strcpy(levelName + 0xA1, &levelName[i + 1]);
    else
        levelName[0xA1] = 0;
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
        int n = nmPlayers;
        if (n > 0) {
            for (i = 0; i < n; i++) {
                playerStartPos[i].x = recallPos[i].x;
                playerStartPos[i].y = recallPos[i].y;
            }
            playerRecalled = 0;
        }
    }
    for (i = 0; i < nmPlayers; i++)
        playerStartPos[i].z = worldFindHeight(world, playerStartPos[i], 12.0f);
    scePrintf(D_0047AAC0, gamePlayersPresent);
    if (gamePlayersPresent && nmPlayers > 0) {
        for (i = 0; i < nmPlayers; i++) {
            if (i != 0 && gotPlayerStartThisLevel != 3) {
                playerStartPos[i] = objectFindEmptySpot(playerStartPos[i], 0x24, 0xE, 0);
                playerStartYaw[i] += 0x1F40;
                playerStartPos[i].z = worldFindHeight(world, playerStartPos[i], 12.0f);
            }
            scePrintf(D_004866B0, *(float *)(playerRaw + i * 0x5DB0 + 0xAC));
            if (*(float *)(playerRaw + i * 0x5DB0 + 0xAC) > 0.0f && netPlayerIsConnected(i)) {
                void *m = blockAlloc(0x580);
                if (m)
                    new (m) Player(playerStartPos[i], playerStartYaw[i], i, 0);
            }
            if (act && MC_GetAsyncMode() != 3 && !engineTaskActive(D_0047AAB0)) {
                strcpy(playerRaw + i * 0x5DB0 + 0x24, D_004866B8);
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
#endif

struct LoadThreadParam {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    char rest[0x18];
};
extern unsigned int eRandState;
extern int loadFrames;
extern int drawSizeOverEnable;
extern LoadThreadParam loadThreadParam;
extern char loadStack[];
extern char D_0047AC00[];
extern char D_0047AC10[];
extern char D_0047AC20[];
extern char D_0047AC30[];
extern char D_0047AC40[];
extern char D_0047AC50[];
extern char D_0047AC60[];
extern char D_0047AC70[];
extern char D_0047AC80[];
extern char D_0047AC90[];
extern char D_0047ACA0[];
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int CreateThread(LoadThreadParam *param);
extern "C" int StartThread(int thread, void *arg);
void *lumpLoad(char *name);
void lumpUnload(void *lump);
void drawListClear();

// Starts the loading-screen thread: loads a random loadN.lmp, copies its textures out of the lump and draws them for three
// frames so they are resident, then starts the thread that animates them.
#ifdef NONMATCHING
// FAKEMATCH: exact, with the thread's gp read by inline asm: retail's `add a2,zero,gp` is not an instruction the compiler makes, and
// textureInternalInit (cacheclear.cpp) has the same one. tools/fakematch.py refuses `asm volatile`.
inline void *getGp() { void *gp; asm volatile("add %0, $0, $28" : "=r"(gp)); return gp; }
void coreStartLoadingScreen()
{
    char name[0x50];
    void *lump;
    if (coreLoadingScreenRunning)
        return;
    loadFrames = 0;
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    sprintf(name, D_0047AC00, (eRandState >> 16) % 5);
    lump = lumpLoad(name);
    _texture *title;
    switch (language) {
    case 4:
        title = (_texture *)lumpFindResource(name, D_0047AC10);
        break;
    case 3:
        title = (_texture *)lumpFindResource(name, D_0047AC20);
        break;
    case 2:
        title = (_texture *)lumpFindResource(name, D_0047AC30);
        break;
    case 1:
        title = (_texture *)lumpFindResource(name, D_0047AC40);
        break;
    default:
        title = (_texture *)lumpFindResource(name, D_0047AC50);
        break;
    }
    _texture *scrollmap = (_texture *)lumpFindResource(name, D_0047AC60);
    _texture *scrollmapb = (_texture *)lumpFindResource(name, D_0047AC70);
    _texture *blackout = (_texture *)lumpFindResource(name, D_0047AC80);
    _texture *foregrnd = (_texture *)lumpFindResource(name, D_0047AC90);
    _texture *foregrndb = (_texture *)lumpFindResource(name, D_0047ACA0);
    drawSizeOverEnable = 0;
    engineDisplayDisable = 4;
    for (int n = 0; n < 3; n++) {
        engineFrameStart(0x80000000, true);
        textureDrawColor(title, 0, 0, 6, 0x80606060);
        textureDrawColor(scrollmap, 0, 0, 6, 0x80606060);
        textureDrawColor(scrollmapb, 0, 0, 6, 0x80606060);
        textureDrawColor(blackout, 0, 0, 6, 0x80606060);
        textureDrawColor(foregrnd, 0, 0, 6, 0x80606060);
        textureDrawColor(foregrndb, 0, 0, 6, 0x80606060);
        titleloadTexCopy = *title;
        scrollmapTexCopy[0] = *scrollmap;
        scrollmapTexCopy[1] = *scrollmapb;
        blackoutTexCopy = *blackout;
        foregrndTexCopy[0] = *foregrnd;
        foregrndTexCopy[1] = *foregrndb;
        engineFrameEnd(false);
    }
    drawSizeOverEnable = 1;
    drawListClear();
    lumpUnload(lump);
    if (loadThreadID == -1) {
        loadThreadParam.entry = loadThreadMain;
        loadThreadParam.stack = loadStack;
        loadThreadParam.stackSize = 0x2000;
        loadThreadParam.gpReg = getGp();
        loadThreadParam.initPriority = 5;
        loadThreadID = CreateThread(&loadThreadParam);
    }
    coreLoadingScreenRunning = 1;
    loadingScreenRequestExit = 0;
    StartThread(loadThreadID, 0);
}
#endif

// Asks the loading-screen thread to exit and waits until it is dormant (status 0x10).
void coreEndLoadingScreen(void)
{
    int status;
    loadingScreenRequestExit = 1;
    do {
        status = ReferThreadStatus(loadThreadID, 0);
    } while (status != 0x10);
    coreLoadingScreenRunning = 0;
}

extern Font *mediumFont;
extern Font *smallFont;
extern _texture *haloTexture1, *haloTexture2, *haloTexture3, *haloTexture4, *haloTexture5, *haloTexture6, *haloTexture7,
    *haloTexture8;
extern int worldWaterBumpSpeed;
extern char netInitState;
extern char fromSRS;
extern char coreLaunchSRS;
extern char fromSRSButEnteringGame;
extern char D_0047B048[];
extern char D_0047B058[];
extern char D_0047B068[];
extern char D_0047B078[];
extern char D_0047B088[];
extern char D_0047B098[];
extern char D_0047B0A8[];
extern char D_0047B0B8[];
extern char D_0047B0D0[];
extern char D_0047B0E0[];
extern char D_0047B0F0[];
extern char D_0047B100[];
extern char D_0047B110[];
extern char D_0047B120[];
extern char D_0047B138[];
extern char D_004867D0[];
extern char D_004867D8[];
extern char D_0047AFE8[];
extern char D_0047AFF8[];
extern char D_0047B008[];
extern char D_0047B018[];
extern char D_0047B028[];
extern char D_0047B038[];
extern "C" void __main();
extern "C" int sceSifQueryMaxFreeMemSize();
extern "C" int sceSifQueryTotalFreeMemSize();
void engineInit(float f);
void cutInitNet();
void commInitNet();
void DLG_InitNet();
void hudInitNet();
void inventoryInitNet();
void textInitNet();
void shopInitNet();
void MC_Init(int mode);
void DLG_Init();
void gameobjInit();
void gameBoot();
void gameInit();
void debugCheckForPauseMenuStart();
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void enginePrintTasks();
void *lumpLoad(char *name);
void lumpLock(int level);
void engineSetScreenColor(int r, int g, int b, int a);
void frontEndInit(int mode);
void frontEndStartInNetMenu();
void gameLoop();
void netFree(bool full);
void launchSRS();
void initChars(int argc, char **argv);
namespace item {
void picInit();
}
struct Snw9 {
    char c[9];
};

#ifdef NONMATCHING
extern "C" {
int mallinfo(void *);
int sscanf(const char *, const char *, ...);
int sceSifSearchModuleByName(const char *);
int sceSifStopModule(int, int, int, void *);
int sceSifUnloadModule(int);
int sceMcInit();
}
void *memAlloc(int size, char *tag);
void memFree(void *p);
void memSetMark(int group);
void memClearMark(int group);
void memDeleteMarked(int group);
void memScrambleFree();
void cdLoad(char *name, void *dst, int a, int b);
void engineClear();
void engineRestore();
void soundSleep();
void soundRestore(bool b);
void keyboardFree();
void keyboardRestart();
void textureFreeCacheBuffer();
void textureAllocateCacheBuffer();
void MC_Reset();
void __assert(const char *file, unsigned line, const char *expr, int x);
unsigned short *textGetString(char *key);
void ustrcpy(char *dst, unsigned short *src);
int srs_main(const char *, int *, int *, char **, int *, int *, char **, int *, bool, const char *, const char *, int);
void rejectForeignModules();
extern char coreBeenInSRS;
extern signed char enableMallocWrapper;
extern char MC_ProtectRamSlot;
extern char netInterfaceIsUp;
extern char netGameLaunchInfo[];
extern char adler32[];
extern char _srsend[];
extern char D_0047AEC8[];
extern char D_0047AEE8[];
extern char D_0047AF30[];
extern char D_0047AF50[];
extern char D_0047AF70[];
extern char D_0047AF88[];
extern char D_0047AFA0[];
extern char D_0047AFB0[];
extern char D_0047AFC0[];
extern char D_0047AFD0[];
extern char D_004866A0[];
extern char D_004867B0[];
extern char D_004867B8[];
extern char D_004867C0[];
extern char D_004867C8[];
extern void (*D_008EAB1C[])();
extern void (*D_008EAB58[])();

// NONMATCHING draft: unloads the engine, loads srs.bin into a heap block above its link address and runs srs_main with
// the launch info, then reads the peer addresses back and restores the engine. NONMATCHING 199/389 aligned (size 0x604
// vs 0x634, frame 608 vs 704): retail lays the string tables out at 0x60..0x1C0 and spins a nop delay loop after the
// peer count, which this draft omits.
void launchSRS()
{
    char b0[0x20], b1[0x20], b2[0x20], b3[0x20];
    char c0[0x20], c1[0x20], c2[0x20], c3[0x20];
    char *aList[4] = {b0, b1, b2, b3};
    char *bList[4] = {c0, c1, c2, c3};
    int cList[4];
    int dList[4];
    int mode, count, extra, ret, i, size;
    char ustr[0x40];
    char tmp[4][4];
    char mi[0x30];
    char *block;
    int mem;

    coreBeenInSRS = 1;
    lumpClear(0x32);
    coreLaunchSRS = 0;
    size = 0x400000;
    for (;;) {
        block = (char *)memAlloc(size, D_0047AEC8);
        if ((int)adler32 < (int)block)
            __assert(D_004866A0, 0x916, D_0047AEE8, 0);
        size += 0x40000;
        if ((int)_srsend < (int)block + size - 0x40000)
            break;
        memFree(block);
    }
    cdLoad(D_004867B0, adler32, 0, 0);
    engineClear();
    scePrintf(D_0047AF30, (unsigned)sceSifQueryMaxFreeMemSize() >> 10, (unsigned)sceSifQueryTotalFreeMemSize() >> 10);
    soundSleep();
    scePrintf(D_0047AF50, (unsigned)sceSifQueryMaxFreeMemSize() >> 10, (unsigned)sceSifQueryTotalFreeMemSize() >> 10);
    keyboardFree();
    textureFreeCacheBuffer();
    scePrintf(D_0047AF70, (unsigned)sceSifQueryMaxFreeMemSize() >> 10, (unsigned)sceSifQueryTotalFreeMemSize() >> 10);
    enableMallocWrapper = 1;
    memSetMark(0);
    scePrintf(D_0047AF88);
    for (void (**ctor)() = D_008EAB1C; ctor != D_008EAB58; ctor++)
        (*ctor)();
    mallinfo(mi);
    count = 4;
    extra = 0;
    mode = (netGameLaunchInfo[0] & 1) ? 1 : 2;
    ustrcpy(ustr, textGetString(netGameLaunchInfo + 0xC7));
    scePrintf(D_0047AFA0);
    ret = srs_main(netGameLaunchInfo + 7, &mode, &count, aList, dList, &extra, bList, cList, netInterfaceIsUp == 0,
                   netGameLaunchInfo + 0x87, ustr, netGameLaunchInfo[0x127]);
    scePrintf(D_004867B8);
    engineDisplayDisable = 10000;
    if (ret == 100) {
        netGameLaunchInfo[4] = count;
        for (i = 0; i < count; i++) {
            unsigned char *a = (unsigned char *)netGameLaunchInfo + 0x107 + i * 4;
            sscanf(aList[i], D_0047AFB0, &tmp[0][0], &tmp[1][0], &tmp[2][0], &tmp[3][0]);
            a[0] = tmp[0][0];
            a[1] = tmp[1][0];
            a[2] = tmp[2][0];
            a[3] = tmp[3][0];
            *(int *)(netGameLaunchInfo + 0x128 + i * 4) = dList[i];
            if (sscanf(bList[i], D_0047AFB0, &tmp[0][0], &tmp[1][0], &tmp[2][0], &tmp[3][0]) == 4)
                *(int *)(netGameLaunchInfo + 0x138 + i * 4) = cList[i];
            else
                *(int *)(netGameLaunchInfo + 0x138 + i * 4) = dList[i];
            a[0x10] = tmp[0][0];
            a[0x11] = tmp[1][0];
            a[0x12] = tmp[2][0];
            a[0x13] = tmp[3][0];
        }
    }
    scePrintf(D_004867C0);
    mem = sceSifSearchModuleByName(D_0047AFC0);
    if (mem >= 0) {
        sceSifStopModule(mem, 0, 0, mi);
        sceSifUnloadModule(mem);
    }
    scePrintf(D_004867C8);
    scePrintf(D_0047AFD0, (unsigned)sceSifQueryMaxFreeMemSize() >> 10, (unsigned)sceSifQueryTotalFreeMemSize() >> 10);
    enableMallocWrapper = 0;
    memClearMark(0);
    memDeleteMarked(0);
    memFree(block);
    memScrambleFree();
    mallinfo(mi);
    textureAllocateCacheBuffer();
    keyboardRestart();
    engineRestore();
    soundRestore(true);
    if (ret == 100) {
        MC_ProtectRamSlot = 1;
        netInterfaceIsUp = 1;
        fromSRSButEnteringGame = 1;
    } else {
        frontEndInit(0);
        rejectForeignModules();
        netInterfaceIsUp = 0;
    }
    fromSRS = 1;
    sceMcInit();
    lumpLoad(D_004867D0);
    haloTexture2 = (_texture *)lumpFindResource(D_004867D0, D_0047AFE8);
    haloTexture3 = (_texture *)lumpFindResource(D_004867D0, D_0047AFF8);
    haloTexture4 = (_texture *)lumpFindResource(D_004867D0, D_0047B008);
    haloTexture5 = (_texture *)lumpFindResource(D_004867D0, D_0047B018);
    haloTexture6 = (_texture *)lumpFindResource(D_004867D0, D_0047B028);
    haloTexture7 = (_texture *)lumpFindResource(D_004867D0, D_0047B038);
    lumpLock(0x32);
    MC_Reset();
    for (i = 3; i >= 0; i--)
        *(int *)((char *)pad + i * 0x58 + 0x54) = 0x78;
}
#endif

// NONMATCHING 230/285 aligned: retail's frame is 80 bytes (s0-s7, ours 64) and it keeps the string bases in s6/s7, so the
// register allocation of the whole body differs from the first prologue instruction on.
#ifdef NONMATCHING
// Boots the engine and the game state, shows the logos, then loops: front end, game, and the occasional trip to SRS.
int main(int argc, char **argv)
{
    int i;
    char *arg;
    engineInit(0.99999994f);
    _engineCheckStack(D_004866A0, 0xA58);
    levelName[0] = 0;
    levelName[0x51] = 0;
    cutInitNet();
    levelName[0xF2] = 0;
    commInitNet();
    DLG_InitNet();
    hudInitNet();
    inventoryInitNet();
    textInitNet();
    shopInitNet();
    item::picInit();
    MC_Init(0);
    MC_Configure();
    scePrintf(D_0047B048, (unsigned)sceSifQueryMaxFreeMemSize() >> 10, (unsigned)sceSifQueryTotalFreeMemSize() >> 10);
    DLG_Init();
    gameobjInit();
    gameBoot();
    gameInit();
    *(Snw9 *)levelName = *(Snw9 *)D_0047B058;
    levelName[0x50] = -1;
    engineAddTask(debugCheckForPauseMenuStart, 0x6E, D_0047B068, 0);
    enginePrintTasks();
    lumpLoad(D_0047B078);
    lumpLoad(D_0047B088);
    defaultFont = (Font *)lumpFindResource(D_0047B088, D_0047B098);
    mediumFont = (Font *)lumpFindResource(D_0047B088, D_0047B0A8);
    smallFont = (Font *)lumpFindResource(D_0047B088, D_0047B0B8);
    lumpLoad(D_0047B0D0);
    lumpLoad(D_0047B0E0);
    lumpLock(0x64);
    lumpLoad(D_004867D0);
    lumpLock(0x32);
    haloTexture1 = (_texture *)lumpFindResource(D_0047B0F0, D_0047B100);
    haloTexture2 = (_texture *)lumpFindResource(D_004867D0, D_0047AFE8);
    haloTexture3 = (_texture *)lumpFindResource(D_004867D0, D_0047AFF8);
    haloTexture4 = (_texture *)lumpFindResource(D_004867D0, D_0047B008);
    haloTexture5 = (_texture *)lumpFindResource(D_004867D0, D_0047B018);
    haloTexture6 = (_texture *)lumpFindResource(D_004867D0, D_0047B028);
    haloTexture7 = (_texture *)lumpFindResource(D_004867D0, D_0047B038);
    haloTexture8 = (_texture *)lumpFindResource(D_004867D0, D_0047B110);
    engineSetScreenColor(-0x80, -0x80, -0x80, 0);
    engineDisplayDisable = 4;
    simpleDrawLoop(displaySOELogo);
    engineDisplayDisable = 4;
    if (!skipIntro) {
        engineSetScreenColor(-0x80, -0x80, -0x80, 0);
        simpleDrawLoop(displaySBLogoScreen);
    }
    MC_Configure();
    simpleDrawLoop(mcProcess);
    engineDisplayDisable = 5;
    if (pad[0].buttons == 0x400E)
        worldWaterBumpSpeed = 1;
    arg = 0;
    for (i = 1; i < argc; i++) {
        if (strcmp(D_004867D8, argv[i]) == 0) {
            arg = argv[i + 1];
            break;
        }
    }
    if (arg)
        netNetworkMode = 1;
    scePrintf(D_0047B120, (unsigned)sceSifQueryMaxFreeMemSize() >> 10, (unsigned)sceSifQueryTotalFreeMemSize() >> 10);
    _engineCheckStack(D_004866A0, 0xB86);
    initChars(argc, argv);
    for (;;) {
        gameInit();
        lumpClear(5);
        arg = 0;
        for (i = 1; i < argc; i++) {
            if (strcmp(D_0047B138, argv[i]) == 0) {
                arg = argv[i + 1];
                break;
            }
        }
        if (arg)
            frontEndInit(0);
        if (!netNetworkMode) {
            frontEndInit(0);
            if (fromSRSButEnteringGame)
                fromSRSButEnteringGame = 0;
            else if (fromSRS) {
                frontEndStartInNetMenu();
                fromSRS = 0;
            }
        }
        gameLoop();
        if (netInitState)
            netFree(false);
        if (coreLaunchSRS)
            launchSRS();
    }
}
#endif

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
extern unsigned char loadingScreenRequestExit;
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

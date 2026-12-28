// gameLoop (unit main/startNewWorld), on its own.
#define CAMERA_RESET            // Camera::Reset in net.h
#include "player.h"
#include "net.h"
#include "resource.h"
#include "texture.h"

struct GamestateInit {
    char *name;                 // 0x00: the state the scripts start in, 0 = none
    int value;                  // 0x04
};

extern "C" {
int strcmp(const char *a, const char *b);
void scePrintf(const char *fmt, ...);
unsigned int sceSifQueryMaxFreeMemSize();
unsigned int sceSifQueryTotalFreeMemSize();
int ReferThreadStatus(int id, void *info);
}

void gameInit();
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void worldRunWaterTask();
void gameSetObjectVis();
void plotRouteTask();
void gameMiscTaskSync();
void textMessageProcess();
void textMessageDraw();
void commProcess();
void inventoryInit();
void engineSetDisplayDisable(int mode);
void lightVU0StoppedProcessing();
void scriptSetGameState(char *name, int value);
int DLG_Active();
void playerPlaySound(int who, int sound);
int engineTaskActive(char *name);
int MC_Busy();
int mcProcessKick();
void subDrawLoop(int (*callback)());
void simpleDrawLoop(int (*callback)());
void netWaitForPeersToCatchUp();
void netInit();
void netStartNetworkGameInit();
int netStartNetworkGameFrame();
void netStart();
int MC_GetAsyncMode();
void _engineCheckStack(const char *file, int line);
void startNewWorld();
void enginePushBorderColor(unsigned int color);
void enginePopBorderColor();
void scriptRun();
void netStartLevel();
void enumerateAlivePlayers();
void gameDrawWorld();
void cutRunFrame(bool draw);
void cdProcess();
void texProcessLoad(int n);
void texProcessDecompress();
int texIsLoading();
int texIsDecompressing();
void netGameStep(bool a, bool b);
void netClearContact();
int netInContact();
void shopStart(int player, int a, int kind);
void P_Clear();
void drawListClear();
void engineSetScreenColor(int r, int g, int b, int a);
void *lumpQuery(char *name);
LumpEntry *lumpFindByType(void *lump, char *type, int n);
void textureInitTexture(_texture *t);
void engineLoadEnvTex(_texture *t);
void engineFrameStart(unsigned int clearColor, bool wait);
void lumpCheck();
int engineGetAIStepCount();
void padProcess();
void coreGameStep(int n, int unused);
void engineRunTasks(int a, int b);
void engineSetBlur(int v);
void engineSetVideoMode(bool full);
void runMusic();
void soundFrame();
void animFrame();
namespace item {
void picProcess();
}
void engineFrameEnd(bool wait);
void scriptSetScript(void *script);
void gameClear(int mode);
void soundResetStream(int stream);
void lumpClear(int level);
void playerDeallocateArmorCaches();
void debugClearStartMenu();
void frontEndInit(int mode);

extern int frameNm;
extern int drawFrameNm;
extern unsigned int eRandState;
extern unsigned int syncRandState;
extern char netNetworkMode;
extern char levelName[];
extern char supersampleMode;
extern int gameBailFromGameLoop;
extern float coreInterfaceBrightness[4];
extern float coreInterfaceFadeUpVal[4];
extern GamestateInit superGamestateInit;
extern int coreLevelCommentTimer;
extern char cutMode;
extern int gamePause;
extern char interfaceOn;
extern int gamePlayersPresent;
extern int coreHeadsetResetTimer;
extern int commEnable;
extern char MC_KickProtect;
extern char netBroadCastStart;
extern char playerRecalled;
extern char recallEnter;
extern int musicTimer asm("musicTimer_004866C4");   // static in the unit
extern int netIsUp asm("initialized.1161");         // static in the function
extern int decompCount asm("decompCount.1162");     // static in the function
extern char MC_SavingOrLoading;
extern char MC_FrontEndImport;
extern char particlesPaused;
extern char worldDrawEnable;
extern char gameCreatureThinkSpinner;
extern int coreLoading;
extern int coreLoadingStart;
extern volatile unsigned char loadingScreenRequestExit;     // the loading thread waits for it
extern int loadThreadID;
extern char coreLoadingScreenRunning;
extern int coreSwitchScene;
extern int coreSwitchSceneStart;
extern unsigned int coreClearColor;
extern int engineLastAITime;
extern int engineFullFrameMode;
extern int netTrouble;
extern int engineDisplayDisable;
extern int bossMeterCurrent;
extern int bossMeterAlpha;
extern char cheatOn;

extern char D_004866A0[];       // "core.cc"
extern char D_00486708[];       // "a\n"
extern char D_00486710[];       // "b\n"
extern char D_00486718[];       // "c\n"
extern char D_00486720[];       // "d\n"
extern char D_00486728[];       // "elfhub"
extern char D_00486730[];       // "elfhubn"
extern char D_00486738[];       // "airhub"
extern char D_00486740[];       // "env.lmp"
extern char D_00486748[];       // "etex"
extern char D_0047ACD0[];       // "runwater"
extern char D_0047ACE0[];       // "gameSetObjectVis"
extern char D_0047ACF8[];       // "plotroute"
extern char D_0047AD08[];       // "gameMiscSync"
extern char D_0047AD18[];       // "textMessageProcess"
extern char D_0047AD30[];       // "textMessageDraw"
extern char D_0047AD40[];       // "commProcess"
extern char D_0047AD50[];       // "frontend"
extern char D_0047AD60[];       // "to level %s\n"
extern char D_0047AD70[];       // "kelethin"
extern char D_0047AD80[];       // "gnomehub"
extern char D_0047AD90[];       // "beachhub"
extern char D_0047ADA0[];       // "preLevelStart %dk %dk\n"
extern char D_0047ADB8[];       // "still running %d min\n"

inline unsigned int randomNumber()
{
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    return eRandState >> 16;
}

// Complete and identical to retail with this inline assembly: outside a network game retail seeds its two random number
// generators from the cycle counter (two `mfc0 $9`), and that instruction has no C++ form.
#ifdef NONMATCHING
inline unsigned int cycleCount()
{
    unsigned int count;
    __asm__ volatile("mfc0 %0,$9" : "=r"(count));
    return count;
}

#define T0_COUNT (*(volatile int *)0x10000000)

inline void endLoadingScreen()
{
    int status;
    loadingScreenRequestExit = 1;
    do {
        status = ReferThreadStatus(loadThreadID, 0);
    } while (status != 0x10);
    coreLoadingScreenRunning = 0;
}

// Runs the game until something asks to leave it: loads the level that levelName names, steps the game and draws, once a frame.
void gameLoop()
{
    frameNm = 0;
    if (netNetworkMode) {
        eRandState = 0;
    } else {
        eRandState = cycleCount();
        syncRandState = cycleCount();
    }
    levelName[0x51] = 0;
    levelName[0xF2] = 0;
    gameInit();
    engineAddTask(worldRunWaterTask, 0, D_0047ACD0, 2);
    inventoryInit();
    supersampleMode = 1;
    engineSetDisplayDisable(1);
    gameBailFromGameLoop = 0;
    lightVU0StoppedProcessing();
    coreInterfaceBrightness[0] = 1.0f;
    coreInterfaceBrightness[1] = 1.0f;
    engineAddTask(gameSetObjectVis, 0, D_0047ACE0, 0);
    engineAddTask(plotRouteTask, 1000, D_0047ACF8, 0);
    engineAddTask(gameMiscTaskSync, 1, D_0047AD08, 0);
    engineAddTask(textMessageProcess, 123, D_0047AD18, 0);
    engineAddTask(textMessageDraw, 125, D_0047AD30, 1);
    engineAddTask(commProcess, 124, D_0047AD40, 0);
    if (superGamestateInit.name) {
        scriptSetGameState(superGamestateInit.name, superGamestateInit.value);
        superGamestateInit.name = 0;
    }

    while (!gameBailFromGameLoop) {
        if (coreLevelCommentTimer > 0 && !cutMode && !gamePause && !interfaceOn && !DLG_Active()) {
            if (--coreLevelCommentTimer == 1) {
                if (nmPlayers > 0)
                    playerPlaySound((int)randomNumber() % nmPlayers, 2);
            }
        }
        if (levelName[0] && gamePlayersPresent && !engineTaskActive(D_0047AD50) && nmPlayers > 0 && !MC_Busy()) {
            int alive = 0;
            for (int i = 0; i < nmPlayers; i++) {
                if (player[i].hp > 0.0f)
                    alive = 1;
            }
            if (!alive)
                levelName[0] = 0;
        }
        if (coreHeadsetResetTimer) {
            coreHeadsetResetTimer--;
            if (coreHeadsetResetTimer == 0)
                commEnable = 1;
        }

        if (levelName[0]) {
            if (netNetworkMode && MC_KickProtect)
                subDrawLoop(mcProcessKick);
            if (netNetworkMode)
                netWaitForPeersToCatchUp();
            frameNm = 0;
            scePrintf(D_0047AD60, levelName);
            if (netNetworkMode && netBroadCastStart) {
                if (!netIsUp) {
                    netIsUp = 1;
                    netInit();
                    netStartNetworkGameInit();
                    simpleDrawLoop(netStartNetworkGameFrame);
                    netStart();
                }
            }
            if (!playerRecalled && !recallEnter)
                musicTimer = 60;
            engineSetDisplayDisable(1);
            if (!MC_SavingOrLoading && (MC_GetAsyncMode() != 7 || MC_FrontEndImport))
                gameCam->Reset(1, 0);
            particlesPaused = 0;
            worldDrawEnable = 0;
            gameCreatureThinkSpinner = 0;
            _engineCheckStack(D_004866A0, 0x666);
            startNewWorld();
            enginePushBorderColor(0xFF);
            _engineCheckStack(D_004866A0, 0x671);
            scePrintf(D_00486708);
            coreLoading = 10;
            coreLoadingStart = drawFrameNm;
            scePrintf(D_00486710);
            scriptRun();
            scePrintf(D_00486718);
            _engineCheckStack(D_004866A0, 0x6A4);
            if (netNetworkMode)
                netStartLevel();
            enginePushBorderColor(0xFFFF);
            while (coreLoading) {
                enumerateAlivePlayers();
                if (gameCam)
                    gameCam->Update();
                gameDrawWorld();
                if (cutMode)
                    cutRunFrame(true);
                cdProcess();
                texProcessLoad(-1);
                T0_COUNT = 0;
                texProcessDecompress();
                if (!texIsLoading())
                    coreLoading--;
                else
                    coreLoading = 10;
                for (int i = 0; i < nmPlayers; i++) {
                    if (player[i].creature && ((Player *)player[i].creature)->preCacheArmor()) {
                        if (coreLoading < 3)
                            coreLoading = 3;
                    }
                }
                if (drawFrameNm - coreLoadingStart > 300)
                    coreLoading = 0;
            }
            enginePopBorderColor();
            enginePopBorderColor();
            enginePushBorderColor(0xFF00);
            _engineCheckStack(D_004866A0, 0x6CD);
            scePrintf(D_00486720);
            if (netNetworkMode) {
                netGameStep(true, false);
                netClearContact();
                int last = drawFrameNm;
                while (!netInContact()) {
                    if (drawFrameNm != last) {
                        last = drawFrameNm;
                        netGameStep(true, true);
                    }
                    if (netTrouble > 600)
                        break;
                }
            }
            if (strcmp(D_0047AD70, levelName + 0x51) == 0)
                shopStart(0, 1, 1);
            else if (strcmp(D_0047AD80, levelName + 0x51) == 0)
                shopStart(0, 1, 2);
            else if (strcmp(D_0047AD90, levelName + 0x51) == 0)
                shopStart(0, 1, 3);
            else if (strcmp(D_00486728, levelName + 0x51) == 0 || strcmp(D_00486730, levelName + 0x51) == 0)
                shopStart(0, 1, 4);
            else if (strcmp(D_00486738, levelName + 0x51) == 0)
                shopStart(0, 1, 5);
            endLoadingScreen();
            P_Clear();
            drawListClear();
            engineSetDisplayDisable(6);
            engineSetScreenColor(-128, -128, -128, 0);
            worldDrawEnable = 1;
            if (lumpQuery(D_00486740)) {
                _texture *env = (_texture *)lumpFindByType(lumpQuery(D_00486740), D_00486748, 0)->offset;
                textureInitTexture(env);
                engineLoadEnvTex(env);
            }
            frameNm = 0;
            _engineCheckStack(D_004866A0, 0x700);
            unsigned int most = sceSifQueryMaxFreeMemSize() >> 10;
            unsigned int total = sceSifQueryTotalFreeMemSize() >> 10;
            scePrintf(D_0047ADA0, most, total);
            enginePopBorderColor();
        }

        engineFrameStart((interfaceOn || coreLoading || coreSwitchScene) ? 0x80000000 : coreClearColor, false);
        lumpCheck();
        int start = T0_COUNT;
        int steps = engineGetAIStepCount();
        if (steps > 2)
            steps = 2;
        if (netNetworkMode) {
            netGameStep(false, false);
        } else {
            padProcess();
            coreGameStep(steps, 0);
        }
        engineLastAITime = T0_COUNT - start;
        engineRunTasks(0, 1);
        if (coreSwitchScene) {
            if (!texIsLoading()) {
                coreSwitchScene--;
                engineSetBlur(0x40);
            }
            if (drawFrameNm - coreSwitchSceneStart > 420) {
                coreSwitchScene = 0;
                engineSetBlur(0x40);
            }
            drawListClear();
        } else if (texIsDecompressing()) {
            if (decompCount++ > 20) {
                if (!engineFullFrameMode)
                    engineSetVideoMode(true);
            }
        } else {
            decompCount = 0;
        }
        runMusic();
        soundFrame();
        animFrame();
        cdProcess();
        texProcessLoad(-1);
        item::picProcess();
        texProcessDecompress();
        if (drawFrameNm % 600 == 0)
            scePrintf(D_0047ADB8, drawFrameNm / 3600);
        if (coreLoading) {
            if (!texIsLoading())
                coreLoading--;
            else
                coreLoading = 10;
            if (drawFrameNm - coreLoadingStart > 420)
                coreLoading = 0;
            if (drawFrameNm > 2) {
                drawListClear();
                if (!coreLoading) {
                    engineSetScreenColor(-128, -128, -128, 0);
                    engineDisplayDisable = 0;
                }
            }
        }
        engineFrameEnd(false);
        for (int i = 0; i < 4; i++) {
            if (coreInterfaceBrightness[i] > 1.0f)
                coreInterfaceBrightness[i] = (coreInterfaceBrightness[i] - 1.0f) * 0.8f + 1.0f;
            if (coreInterfaceFadeUpVal[i] < 1.0f) {
                coreInterfaceFadeUpVal[i] += 0.12f;
                if (coreInterfaceFadeUpVal[i] > 1.0f)
                    coreInterfaceFadeUpVal[i] = 1.0f;
            }
        }
    }

    engineDisplayDisable = 2;
    bossMeterCurrent = 0;
    bossMeterAlpha = 0;
    engineSetDisplayDisable(1);
    cheatOn = 0;
    scriptSetScript(0);
    gameClear(1);
    soundResetStream(0);
    soundResetStream(1);
    soundResetStream(2);
    lumpClear(10);
    playerDeallocateArmorCaches();
    debugClearStartMenu();
    particlesPaused = 0;
    gamePause = 0;
    world = 0;
    if (gameBailFromGameLoop == 101)
        frontEndInit(1);
}
#endif

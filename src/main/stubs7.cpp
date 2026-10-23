// Small functions of 6-9 instructions: amx native wrappers, one-call thunks, gp-relative setters.
#include "resource.h"

struct __amx;
class Creature;

struct PlayerSlot {
    char pad000[0x54];
    int race;                   // 0x54
    char pad058[0x5DB0 - 0x58];
};
extern PlayerSlot player[];
extern int activePlayer;

extern int gameControlPaused;
extern int gameControlDontResetPause;
extern int gameBailFromGameLoop;
extern signed char padIndexMap[4];
extern char texturesAreLoading;
extern char texturesAreDecompressing;
extern char textureUncompBufferLocked;
extern float shadowBrightness;
extern float globalShadowBrightness;
extern int endDrawSemaphore;
extern int decompressThreadid;
extern char *poolOffset;
extern int typeToResource[10];
extern int restrictChars;
extern float farClip;
extern int compositeAlpha;
extern int compositeR;
extern int compositeG;
extern int compositeB;
extern int fadeDownVal;
extern int optionsShowing;
extern int realDlgPos;
extern int dialogMutex;
extern void *curDlg;
extern void *dialogCreature;
extern char *dialogLumpName;
extern int asyncMode;
extern int oldAsyncMode;
extern int syncState;
extern int queueStart;
extern int queueEnd;
extern int clearBytes;
extern int checkResults;
extern int disableSoundPlaying;
extern char ramSlot[];
extern char tempPlayerStruct[];
extern ResourceMap globalDialogDir;

extern "C" int WaitSema(int sema);
extern "C" int TerminateThread(int thread);

int MC_SaveConfigSilent(int a, int b);
void soundFadeStream(int a);
int MC_GetAsyncMode();
void hudResetFadeScreen(int a);
int hudFadeScreen(int a);
void gameDeathStart(int a);
void playerSelectionSetup();
void playerSelectionStart();
void worldSetFarClip(float f);
void initNoiseTable();
void textureLockCacheBuffer();
void DLG_ForceMutexRelease();
void cutRunFrame(bool b);
void resetQuickLoad();
void loadRamSlot();
void newMode(int mode, int keep);
extern char D_0046C530[];
struct screenStruct {
    int f[17];
};
class item {
public:
    struct description;
    struct list {
        char pad000[0x1200];
        int count;              // 0x1200
    };
};

int amxPauseGameControl(__amx *amx, int *params)
{
    gameControlPaused = params[1];
    gameControlDontResetPause = 1;
    return 0;
}

int amxLeaveGame(__amx *amx, int *params)
{
    if (params[1])
        gameBailFromGameLoop = 0x65;
    else
        gameBailFromGameLoop = 1;
    return 0;
}

int amxEndGame(__amx *amx, int *params)
{
    MC_SaveConfigSilent(0, 1);
    return 0;
}

int amxForceMutexRelease(__amx *amx, int *params)
{
    DLG_ForceMutexRelease();
    return 0;
}

int amxEndMusic(__amx *amx, int *params)
{
    soundFadeStream(0);
    return 0;
}

int amxSaveDone(__amx *amx, int *params) { return MC_GetAsyncMode() == -1; }

int amxHudResetFadeScreen(__amx *amx, int *params)
{
    hudResetFadeScreen(params[1]);
    return 0;
}

int amxHudFadeScreen(__amx *amx, int *params) { return hudFadeScreen(params[1]); }

int amxLoadCheckPoint(__amx *amx, int *params)
{
    gameDeathStart(0);
    return 0;
}

int amxSetupPlayerSel(__amx *amx, int *params)
{
    playerSelectionSetup();
    return 0;
}

int amxStartPlayerSel(__amx *amx, int *params)
{
    playerSelectionStart();
    return 0;
}

int amxSetFarClip(__amx *amx, int *params)
{
    worldSetFarClip((float)params[1]);
    return 0;
}

int amxActivePlayerIsDwarf(__amx *amx, int *params) { return player[activePlayer].race == 0; }

int texIsLoading() { return texturesAreDecompressing || texturesAreLoading; }
void drawWaitFinished() { WaitSema(endDrawSemaphore); }

void textureLockCacheBufferImmediate()
{
    textureUncompBufferLocked = 100;
    return textureLockCacheBuffer();
}

void padChangeIndex(int a, int b)
{
    signed char t = padIndexMap[b];
    padIndexMap[b] = padIndexMap[a];
    padIndexMap[a] = t;
}

void modelSetGlobalShadowBrightness(float f)
{
    f *= 0.25f;
    globalShadowBrightness = f;
    shadowBrightness = f;
}

void texTerminateThread() { TerminateThread(decompressThreadid); }
void emathInit() { initNoiseTable(); }
char *objectSaveGetFromStringPool(int i)
{
    char *r = 0;
    if (i >= 0)
        r = poolOffset + i;
    return r;
}
void cutRunFrameTask() { cutRunFrame(false); }
void MC_GetReadyForMainMenu() { resetQuickLoad(); }
void MC_LoadRamSlot() { loadRamSlot(); }
void gameInitGlobalSounds() { lumpLoad(D_0046C530); }
int shopItemInList(int id, item::description *d, item::list *l)
{
    int r = 0;
    if (!(l->count > 0))
        r = -1;
    return r;
}

void soundDisable(float f) { disableSoundPlaying = (int)(f * 60.0f); }
void *soundGetGlobalDialogDir() { return globalDialogDir.get(); }

void newMode(int mode, int keep)
{
    if (keep == 0)
        oldAsyncMode = asyncMode;
    asyncMode = mode;
    syncState = 0;
}

void forceGoodCard(int keep)
{
    newMode(6, keep);
    syncState = 0;
}

void MCA_Reset()
{
    queueEnd = 0;
    clearBytes = -1;
    queueStart = 0;
    checkResults = 0;
}

void fontRestrict(int c)
{
    if (c == -1)
        restrictChars = 100000;
    else
        restrictChars = c;
}

void worldSetFarClip(float f)
{
    if (f > 1800.0f)
        f = 1800.0f;
    farClip = f;
}

void engineSetBlur(int v)
{
    int a = 128 - v;
    if (a < compositeAlpha)
        compositeAlpha = a;
    else
        compositeAlpha = compositeAlpha;
}

void engineSetScreenColor(int r, int g, int b, int a)
{
    compositeR = r + 128;
    compositeG = g + 128;
    compositeB = b + 128;
}

int playerIsRacePlayable(int race) { return typeToResource[race] != 0; }

void hudResetFadeScreen(int a)
{
    if (a == 0)
        fadeDownVal = 0;
    else
        fadeDownVal = 128;
}

int DLG_SetMutex()
{
    if (dialogMutex != 0)
        return -1;
    dialogMutex = 1;
    return 0;
}

int DLG_WaitingAt(int pos)
{
    int r = 0;
    if (optionsShowing)
        r = pos == realDlgPos;
    return r;
}

void setExtraParams(Creature *c, char *lump)
{
    if (curDlg == 0) {
        dialogCreature = c;
        dialogLumpName = lump;
    }
}

void *MC_GetRamSlot(int *size)
{
    if (size)
        *size = 0xB29C8;
    return ramSlot;
}

void *MC_GetTempPlayerStorage(int i) { return tempPlayerStruct + i * 0x5DB0; }

void resetMenu(screenStruct *s)
{
    s->f[9] = 0;
    s->f[10] = 0;
    s->f[6] = 0;
    s->f[7] = 0;
    s->f[15] = 0;
    s->f[16] = 0;
    s->f[5] = 0;
}

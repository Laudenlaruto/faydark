// One-line accessors, setters and empty stubs scattered over the executable. They move into their own units
// as those units are decompiled.
struct __amx;
struct AnimationState;
struct Point3;
struct P_Particle;
class GameObject;

struct _texture {
    short width;                // 0x00
    short height;               // 0x02
};

// --- Pawn natives (amx*) ---
extern char netNetworkMode;
extern int nmPlayersAlive;
extern int nmPlayers;
extern int shopRunning;
extern int gamePause;
extern int gameLevelLoading;
extern int gameRecallInhibit;

int amxNetworkMode(__amx *amx, int *params) { return netNetworkMode; }
int amxPlayersAlive(__amx *amx, int *params) { return nmPlayersAlive; }
int amxPrintVal(__amx *amx, int *params) { return 0; }
int amxGetNumPlayers(__amx *amx, int *params) { return nmPlayers; }
int amxShopRunning(__amx *amx, int *params) { return shopRunning; }
int amxActivePlayerIsElf(__amx *amx, int *params) { return 0; }
int amxGamePaused(__amx *amx, int *params) { return gamePause; }
int amxLevelLoading(__amx *amx, int *params) { return gameLevelLoading; }
int amxEndGauntlet(__amx *amx, int *params) { return 0; }
int amxGetSaveInhibit(__amx *amx, int *params) { return gameRecallInhibit; }

// --- engine / net ---
extern int localPredictedPlayer;
extern char isModem;
extern GameObject *(*userCreateByNameFunction)(char *, Point3, short, char **);
extern int (*userFilterFunction)(char *);
extern void (*specialHandler)(int, Point3);

void drawDumpLog() {}
void animInitState(AnimationState *a) { *((char *)a + 4) = 0; }
void animSetSpecialSoundHandler(void (*f)(int, Point3)) { specialHandler = f; }
void objectSetCreateByNameFunction(GameObject *(*f)(char *, Point3, short, char **)) { userCreateByNameFunction = f; }
void objectSetFilterFunction(int (*f)(char *)) { userFilterFunction = f; }
void netStartLevel() { localPredictedPlayer = 0; }
int netGetPlayersMachine(int player) { return player; }
int netIsModem() { return isModem; }

// --- textures / models / world ---
extern int nmAlwaysPages;
extern char texturesAreDecompressing;
extern char modelDrawFade;
extern float modelShadowScale;
extern char routeEnable;
extern char halfFrustumMode;
extern _texture *lightHaloTexture;
extern char startMenuState_004841C8;

void texClearAlwaysLoadedPages() { nmAlwaysPages = 0; }
int texIsDecompressing() { return texturesAreDecompressing; }
int texNormalizedWidth(_texture *t) { return t->width; }
int texNormalizedHeight(_texture *t) { return t->height; }
void modelSetFade(char fade) { modelDrawFade = fade; }
void modelSetShadowScale(float scale) { modelShadowScale = scale; }
void worldPlotRouteSetEnable(int enable) { routeEnable = enable; }
void worldSetHalfFrustumMode(int mode) { halfFrustumMode = mode; }
void worldSetLightHaloTexture(_texture *t) { lightHaloTexture = t; }
int debugStartMenuIsOn() { return startMenuState_004841C8; }
int ReportParticleEmitterTweekValues() { return 1; }
int CopyParticleEmitterValues() { return 1; }
int DynamicLightReportTweekValues() { return 1; }
int CopyDynamicLightValues() { return 1; }
void P_Push() {}
void P_Pop() {}
void P_GetTerminatePosition(P_Particle *p, Point3 *out) {}
void P_DrawTrail(int trail) {}

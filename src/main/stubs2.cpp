// More one-line accessors (Camera, Vehicle, ...); they move into their units as those are decompiled.

struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(float a, float b, float c) : x(a), y(b), z(c) {}
};

class Camera {
public:
    char pad00[0x18];
    Point3 lastTarget;          // 0x18
    char pad24[0x34 - 0x24];
    int mode;                   // 0x34
    char pad38[0x54 - 0x38];
    int toggle;                 // 0x54
    char pad58[0x68 - 0x58];
    short yaw;                  // 0x68
    short pitch;                // 0x6A
    short pitchAtLevel[16];     // 0x6C
    float zoomDistance;         // 0x8C
    char pad90[0xA4 - 0x90];
    float maxHeight;            // 0xA4
    char padA8[0xC8 - 0xA8];
    float playerScale;          // 0xC8
    char padCC[0x161 - 0xCC];
    char targetNum;             // 0x161
    char pad162[0x16C - 0x162];
    char noTargetUpdates;       // 0x16C
    char cutWasActive;          // 0x16D

    void SetMode(int mode);
    void SetCutWasActive();
    void SetPitchAtLevel(int level, int p);
    Point3 GetLastTarget();
    void GetSaveFootPrint();
    void Save(char *buf);
    void SetYaw(int v);
    void SetPitch(int v);
    void SetMaxHeight(float v);
    void SetNoTargetUpdates(int v);
    int GetYaw();
    int GetPitch();
    float GetZoomDistance();
    int GetToggle();
    int GetMode();
    int GetTargetNum();
    void playerCountChanged();
};

void Camera::playerCountChanged() { playerScale = 1.0f; }

void Camera::SetCutWasActive() { cutWasActive = 5; }

void Camera::SetPitchAtLevel(int level, int p)
{
    pitchAtLevel[level] = p;
    if (level == toggle)
        pitch = p;
}

Point3 Camera::GetLastTarget() { return lastTarget; }

void Camera::GetSaveFootPrint()
{
    char buf[0x4000];
    Save(buf);
}

void Camera::SetYaw(int v) { yaw = v; }
void Camera::SetPitch(int v) { pitch = v; }
void Camera::SetMaxHeight(float v) { maxHeight = v; }
void Camera::SetNoTargetUpdates(int v) { noTargetUpdates = v; }
int Camera::GetYaw() { return yaw; }
int Camera::GetPitch() { return pitch; }
float Camera::GetZoomDistance() { return zoomDistance; }
int Camera::GetToggle() { return toggle; }
int Camera::GetMode() { return mode; }
int Camera::GetTargetNum() { return targetNum; }

class FireBomblet {
public:
    char pad000[0x9C];
    char hold;                  // 0x9C
    char pad9D[0xAC - 0x9D];
    int owner;                  // 0xAC

    void detach();
    void setHold(int v);
};

void FireBomblet::detach() { owner = 0; }
void FireBomblet::setHold(int v) { hold = v; }

class LavaTractor {
public:
    void eventCollisionGround();
};

void LavaTractor::eventCollisionGround() {}

extern int playerSelRunning;
extern int jumping;
extern int engineDisplayDisable;
extern int musicTimer_004866C4;
extern int musicTimer_00484F0C;
extern int dialogMutex;
extern short infoMessageTimer;
extern int asyncMode;
extern int curAct;
extern int progress;
extern float worldDifficulty;

void skirmishInit() {}
void randomMonsters(char *name, int count, float a, float b) {}
void skirmishHeartBeat() {}
void engineSetDisplayDisable(int v) { engineDisplayDisable = v; }
void enginePushBorderColor(unsigned color) {}
void enginePopBorderColor() {}
void coreSetMusicTimer(int v) { musicTimer_004866C4 = v; }
void gameSetMusicTimer(int v) { musicTimer_00484F0C = v; }
int CopyValues() { return 1; }
int ReportTweekValues() { return 1; }
void soundLoadSRS(char *name) {}
int DLG_CheckMutex() { return dialogMutex; }
void DLG_ForceMutexRelease() { dialogMutex = 0; }
void playerDrawTargettingLine(int player) {}
void playerPrintPaperDoll(int player) {}
void hudClearInfoMessage() { infoMessageTimer = 0; }
void netWaitCallBack(unsigned char *buf, int n) {}
int MC_GetAsyncMode() { return asyncMode; }
int MC_GetCurAct() { return curAct; }
void startProgress() { progress = 0; }
float gameDifficultyScale() { return worldDifficulty; }
void _shopCheck(int item) {}
void shopInit() {}
int shopNumItemsInGrid(int a, int b, int c) { return 0; }

void gameLineDebugDraw() {}
int getSummaryGapWrap() { return 0x29; }
int playerSelectionRunning() { return playerSelRunning; }
void init();
void playerSelectionSetup() { init(); }

struct PlayerSelectInfo {
    char pad[0x20];
    char skin;
    char pad21[8];
};
extern PlayerSelectInfo playerSelectInfo[];
extern int curPlayer;
extern int selectMode;
extern int lockAlpha;
extern int flareAlpha_00486D3C;
extern float delta;
void initPosition(int, int);

struct LookObj {
    char pad00[0x10];
    Point3 pos;
    char pad1c[0x38 - 0x1C];
    short heading;
    char pad3a[0x420 - 0x3A];
    void *bodyVif;              // 0x420
    void *bodyTex;              // 0x424
};
extern Point3 worldCameraPos;
extern LookObj *targetObjs[];
int iatan2(float y, float x);

void npcLookAtCamera()
{
    for (int i = 0; i < 10; i++) {
        LookObj *o = targetObjs[i];
        Point3 d;
        Point3 *q = &o->pos;
        d.x = q->x - worldCameraPos.x;
        d.y = q->y - worldCameraPos.y;
        d.z = q->z - worldCameraPos.z;
        o->heading = -0x4000 - iatan2(d.x, d.y);
    }
}

struct SoundLumpName {
    char c[11];
};
extern SoundLumpName D_00476198; // "interfac.lmp"
extern SoundLumpName D_004761A8; // "sel_fr.lmp"
extern SoundLumpName D_004761B8; // "sel_ge.lmp"
extern SoundLumpName D_004761C8; // "sel_en.lmp"
extern SoundLumpName playerSelectSoundLump;
extern char D_004761D8[]; // "playerSelection"
extern char firstTime_00486D88;
extern char language;
extern Camera *gameCam;
void hudResetFadeScreen(int a);
int hudFadeScreen(int a);
void *lumpLoad(char *name);
void lightPushSceneLights(Point3 dir, int r, int g, int b, int a, int ar, int ag, int ab, int aa, int level);
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void playerSelectionTask();

void playerSelectionStart()
{
    firstTime_00486D88 = 1;
    hudResetFadeScreen(1);
    hudFadeScreen(0);
    gameCam->SetMode(0);
    Point3 dir(0.0f, 0.0f, -1.0f);
    lightPushSceneLights(dir, 0x80, 0, 0, 0x80, 0, 0, 0, 0, 0x80);
    lumpLoad((char *)&D_00476198);
    if (language == 3)
        playerSelectSoundLump = D_004761A8;
    else if (language == 4)
        playerSelectSoundLump = D_004761B8;
    else
        playerSelectSoundLump = D_004761C8;
    lumpLoad((char *)&playerSelectSoundLump);
    engineAddTask(playerSelectionTask, 9, D_004761D8, 1);
    playerSelRunning = 1;
}

extern Point3 startPos;
extern Point3 endPos;
extern int jumpGateTime;

// Starts a jump: it begins at the camera and ends 90 above the camera's last target.
void initJumpEffect()
{
    Point3 r;
    Point3 *dst = &endPos;
    Point3 *o;
    startPos = worldCameraPos;
    jumpGateTime = 0;
    Point3 out = gameCam->GetLastTarget();
    Point3 *p = &out;
    Point3 off;
    o = &off;
    o->y = o->x = 0.0f;
    o->z = 90.0f;
    r.x = p->x + o->x;
    r.y = p->y;
    r.z = p->z + o->z;
    *dst = r;
}

struct NamePadExtras {
    unsigned char c[29];
};
extern NamePadExtras D_00476848; // punctuation offered after the letters and digits
extern int nameGridCount;
extern int nameGridW;
extern unsigned char fontGrid[];

void initNamePad()
{
    NamePadExtras extras = D_00476848;
    nameGridCount = 0;
    for (int i = 0; i < 26; i++)
        fontGrid[nameGridCount++] = 'a' + i;
    for (int j = 0; j < 10; j++)
        fontGrid[nameGridCount++] = '0' + j;
    int k = 0;
    if (extras.c[0]) {
        do {
            fontGrid[nameGridCount++] = extras.c[k];
            k++;
        } while (extras.c[k]);
    }
    nameGridW = 10;
}

struct LightInfoTable {
    float f[96];
};
extern LightInfoTable D_00476618; // default light table
extern float lightInfo[];

void initLightInfo()
{
    LightInfoTable tmp = D_00476618;
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 8; j++)
            lightInfo[i * 8 + j] = tmp.f[i * 8 + j];
}

struct SelectTarget {
    char pad00[2];
    char flag;
    char pad03[5];
    char skins;
    char count;
    char colors;
    char beards;
    char pad0c[636 - 0xC];
};
extern char targets[];
extern char hairStyleSetting[];
extern char hairColorSetting[];
extern char beardSetting[];
extern char skinSetting[];
extern char *npcLumpName;
void *lumpFindResource(char *lump, char *name);
extern "C" int sprintf(char *buf, const char *fmt, ...);

#ifdef NONMATCHING
// 78/97 aligned, 0x10 bytes short: retail duplicates the tail per branch, branch layout of the delta tests differs.
int changeSkin(int who, int delta)
{
    int changed = 0;
    char name[0x40];
    if (delta == 0) {
        skinSetting[who] = 0;
    } else {
        if (delta > 0) {
            if (skinSetting[who] < ((SelectTarget *)(targets + 0x10) + who)->skins - 1) {
                skinSetting[who] += delta;
                changed = 1;
            }
        } else if (delta < 0) {
            if (skinSetting[who] > 0) {
                skinSetting[who] += delta;
                changed = 1;
            }
        }
    }
    char *tname = *(char **)(targets + who * 636);
    sprintf(name, "%s_bodyv1.vif", tname);
    targetObjs[who]->bodyVif = lumpFindResource(npcLumpName, name);
    sprintf(name, "%s_bodyv%d.tex", tname, skinSetting[who] + 1);
    targetObjs[who]->bodyTex = lumpFindResource(npcLumpName, name);
    return changed;
}
#endif

// Matched by the permuter farm (4 changed lines from the draft).
int changeBeard(int who, int delta) {
    int new_var;
    new_var = -1;
    if (delta == 0) {
        beardSetting[who] = new_var;
        return 0;
    }
    if (delta > 0) {
        if (beardSetting[who] < ((SelectTarget *) (targets + 0x10) + who)->beards - 2) {
            beardSetting[who] += delta;
            return 1;
        }
    }
    if (delta >= 0) return 0;
    if (beardSetting[who] >= 0) {
        beardSetting[who] += delta;
        return 1;
    }
    return 0;
}

int changeHairColor(int who, int delta)
{
    if (delta == 0) {
        hairColorSetting[who] = 0;
        return 0;
    }
    int hi = ((SelectTarget *)(targets + 0x10) + who)->colors - 1;
    if (delta > 0) {
        if (hairColorSetting[who] < hi) {
            hairColorSetting[who] += delta;
            return 1;
        }
    }
    if (delta >= 0)
        return 0;
    if (hairColorSetting[who] > 0) {
        hairColorSetting[who] += delta;
        return 1;
    }
    return 0;
}

int changeHairStyle(int who, int delta)
{
    if (delta == 0) {
        hairStyleSetting[who] = 0;
        return 0;
    }
    int lo = 0;
    int hi;
    SelectTarget *t = (SelectTarget *)(targets + 0x10) + who;
    hi = t->count - 1;
    if (t->flag != 0) {
        hi = t->count - 2;
        lo = -1;
    }
    if (delta > 0) {
        if (hairStyleSetting[who] < hi) {
            hairStyleSetting[who] += delta;
            return 1;
        }
    }
    if (delta >= 0)
        return 0;
    if (lo < hairStyleSetting[who]) {
        hairStyleSetting[who] += delta;
        return 1;
    }
    return 0;
}

void initPreSelect()
{
    delta = 0.054f;
    flareAlpha_00486D3C = 0;
    lockAlpha = 0;
    selectMode = 0;
    initPosition(0, playerSelectInfo[curPlayer].skin);
}

void initPostSelect()
{
    initPosition(playerSelectInfo[curPlayer].skin, 0);
    delta = 0.054f;
    selectMode = 7;
    lockAlpha = 1;
}
int jumpGateJumping() { return jumping; }

class _modelHeader;
class _texture;

// Looks up the vif and the texture of a model by its two name parts in the NPC lump; true when the vif is there.
int getVifAndTex(char *name, char *variant, _modelHeader **vif, _texture **tex)
{
    char vifName[0x80];
    char texName[0x80];
    sprintf(vifName, "%s_%s.vif", name, variant);
    sprintf(texName, "%s_%s.tex", name, variant);
    *vif = (_modelHeader *)lumpFindResource(npcLumpName, vifName);
    *tex = (_texture *)lumpFindResource(npcLumpName, texName);
    return *vif != 0;
}

extern int nameGridPos;
extern signed char showNoNamePrompt;
extern float otherHermiteTime;
void setNewGridPosition(int, int);

// Refills the first 26 grid cells with the letters and starts the name pad at its first cell.
void switchToNamePad(void)
{
    for (int i = 0; i < 26; i++)
        fontGrid[i] = 'a' + i;
    nameGridPos = -3;
    setNewGridPosition(0, 0);
    float one = 1.0f;
    showNoNamePrompt = 0;
    otherHermiteTime = one;
}

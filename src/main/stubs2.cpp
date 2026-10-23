// More one-line accessors (Camera, Vehicle, ...); they move into their units as those are decompiled.

struct Point3 {
    float x, y, z;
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

class Vehicle {
public:
    char pad000[0x400];
    int hold;                   // 0x400

    void SetHold(int v);
};

void Vehicle::SetHold(int v) { hold = v; }

class Wheel {
public:
    char pad000[0x168];
    int f168;                   // 0x168
    float rpm;                  // 0x16C
    int f170;                   // 0x170
    char pad174[0x188 - 0x174];
    int f188;                   // 0x188

    void ModifyRPM(float v);
    void Reset();
};

void Wheel::ModifyRPM(float v) { rpm = v; }

void Wheel::Reset()
{
    f170 = 0;
    f168 = 0;
    rpm = 0;
    f188 = 0;
}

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
extern int commPV;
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
void commSetPlaybackVolume(int v) { commPV = v; }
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
int jumpGateJumping() { return jumping; }

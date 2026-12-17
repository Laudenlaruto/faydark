// Unit main/Camera (the functions whose only view of the camera is a couple of fields).

struct Point3 {
    float x, y, z;
};

class GameObject;
class Camera {
public:
    char pad00[0x34];
    int mode;                           // 0x34
    int f38;                            // 0x38
    int f3C;                            // 0x3C
    int f40;                            // 0x40
    int f44;                            // 0x44
    int f48;                            // 0x48
    int f4C;                            // 0x4C
    int f50;                            // 0x50
    int zoomLevel;                      // 0x54
    int prevZoomLevel;                  // 0x58
    int f5C;                            // 0x5C
    int f60;                            // 0x60
    char pad64[0x6C - 0x64];
    short levelPitch[3];                // 0x6C: the pitch of each zoom level
    char pad72[2];
    short pitch;                        // 0x74
    char pad76[0x7E - 0x76];
    short zoomSteps[6];                 // 0x7E
    short targetYaw;                    // 0x8A
    float zoomDist;                     // 0x8C
    float zoomMag;                      // 0x90: how far the camera is zoomed, 0..1
    char pad94[4];
    float f98;                          // 0x98
    float f9C;                          // 0x9C
    float fA0;                          // 0xA0
    float fA4;                          // 0xA4
    char padA8[0xB0 - 0xA8];
    float levelDist[3];                 // 0xB0
    float levelOther[3];                // 0xBC
    float fC8;                          // 0xC8
    float fCC;                          // 0xCC
    float fD0;                          // 0xD0
    float fD4;                          // 0xD4
    float fD8;                          // 0xD8
    float fDC;                          // 0xDC
    float fE0;                          // 0xE0
    float fE4;                          // 0xE4
    float fE8;                          // 0xE8
    float fEC;                          // 0xEC
    float fF0;                          // 0xF0
    char padF4[0xFC - 0xF4];
    float fFC;                          // 0xFC
    char pad100[0x160 - 0x100];
    signed char f160;                   // 0x160
    signed char netCamPlayer;           // 0x161: the player the network camera follows
    short savedYaw;                     // 0x162
    short savedPitch;                   // 0x164
    char pad166[2];
    float savedZoom;                    // 0x168
    char f16C;                          // 0x16C
    char f16D;                          // 0x16D
    unsigned char f16E;                 // 0x16E
    char pad16F[1];
    float savedPos[3];                  // 0x170

    Camera();
    int AdvanceDialogSwoop(int n, float *out);
    short GetYaw();
    short GetPitch();
    float GetZoomDistance();
    void Reset(int a, int b);
    void Push();
    int Save(char *p);
    int Load(char *p);
    void Update();
    void doDebugCam();
    int obtainTarget(Point3 *out);
    void doUserYaw();
    void doAutoPitch();
    void StartDialogSwoop(GameObject *obj, int flip);
    void playerCountChanged();
    void doNormalCam();
    void checkYawReset();
    int determineBestController();
    void doUserZoom();
    // Derives the camera distance (f8C), the zoom blend (fD8) and the blended value (fFC) from zoomMag.
    void blendZoom()
    {
        float m = zoomMag < 1.0f ? zoomMag : 1.0f;
        float lo = levelDist[prevZoomLevel];
        float d = lo + (levelDist[zoomLevel] - lo) * zoomMag;
        zoomDist = d;
        fD8 = 1.0f - (d - levelDist[0]) / (levelDist[2] - levelDist[0]);
        float o = levelOther[prevZoomLevel];
        fFC = o + (levelOther[zoomLevel] - o) * m;
    }
    void SetMaxHeight(float h);
    void SetPitchAtLevel(int level, int p);
    void doInnorukCam();
    void Pop();
    void SetMode(int mode);
    void SetYaw(int v);
    void SetPitch(int v);
    void SetZoomDistance(float d);
    void DisableZooming();
    void ChangeNetCam(int dir);
    void SetDistanceAtLevel(int level, float d);
    void BuildMatrix(float x, float y, float z, Point3 *out);
    int clampZoomMag();
    void enforceMaxSpeed(Point3 *v);
};

#include "map.h"

extern int gameShowEnemiesInMap;

// Switches mode (1 follows the players, 3..5 are the map views, which uncover the whole map).
void Camera::SetMode(int newMode)
{
    if (newMode == 1) {
        f38 = 0;
        f3C = 0;
        f98 = 0;
    } else if ((unsigned)(newMode - 3) < 3) {
        map::revealEntireMap();
        gameShowEnemiesInMap = 1;
    }
    mode = newMode;
}

extern float worldCameraPos[];
extern float worldCameraMatrix[];
class GameObject;
void objectFindObject(char *name, GameObject **out, int n);
float icos(int a);
float isin(int a);
extern int frameNm;

// Cutscene camera on the "InnoruukB" object: sways the angles and aims at it, then backs off along the view axis.
void Camera::doInnorukCam()
{
    struct {
        float *p;
        char pad[0x2c];
    } buf;
    float v[3];
    float t;
    int x;
    objectFindObject("InnoruukB", (GameObject **)&buf, 10);
    if (buf.p != 0) {
        t = icos((frameNm * 0x50) % 0x10000);
        ((short *)this)[0x6A / 2] = (int)(t * 1447.0f + 8725.0f);
        x = ((short *)this)[0x68 / 2];
        x += 0x21;
        ((short *)this)[0x68 / 2] = x;
        v[0] = worldCameraPos[0] + (buf.p[4] - worldCameraPos[0]);
        v[1] = worldCameraPos[1] + (buf.p[5] - worldCameraPos[1]);
        v[2] = worldCameraPos[2] + ((buf.p[6] + 131.0f) - worldCameraPos[2]);
        BuildMatrix(v[0], v[1], v[2], 0);
        t = isin((frameNm * 0x51) % 0x10000) * 94.0f + 279.0f;
        v[0] = v[0] - t * worldCameraMatrix[2];
        v[1] = v[1] - t * worldCameraMatrix[5];
        v[2] = v[2] - t * worldCameraMatrix[8];
        BuildMatrix(v[0], v[1], v[2], 0);
    }
}

float evalHermite(float, float, float, float, float);
short lerpShortRot(short, short, float, float, float);

// Moves the dialog swoop n steps (negative runs it backwards); returns 1 when it was already at that end, else 0 with the
// eased progress in *out.
int Camera::AdvanceDialogSwoop(int n, float *out)
{
    float *f = (float *)this;
    float t, s;
    if (n > 0 && f[42] == 1.0f)
        return 1;
    if (n < 0 && f[42] == 0.0f)
        return 1;
    s = 1.0f / (float)n;
    f[42] = f[42] + (s - s * f[43] * 0.75f);
    if (f[42] > 1.0f)
        f[42] = 1.0f;
    if (f[42] < 0.0f)
        f[42] = 0.0f;
    t = evalHermite(f[42], 0.0f, 1.0f, 0.0f, 0.0f);
    ((short *)this)[0x6A / 2] = lerpShortRot(((short *)this)[0x7C / 2], ((short *)this)[0x7A / 2], t * t * t, -1.0f, -1.0f);
    ((short *)this)[0x68 / 2] = lerpShortRot(((short *)this)[0x76 / 2], ((short *)this)[0x78 / 2], t, -1.0f, -1.0f);
    BuildMatrix(f[0] + (f[3] - f[0]) * t, f[1] + (f[4] - f[1]) * t, f[2] + (f[5] - f[2]) * t, 0);
    if (out)
        *out = t;
    return 0;
}

// Sets the zoom step distances, then starts in follow mode.
Camera::Camera()
{
    zoomSteps[0] = 100;
    zoomSteps[1] = 4000;
    zoomSteps[2] = 6000;
    zoomSteps[3] = 8000;
    zoomSteps[4] = 9000;
    zoomSteps[5] = 10000;
    SetMode(1);
    Reset(1, 1);
}

// Remembers the mode-independent view (angles, position, zoom) so Pop can bring it back.
void Camera::Push()
{
    savedYaw = GetYaw();
    savedPitch = GetPitch();
    savedPos[0] = worldCameraPos[0];
    savedPos[1] = worldCameraPos[1];
    savedPos[2] = worldCameraPos[2];
    savedZoom = GetZoomDistance();
    SetMode(0);
}

extern int gameNoDraw;
extern int gameControlPaused;
extern int world;
extern int coreLoading;
extern signed char hudNetWaiting;
extern signed char hudDisplayNetCamToggle;
int gameIsPaused();
int DLG_Active();
int playerLocalPlayerBusy();

// Decides whether the camera may be moved by the player (f60), then runs the camera of the current mode.
void Camera::Update()
{
    hudDisplayNetCamToggle = 0;
    if (gameIsPaused() || !world || gameNoDraw || coreLoading || hudNetWaiting || DLG_Active() || gameControlPaused
        || playerLocalPlayerBusy()) {
        f60 = 0;
    } else {
        f60 = 1;
    }
    int t = mode;
    if (t == 1 || f48 != 0) {
        doNormalCam();
        t = f48;
        if (t == 1 && mode != t) {
            f48 = 2;
        }
    } else {
        if ((unsigned)(t - 3) < 3U) {
            doDebugCam();
            return;
        }
        if (t == 2) {
            doInnorukCam();
        }
    }
}

// Writes the world camera position and matrix, the angles, two words, three floats and 0x60 bytes of state; returns the size.
int Camera::Save(char *p)
{
    char *a = (char *)this;
    char *out = p;
    unsigned char *src = (unsigned char *)a + 0x100;
    int i, j, k;
    short h;
    *(float *)p = worldCameraPos[0], p += 4;
    *(float *)p = worldCameraPos[1], p += 4;
    *(float *)p = worldCameraPos[2], p += 4;
    for (i = 0, k = 0; i < 4; i++, k += 2) {
        float *q = worldCameraMatrix + (k + i);
        for (j = 3; j >= 0; j--) {
            *(float *)p = *q++, p += 4;
        }
    }
    h = *(short *)(a + 0x68);
    *(short *)p = h; p += 2;
    h = *(short *)(a + 0x6A);
    *(short *)p = h; p += 2;
    *(int *)p = *(int *)(a + 0x54), p += 4;
    *(int *)p = *(int *)(a + 0x58), p += 4;
    *(float *)p = *(float *)(a + 0x90), p += 4;
    *(float *)p = *(float *)(a + 0xD4), p += 4;
    *(float *)p = *(float *)(a + 0x8C), p += 4;
    for (j = 0x5F; j >= 0; j--) {
        *p++ = *src++;
    }
    return p - out;
}

#ifdef NONMATCHING
// NONMATCHING: 60/100 (aligned 64/100), same size: the zoom update (SetZoomDistance's body, inlined in retail) is scheduled
// differently, retail loads levelDist[0] before the pitch store, and reads the angles with lh.
// Reads back what Save wrote; returns the size.
int Camera::Load(char *p)
{
    char *in = p;
    char *a = (char *)this;
    char *dst = a + 0x100;
    int i, j, k;
    Reset(1, 0);
    p += 4;
    worldCameraPos[0] = *(float *)(p - 4);
    p += 4;
    worldCameraPos[1] = *(float *)(p - 4);
    p += 4;
    worldCameraPos[2] = *(float *)(p - 4);
    for (i = 0, k = 0; i < 4; i++, k += 2) {
        float *q = worldCameraMatrix + (k + i);
        for (j = 3; j >= 0; j--) {
            p += 4;
            *q++ = *(float *)(p - 4);
        }
    }
    int h;
    p += 2;
    h = *(short *)(p - 2);
    *(short *)(a + 0x68) = h;
    p += 2;
    h = *(short *)(p - 2);
    *(short *)(a + 0x6A) = h;
    p += 4;
    zoomLevel = *(int *)(p - 4);
    p += 4;
    prevZoomLevel = *(int *)(p - 4);
    p += 4;
    zoomMag = *(float *)(p - 4);
    float m = zoomMag < 1.0f ? zoomMag : 1.0f;
    p += 4;
    fD4 = *(float *)(p - 4);
    {
        float d;
        p += 4;
        d = *(float *)(p - 4);
        zoomDist = d;
        fD8 = 1.0f - (d - levelDist[0]) / (levelDist[2] - levelDist[0]);
        fFC = levelOther[prevZoomLevel] + (levelOther[zoomLevel] - levelOther[prevZoomLevel]) * m;
    }
    for (j = 0x5F; j >= 0; j--) {
        p++;
        *dst++ = *(signed char *)(p - 1);
    }
    return p - in;
}
#endif

// Goes back to the mode, angles, position and zoom that were saved.
void Camera::Pop()
{
    SetMode(1);
    SetYaw(savedYaw);
    SetPitch(savedPitch);
    BuildMatrix(savedPos[0], savedPos[1], savedPos[2], 0);
    SetZoomDistance(savedZoom);
}

// Clamps the zoom to 0..1; 1 when it had to.
int Camera::clampZoomMag()
{
    float x = zoomMag;
    if (x > 1.0f) {
        zoomMag = 1.0f;
        return 1;
    }
    if (x < 0.0f) {
        zoomMag = 0.0f;
        return 1;
    }
    return 0;
}

// Limits a per-frame step: x and y to +-3, z to +-1.
void Camera::enforceMaxSpeed(Point3 *v)
{
    float x = v->x;
    if (x > 3.0f)
        v->x = 3.0f;
    else if (x < -3.0f)
        v->x = -3.0f;
    x = v->y;
    if (x > 3.0f)
        v->y = 3.0f;
    else if (x < -3.0f)
        v->y = -3.0f;
    x = v->z;
    if (x > 1.0f)
        v->z = 1.0f;
    else if (x < -1.0f)
        v->z = -1.0f;
}

extern int nmPlayersAlive;
extern int playersAlive[4];
extern unsigned char nmPlayers;
void coreStartSwitchScene(int scene);
extern "C" void *memset(void *, int, unsigned int);

#ifdef NONMATCHING
// NONMATCHING: 85/120 (aligned 90/120), same size: retail loads fA0 into $f1 and the 1.0 into $f0 (we swap them), and
// schedules the six float copies (98 9C C8 D0 D4 CC) in another order.
// Puts the camera back to its defaults: a = 1 also resets the distances and pitches of the zoom levels, b = 1 the
// network camera and zoom level.
void Camera::Reset(int a, int b)
{
    if (a != 0) {
        levelPitch[0] = 8000;
        levelPitch[1] = 10000;
        levelPitch[2] = 13000;
        levelDist[0] = 170.0f;
        levelDist[1] = 420.0f;
        levelDist[2] = 500.0f;
        levelOther[0] = 90.0f;
        levelOther[2] = 60.0f;
        fDC = 150.0f;
        fE0 = 40.0f;
        fE4 = 20.0f;
        fE8 = -20.0f;
        fF0 = -25.0f;
        fA4 = -1.0f;
        levelOther[1] = 60.0f;
        fEC = -25.0f;
        f50 = 0;
    }
    if (b != 0) {
        prevZoomLevel = 0;
        zoomLevel = 1;
        netCamPlayer = -1;
    }
    targetYaw = -0x2000;
    fA0 = 0;
    f5C = 1;
    f16C = 0;
    f16D = 0;
    pitch = levelPitch[zoomLevel];
    f44 = -1;
    zoomMag = 1.0f;
    f38 = 0;
    f4C = 0;
    fCC = fD4 = fD0 = fC8 = f9C = f98 = fA0;
    if (nmPlayersAlive <= 0)
        f16E = nmPlayers;
    else
        f16E = nmPlayersAlive;
    memset((char *)this + 0x100, 0, 0x60);
    SetYaw(-0x2000);
    SetPitch(levelPitch[zoomLevel]);
    SetZoomDistance(levelDist[zoomLevel]);
    BuildMatrix(0, 0, 0, 0);
    f48 = 1;
}
#endif

#ifdef NONMATCHING
// NONMATCHING: 42/57 aligned, same size, registers only (retail keeps copies of n and cur for the loop, as if the search were
// an inlined helper).
// Switches the camera to the next (dir > 0) or previous player alive, wrapping around.
void Camera::ChangeNetCam(int dir)
{
    int n = nmPlayersAlive;
    int cur = netCamPlayer;
    int i = 0;
    int idx;
    if (n > 0) {
        for (; i < nmPlayersAlive; i++) {
            if (cur == playersAlive[i])
                break;
        }
    }
    idx = i != n ? i : 0;
    idx += dir;
    if (dir > 0 && idx >= n) {
        idx = 0;
    } else if (dir < 0 && idx < 0) {
        idx = n - 1;
    }
    netCamPlayer = playersAlive[idx];
    if (netCamPlayer != cur) {
        Reset(0, 0);
        coreStartSwitchScene(10);
    }
}

// NONMATCHING: SetZoomDistance 24/26 and SetDistanceAtLevel 27/31: retail emits min.s $f2,$f0,$f2 before the lw of
// prevZoomLevel, we emit min.s $f2,$f2,$f0 after it (operand order tried: <, >, if); DisableZooming 14/33 aligned: retail
// does not fold min(zoomMag=1.0, 1.0), it looks like SetZoomDistance's body inlined.
// Sets the camera distance and derives the zoom blend (fD8) and the blended value (fFC) from it.
void Camera::SetZoomDistance(float d)
{
    float m = zoomMag < 1.0f ? zoomMag : 1.0f;
    zoomDist = d;
    fD8 = 1.0f - (d - levelDist[0]) / (levelDist[2] - levelDist[0]);
    fFC = levelOther[prevZoomLevel] + (levelOther[zoomLevel] - levelOther[prevZoomLevel]) * m;
}

// Puts the zoom at level 1 with no blending left.
void Camera::DisableZooming()
{
    int prev = zoomLevel;
    zoomMag = 1.0f;
    fA0 = 1.0f;
    zoomLevel = 1;
    f50 = 1;
    prevZoomLevel = prev;
    SetZoomDistance(levelDist[prev] + (levelDist[1] - levelDist[prev]));
}

// Sets the distance of one zoom level; when it is the current one the zoom follows.
void Camera::SetDistanceAtLevel(int level, float d)
{
    levelDist[level] = d;
    if (level == zoomLevel) {
        float m = zoomMag < 1.0f ? zoomMag : 1.0f;
        zoomDist = d;
        fD8 = 1.0f - (d - levelDist[0]) / (levelDist[2] - levelDist[0]);
        fFC = levelOther[prevZoomLevel] + (levelOther[level] - levelOther[prevZoomLevel]) * m;
    }
}
#endif

struct YawCreature {
    char pad[0x38];
    short heading;
};
struct YawPlayer {
    char pad[0x5570];
    YawCreature *creature;
    char pad2[0x5DB0 - 0x5574];
};
struct YawStick {
    float pad0, x, y;
};
struct YawPad {
    char pad[8];
    int buttons;
    int flags;
    YawStick stick;
    float ax, ay;                       // 0x1C: second stick
    char pad2[0x58 - 0x24];
};
extern YawPlayer player[];
extern YawPad pad[];
extern int levelFlags;
int fastestRotDirection(short a, short b, int *c);

#ifdef NONMATCHING
// NONMATCHING: 44/75 aligned, size 0x118 vs 0x12c: retail keeps the pad offset (index * 0x58) in a0 and the pad base in a2 as
// separate values for the flags load and the stick address; pad/player are local stand-ins because net.h's Camera conflicts.
void Camera::checkYawReset()
{
    if (!(levelFlags & 0x02000000) && f160 == 0 && *(int *)(pad64 + 0) == 0 && f38 == 0) {
        int p = f40;
        if (pad[p].flags & 0x200) {
            YawStick *s = &pad[p].stick;
            if (s->x * s->x + s->y * s->y < 0.032f) {
                short yaw;
                YawCreature *c = player[p].creature;
                if (c == 0) {
                    if (netCamPlayer >= 0 && player[netCamPlayer].creature != 0)
                        yaw = 0x4000 - player[netCamPlayer].creature->heading;
                    else
                        yaw = -0x2000;
                } else {
                    yaw = 0x4000 - c->heading;
                }
                targetYaw = yaw;
                f38 = fastestRotDirection(*(short *)(pad64 + 4), targetYaw, 0);
            }
        }
    }
}
#endif

extern int localNmPlayersAlive;
extern int localPlayersAlive[];

#ifdef NONMATCHING
struct Matrix34 {
    float m[12];
};
extern "C" float sqrtf(float);
extern float gameCameraShake;
extern unsigned int eRandState;
void matIdent(Matrix34 *m);
void matRot(Matrix34 *m, int axis, short ang);
int gameIsPaused();
int DLG_Active();
void worldSetViewMatricies(Point3 *eye, Matrix34 *m);

// NONMATCHING: 0/203, aligned 50/208, size 0x33c vs 0x350: retail keeps up/forward/right as memory temporaries (loads sp40 each
// time, struct copies through ldl/ldr) and normalizes with rsqrt.s; a plain-Point3 version lets GCC keep everything in registers.
// Builds the view matrix (from the camera angles, or looking along dir) and adds the shake before handing it to the world.
void Camera::BuildMatrix(float x, float y, float z, Point3 *dir)
{
    Matrix34 m;
    Point3 eye;
    eye.x = x;
    eye.y = y;
    eye.z = z;
    if (dir) {
        Point3 up;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        Point3 f = *dir;
        Point3 r;
        r.x = f.y * up.z - f.z * up.y;
        r.y = f.z * up.x - f.x * up.z;
        r.z = f.x * up.y - f.y * up.x;
        float inv = 1.0f / sqrtf(r.x * r.x + r.y * r.y + r.z * r.z);
        r.x *= inv;
        r.y *= inv;
        r.z *= inv;
        Point3 u;
        u.x = f.y * r.z - f.z * r.y;
        u.y = f.z * r.x - f.x * r.z;
        u.z = f.x * r.y - f.y * r.x;
        inv = 1.0f / sqrtf(u.x * u.x + u.y * u.y + u.z * u.z);
        u.x *= inv;
        u.y *= inv;
        u.z *= inv;
        matIdent(&m);
        m.m[0] = r.x;
        m.m[3] = r.y;
        m.m[6] = r.z;
        m.m[1] = u.x;
        m.m[4] = u.y;
        m.m[7] = u.z;
        m.m[2] = f.x;
        m.m[5] = f.y;
        m.m[8] = f.z;
    } else {
        matIdent(&m);
        matRot(&m, 0, ((short *)this)[0x6A / 2] + 0x3FD3);
        matRot(&m, 2, ((short *)this)[0x68 / 2]);
    }
    if (gameCameraShake > 0.0f && (!gameIsPaused() || DLG_Active())) {
        float s = gameCameraShake;
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        float a = (float)(eRandState >> 16) * 0.000015258789f;
        gameCameraShake = s - 0.5f;
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        float b = (float)(eRandState >> 16) * 0.000015258789f;
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        float c = (float)(eRandState >> 16) * 0.000015258789f;
        eye.x += 2.0f * (a - 0.5f) * s;
        eye.y += 2.0f * (b - 0.5f) * s;
        eye.z += (c - 0.5f) * s;
    }
    worldSetViewMatricies(&eye, &m);
}
#endif

#ifdef NONMATCHING
// NONMATCHING: 100/158 aligned, size 0x278 vs 0x250: logic is right, but retail keeps two bases, pad+0xC (flags) and pad (sticks),
// in separate saved registers (s6/s3), and the first loop's index is the pointer into localPlayersAlive; ours uses one base.
// Picks the local player whose pad is in use: the camera's own pad while its sticks are idle, else the most active one.
int Camera::determineBestController()
{
    int n = localNmPlayersAlive;
    for (int i = 0; i < n; i++) {
        if (localPlayersAlive[i] == f44) {
            YawPad *p = &pad[f44];
            if (__builtin_fabs((double)p->ax) < 0.5 && __builtin_fabs((double)p->ay) < 0.9) {
                if (p->flags & 0x400)
                    return f44;
                continue;
            }
            return f44;
        }
    }
    float best = 0.0f;
    int ret = localPlayersAlive[0];
    for (int i = 0; i < n; i++) {
        int id = localPlayersAlive[i];
        YawPad *p = &pad[id];
        float score = (float)(__builtin_fabs((double)p->ax) + __builtin_fabs((double)p->ay));
        if (p->flags & 0x400)
            score += 0.5f;
        if (best < score) {
            ret = id;
            best = score;
        }
    }
    return ret;
}
#endif

extern int gameControlPaused;
extern int automapButton[4];
extern int fadeTimer[4][7];
extern int fadeIconY[4][7];
int hudGetFadeIconPos(int p, int which);
void engineSetBlur(int v);
float evalHermite(float t, float p0, float p1, float m0, float m1);

#ifdef NONMATCHING
// NONMATCHING: 48/314, aligned 229/315, size 0x504 vs 0x500: control flow and logic follow retail; differences are scheduling of
// the float constants in the dialog-zoom block and the saved-register use (retail keeps 0.0f in $f20, pad index in s2 only).
// Steps the zoom blend toward the zoom level chosen with the stick, or toward the dialog zoom.
void Camera::doUserZoom()
{
    int p = f40;
    int stick = __builtin_fabs((double)pad[p].ay) > 0.9;
    if (f50) {
        if (stick) {
            fadeTimer[p][0] = 0x78;
            fadeIconY[f40][0] = hudGetFadeIconPos(f40, 0);
        }
    } else if (f160) {
        if (gameControlPaused && !f16D && !f48)
            return;
        zoomLevel = 1;
        prevZoomLevel = 2;
        float t = fD4 - 0.1f;
        float c = t < 0.0f ? 0.0f : t;
        float s = c * 2.0f;
        float v = 1.0f - (s < 1.0f ? s : 1.0f);
        if (f48 || f16D)
            zoomMag = v;
        else
            zoomMag = zoomMag + (v - zoomMag) * 0.05f;
        ((float *)this)[0x94 / 4] = zoomMag;
        blendZoom();
        if (stick) {
            fadeTimer[p][0] = 0x78;
            fadeIconY[f40][0] = hudGetFadeIconPos(f40, 0);
        }
    } else if (f9C != 0.0f) {
        if (zoomMag == 0.0f)
            engineSetBlur(100);
        fA0 += f9C;
        float h = evalHermite(fA0, 0.0f, 1.0f, 0.5f, 0.5f);
        ((float *)this)[0x94 / 4] = h;
        zoomMag = h;
        if (clampZoomMag())
            f9C = 0.0f;
        blendZoom();
    } else if (f60) {
        if (!(pad[p].buttons & automapButton[p])) {
            if (fC8 != 0.0f) {
                float a = ((float *)this)[0x94 / 4];
                zoomMag = a + (1.0f - a) * (1.0f - fC8);
                blendZoom();
            }
            if (stick && f5C) {
                int z = zoomLevel;
                if (z < 2 && 0.9f < pad[p].ay) {
                    fA0 = 0.0f;
                    f9C = 0.04f;
                    zoomLevel = z + 1;
                    zoomMag = 0.0f;
                    prevZoomLevel = z;
                } else if (z != 0 && pad[p].ay < -0.9f) {
                    zoomLevel = z - 1;
                    f9C = 0.04f;
                    zoomMag = 0.0f;
                    fA0 = 0.0f;
                    prevZoomLevel = z;
                } else {
                    fadeTimer[p][0] = 0x78;
                    fadeIconY[f40][0] = hudGetFadeIconPos(f40, 0);
                }
            }
        }
    }
    f5C = !stick;
}
#endif

extern "C" int sscanf(const char *, const char *, ...);
extern "C" char *strstr(const char *, const char *);
extern char D_00475D70[], D_00475D80[], D_00475D90[], D_00475DA0[], D_00475DB0[], D_00475DC0[], D_00475DE8[], D_00475DF8[];
extern char D_00475E08[], D_00475E18[], D_00475E28[], D_00475E38[], D_00475E48[], D_00475E68[], D_00475E78[], D_00475E90[];
extern char D_00475EA0[], D_00475EB8[], D_00475EC8[], D_00475EE0[], D_00475EF0[], D_00475F08[], D_00475F18[], D_00475F30[];
extern char D_00475F40[], D_00485E30[], D_00485E38[];
extern Camera *gameCam;
extern float worldWaterBumpAmount, worldWaterBumpRadius, worldWaterWavyness, worldWaterWavyness2;
extern int worldWaterBumpTimer, worldWaterColor, worldWaterColor2, worldWaterAlpha, worldWaterAlpha2;
void fxUpdateDust(int, int, int, int, int, int, int, int);

#ifdef NONMATCHING
// NONMATCHING: 257/275 identical, same size (aligned 264/275): only the prologue/loop-exit scheduling and which of the
// string-address high halves (lui) gets which saved register differ; a near miss for the permuter.
void cvProcess(char **lines)
{
    int a, b, c, d, e;
    float fl;
    int f, g, h, i, j, k, l, m;
    if (lines == 0 || *lines == 0) return;
    do {
        char *&s = *lines;
        if (strstr(s, D_00475D70)) {
            sscanf(s, D_00475D80, &fl);
            gameCam->SetMaxHeight(fl);
        } else if (strstr(s, D_00475D90)) {
            sscanf(s, D_00475DA0, &a);
            if (a == 2) levelFlags |= 0x20000000;
            else if (a == 1) levelFlags |= 0x04000000;
        } else if (strstr(s, D_00475DB0)) {
            if (sscanf(s, D_00475DC0, &f, &g, &h, &i, &j, &k, &l, &m) == 8) fxUpdateDust(f, g, h, i, j, k, l, m);
        } else if (strstr(s, D_00485E30)) {
            sscanf(s, D_00475DE8, &a);
            if (a != 0) levelFlags |= 0x10000000;
        } else if (strstr(s, D_00475DF8)) {
            sscanf(s, D_00475E08, &a, &b);
            gameCam->SetPitchAtLevel(a - 1, b);
        } else if (strstr(s, D_00475E18)) {
            gameCam->DisableZooming();
        } else if (strstr(s, D_00485E38)) {
            sscanf(s, D_00475E28, &a, &b);
            gameCam->SetDistanceAtLevel(a - 1, (float)b);
        } else if (strstr(s, D_00475E38)) {
            sscanf(s, D_00475E48, &c, &d, &e, &worldWaterAlpha2);
            worldWaterColor2 = c | (d << 8) | (e << 16);
        } else if (strstr(s, D_00475E68)) {
            sscanf(s, D_00475E78, &c, &d, &e, &worldWaterAlpha);
            worldWaterColor = c | (d << 8) | (e << 16);
        } else if (strstr(s, D_00475E90)) {
            sscanf(s, D_00475EA0, &worldWaterBumpAmount);
        } else if (strstr(s, D_00475EB8)) {
            sscanf(s, D_00475EC8, &worldWaterBumpRadius);
        } else if (strstr(s, D_00475EE0)) {
            sscanf(s, D_00475EF0, &worldWaterBumpTimer);
        } else if (strstr(s, D_00475F08)) {
            sscanf(s, D_00475F18, &worldWaterWavyness2);
            worldWaterWavyness2 = worldWaterWavyness2 * 0.0234375f;
        } else if (strstr(s, D_00475F30)) {
            sscanf(s, D_00475F40, &worldWaterWavyness);
            worldWaterWavyness = worldWaterWavyness * 0.0234375f;
        }
        lines++;
    } while (*lines != 0);
}
#endif

#ifdef NONMATCHING
// NONMATCHING: draft, the three free-camera modes are untested against the asm for scheduling.
// Free camera driven by the first pad: the left stick moves, the right stick turns; mode 3 moves on the ground plane,
// modes 4 and 5 move along the view. Pressing the two buttons together returns to following the players.
void Camera::doDebugCam()
{
    float *m = worldCameraMatrix;
    float v[3];
    short *yaw = &((short *)this)[0x68 / 2];
    short *pitch = &((short *)this)[0x6A / 2];
    if ((pad[0].flags & 0x200) && (pad[0].buttons & 0x400)) {
        f38 = 0;
        mode = 1;
        f3C = 0;
        f98 = 0;
        return;
    }
    if (mode == 3) {
        float a = (float)*yaw + pad[0].ax * 400.0f;
        float b = (float)*pitch + pad[0].ay * 400.0f;
        *pitch = (int)(b >= 0.0f ? b + 0.5f : b - 0.5f);
        *yaw = (int)(a >= 0.0f ? a + 0.5f : a - 0.5f);
        if (!(pad[0].buttons & 0x400)) {
            float f[3], r[3];
            float sx = pad[0].stick.x;
            float sy = -pad[0].stick.y;
            float l;
            f[0] = m[2];
            f[1] = m[5];
            f[2] = 0.0f;
            l = 1.0f / __builtin_sqrtf(f[0] * f[0] + f[1] * f[1]);
            f[0] *= l;
            f[1] *= l;
            f[2] *= l;
            r[0] = m[0];
            r[1] = m[3];
            r[2] = 0.0f;
            l = 1.0f / __builtin_sqrtf(r[0] * r[0] + r[1] * r[1]);
            r[0] *= l;
            r[1] *= l;
            r[2] *= l;
            v[0] = r[0] * sx * 10.0f + f[0] * sy * 10.0f;
            v[1] = r[1] * sx * 10.0f + f[1] * sy * 10.0f;
            v[2] = r[2] * sx * 10.0f + f[2] * sy * 10.0f;
        } else {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = pad[0].stick.y * -10.0f;
        }
    } else {
        float a, b;
        if (mode == 4) {
            a = (float)*pitch + -pad[0].ay * 180.0f * 0.75f;
            b = (float)*yaw + pad[0].ax * 180.0f * 1.25f;
        } else {
            a = (float)*pitch + pad[0].ay * 180.0f;
            b = (float)*yaw + pad[0].ax * 180.0f * 1.25f;
        }
        *pitch = (int)(a >= 0.0f ? a + 0.5f : a - 0.5f);
        *yaw = (int)(b >= 0.0f ? b + 0.5f : b - 0.5f);
        float sy = -pad[0].stick.y;
        float sx = pad[0].stick.x * 12.0f;
        v[0] = m[2] * sy * 12.0f + m[0] * 0.5f * sx;
        v[1] = m[5] * sy * 12.0f + m[3] * 0.5f * sx;
        v[2] = m[8] * sy * 12.0f + m[6] * 0.5f * sx;
    }
    BuildMatrix(worldCameraPos[0] + v[0], worldCameraPos[1] + v[1], worldCameraPos[2] + v[2], 0);
}
#endif

#ifdef NONMATCHING
// NONMATCHING: draft, see the notes in the body; not compared closely yet.
struct TgtObject {
    char pad[0x10];
    Point3 pos;
};
struct TgtCreature {
    char pad[0x10];
    Point3 pos;
    char pad2[0x530 - 0x1C];
    TgtObject *obj;
};
struct TgtPlayer {
    char pad[0xAC];
    float health;
    char pad2[0x5570 - 0xB0];
    TgtCreature *creature;
    char pad3[0x5DB0 - 0x5574];
};
extern char netNetworkMode;
extern char MC_SavingOrLoading;
extern short netSlotUsed[];
int netPlayerIsLocal(int);
void matTransform(Point3 *out, Matrix34 *m, Point3 *in);
void matUntransform34Vec(Point3 *out, Matrix34 *m, Point3 *in);

// Works out the point the camera looks at (out) from the players: one follow target, the cutscene object, or the middle of
// all local players; with several players it also sets the spread (fCC, fD0, fD4) the zoom uses. Returns 0 when there is
// nobody to follow.
int Camera::obtainTarget(Point3 *out)
{
    TgtPlayer *pl = (TgtPlayer *)player;
    Point3 p[4];
    Point3 c;
    int i;
    for (i = 0; i < nmPlayers; i++) {
        if (netPlayerIsLocal(i) && pl[i].health != 0.0f && pl[i].creature)
            break;
    }
    if (localNmPlayersAlive == 0) {
        if (!netNetworkMode)
            return 0;
        if (nmPlayersAlive == 0 && !netSlotUsed[netCamPlayer])
            return 0;
        if (!pl[netCamPlayer].creature)
            return 0;
        hudDisplayNetCamToggle = 1;
        out->x = pl[netCamPlayer].creature->pos.x;
        out->y = pl[netCamPlayer].creature->pos.y;
        out->z = pl[netCamPlayer].creature->pos.z + fFC;
        return 1;
    }
    netCamPlayer = i;
    if (((int *)this)[0x64 / 4]) {
        TgtObject *o = pl[playersAlive[0]].creature->obj;
        float s = zoomDist * 0.125f;
        float dx = -worldCameraMatrix[1] * s;
        float dy = -worldCameraMatrix[4] * s;
        float dz = -worldCameraMatrix[7] * s;
        out->x = o->pos.x;
        out->y = o->pos.y;
        out->z = o->pos.z;
        out->z += dz;
        out->x += dx;
        out->y += dy;
        return 1;
    }
    if (nmPlayers != 0 && (f48 == 0 || MC_SavingOrLoading)) {
        float lo = -100000.0f;
        float hi = 100000.0f;
        int k, minX = 0, minY = 0, maxX = 0, maxY = 0;
        for (k = 0; k < localNmPlayersAlive; k++) {
            matTransform(&p[k], (Matrix34 *)worldCameraMatrix, &pl[localPlayersAlive[k]].creature->pos);
            p[k].x /= p[k].z;
            p[k].y /= p[k].z;
            if (p[k].z < hi)
                hi = p[k].z;
            if (lo < p[k].z)
                lo = p[k].z;
        }
        for (k = 1; k < localNmPlayersAlive; k++) {
            if (p[minX].x > p[k].x)
                minX = k;
            if (p[minY].y > p[k].y)
                minY = k;
            if (p[maxX].x < p[k].x)
                maxX = k;
            if (p[maxY].y < p[k].y)
                maxY = k;
        }
        {
            float depth = (lo + hi) * 0.5f;
            float dx = p[maxX].x - p[minX].x;
            float dy = p[maxY].y - p[minY].y;
            c.z = depth;
            c.x = (p[minX].x + p[maxX].x) * 0.5f * depth;
            c.y = (p[maxY].y + p[minY].y) * 0.5f * depth;
            fCC = dx < 0 ? -dx : dx;
            if (fCC > 1.0f)
                fCC = 1.0f;
            fD0 = dy < 0 ? -dy : dy;
            if (fD0 > 1.0f)
                fD0 = 1.0f;
            fD4 = fCC * fCC + fD0 * fD0;
            if (fD4 > 1.0f)
                fD4 = 1.0f;
        }
        matUntransform34Vec(out, (Matrix34 *)worldCameraMatrix, &c);
        out->x += worldCameraPos[0];
        out->y += worldCameraPos[1];
        out->z += worldCameraPos[2];
    } else {
        int k;
        out->x = 0.0f;
        out->z = 0.0f;
        out->y = 0.0f;
        for (k = 0; k < localNmPlayersAlive; k++) {
            out->x += pl[localPlayersAlive[k]].creature->pos.x;
            out->y += pl[localPlayersAlive[k]].creature->pos.y;
            out->z += pl[localPlayersAlive[k]].creature->pos.z;
        }
        out->z /= (float)localNmPlayersAlive;
        out->x /= (float)localNmPlayersAlive;
        out->y /= (float)localNmPlayersAlive;
    }
    out->z += fFC;
    return 1;
}
#endif

#ifdef NONMATCHING
// NONMATCHING: draft; the split-screen correction block (the one that projects the step on the view axes) is left as just
// enforceMaxSpeed, so it is short of the real size.
extern int gamePlayersPresent;
float rayHit(Point3 *, Point3 *, Point3 *, Point3 *);

// The usual per-frame camera: eases towards the target (or snaps on a reset), lets the user zoom, turn and pitch, builds the
// matrix, then pulls the camera in when something is between it and the target.
void Camera::doNormalCam()
{
    TgtPlayer *pl = (TgtPlayer *)player;
    float *pos = (float *)this + 0x24 / 4;
    float *tgt = (float *)this + 0x18 / 4;
    float d[3];
    int i;
    f160 = localNmPlayersAlive >= 2;
    ((int *)this)[0x64 / 4] = 0;
    if (localNmPlayersAlive != 0 && pl[localPlayersAlive[0]].creature->obj != 0) {
        TgtObject *o = pl[playersAlive[0]].creature->obj;
        for (i = 1; i < nmPlayersAlive; i++) {
            if (pl[playersAlive[i]].creature->obj != o)
                break;
        }
        if (i == nmPlayersAlive)
            ((int *)this)[0x64 / 4] = 1;
    }
    if (!gamePlayersPresent) {
        f48 = 0;
        return;
    }
    if (f16C == 0 && !obtainTarget((Point3 *)tgt))
        return;
    if (f16C > 0)
        f16C--;
    if (f60 && localNmPlayersAlive != f16E && !netNetworkMode) {
        playerCountChanged();
        f16E = localNmPlayersAlive;
    }
    if (f48 == 0) {
        if (fC8 != 0.0f) {
            fC8 = fC8 - fC8 * 0.05f * 0.9999999f;
            if (fC8 < 0.02f)
                fC8 = 0.0f;
        }
    }
    if (f48 != 0 || f16D != 0) {
        pos[0] = tgt[0];
        pos[1] = tgt[1];
        pos[2] = tgt[2];
        doUserZoom();
    } else {
        float kz = f9C != 0.0f ? 0.29994f : 0.059988f;
        float s = 1.0f - fC8;
        d[0] = (tgt[0] - pos[0]) * 0.99998295f * s;
        d[1] = (tgt[1] - pos[1]) * 0.99998295f * s;
        d[2] = (tgt[2] - pos[2]) * kz * s;
        if (f160 && !((int *)this)[0x64 / 4] && fC8 == 0.0f)
            enforceMaxSpeed((Point3 *)d);
        pos[0] += d[0];
        f44 = f40;
        pos[1] += d[1];
        pos[2] += d[2];
        f40 = determineBestController();
        if (f60) {
            checkYawReset();
            doUserZoom();
            doUserYaw();
            doAutoPitch();
        }
    }
    BuildMatrix(worldCameraPos[0], worldCameraPos[1], worldCameraPos[2], 0);
    {
        float dist;
        float *m = worldCameraMatrix;
        if (fA4 != -1.0f) {
            Point3 dir, up, down;
            dir.x = -m[2];
            dir.y = -m[5];
            dir.z = -m[8];
            up.x = 0.0f;
            up.y = 0.0f;
            up.z = fA4;
            down.x = 0.0f;
            down.y = 0.0f;
            down.z = -1.0f;
            dist = rayHit((Point3 *)pos, &dir, &up, &down);
            if (zoomDist < dist)
                dist = zoomDist;
        } else {
            dist = zoomDist;
        }
        BuildMatrix(pos[0] - dist * m[2], pos[1] - dist * m[5], pos[2] - dist * m[8], 0);
    }
    if (f48 != 0)
        doAutoPitch();
    f48 = 0;
    if (f16D != 0)
        f16D--;
}
#endif

#ifdef NONMATCHING
// NONMATCHING: draft; the choice of side when several players stand around the speaker only handles the generic case (first
// free slot of the three), not the special cases that use distanceToPlane.
struct SwoopObj {
    char pad[0x10];
    Point3 pos;
    char pad2[0x38 - 0x1C];
    short heading;
};
extern "C" char *findTagString__10GameObjectPci(GameObject *, char *, int);
float distanceToPlane(Point3 *, Point3 *, Point3 *);

// Starts the camera swoop towards an object in dialog: places the end point beside it (on the side with nobody standing when
// flip is set), using the optional "dialogOffset" tag, and records where the swoop starts from.
void Camera::StartDialogSwoop(GameObject *obj, int flip)
{
    SwoopObj *o = (SwoopObj *)obj;
    TgtPlayer *pl = (TgtPlayer *)player;
    short *sh = (short *)this;
    float *f = (float *)this;
    float side[3], d[3], perp[3], a[3], b[3];
    float up[3] = {0.0f, 0.0f, 1.0f};
    int ox, oy, oyaw, oscale;
    int slot[3];
    int turn = 0;
    char *tag = findTagString__10GameObjectPci(obj, "dialogOffset", 0);
    if (tag) {
        sscanf(tag, "%d,%d,%d,%d", &ox, &oy, &oscale, &oyaw);
    } else {
        ox = 0;
        oyaw = 0;
        oy = 0;
    }
    if (flip) {
        int i, n;
        side[0] = icos(o->heading + 0x4000);
        side[1] = isin(o->heading + 0x41c2);
        side[2] = 0.0f;
        slot[0] = slot[1] = slot[2] = 0;
        for (i = 0; i < nmPlayersAlive; i++) {
            Point3 *p = &pl[playersAlive[i]].creature->pos;
            float vx = p->x - o->pos.x;
            float vy = p->y - o->pos.y;
            float vz = p->z - o->pos.z;
            if (vx * vx + vy * vy + vz * vz < 80.0f) {
                float l;
                float dot;
                vz = 0.0f;
                vy = p->y - o->pos.y;
                l = 1.0f / __builtin_sqrtf(vx * vx + vy * vy);
                vx *= l;
                vy *= l;
                dot = vy * side[1] + vx * side[0];
                if (dot < -0.2f)
                    slot[2] = 1;
                else if (dot > 0.2f)
                    slot[0] = 1;
                else
                    slot[1] = 1;
            }
        }
        n = 0;
        if (slot[0]) {
            n = 1;
            while (n < 3 && slot[n])
                n++;
        }
        if (n == 3)
            n = 1;
        turn = (1 - n) * 0x1770;
    }
    d[0] = icos(o->heading + turn);
    d[1] = isin(o->heading + turn);
    d[2] = 0.0f;
    {
        float l = 1.0f / __builtin_sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        d[0] *= l;
        d[1] *= l;
        d[2] *= l;
    }
    perp[0] = -(up[2] * d[1]);
    perp[1] = up[2] * d[0];
    perp[2] = up[0] * d[1] - up[1] * d[0];
    f[3] = o->pos.x + d[0] * (float)(ox + 0x50) + perp[0] * (float)oscale;
    f[4] = o->pos.y + d[1] * (float)(ox + 0x50) + perp[1] * (float)oscale;
    f[5] = o->pos.z + (float)(oy + 0x46) + perp[2] * (float)oscale;
    sh[0x7A / 2] = (unsigned short)oyaw + 0xFA0;
    sh[0x78 / 2] = -(unsigned short)((unsigned short)o->heading + turn + 0x4000);
    f[0] = worldCameraPos[0];
    f[1] = worldCameraPos[1];
    f[2] = worldCameraPos[2];
    sh[0x7C / 2] = sh[0x6A / 2];
    sh[0x76 / 2] = sh[0x68 / 2];
    a[0] = icos(sh[0x76 / 2]);
    a[1] = isin(sh[0x76 / 2]);
    a[2] = 1.0f;
    b[0] = icos(sh[0x78 / 2]);
    b[1] = isin(sh[0x78 / 2]);
    b[2] = 1.0f;
    {
        float l = 1.0f / __builtin_sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
        a[0] *= l;
        a[1] *= l;
        a[2] *= l;
        l = 1.0f / __builtin_sqrtf(b[0] * b[0] + b[1] * b[1] + b[2] * b[2]);
        b[0] *= l;
        b[1] *= l;
        b[2] *= l;
    }
    f[0xAC / 4] = 1.0f - (a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + 1.0f) * 0.5f;
    {
        float dx = f[0] - f[3];
        float dy = f[1] - f[4];
        float dz = f[2] - f[5];
        if (dx * dx + dy * dy + dz * dz > 354.0f)
            f[0xAC / 4] = 0.85f;
    }
    f[0xA8 / 4] = 0.0f;
}
#endif

#ifdef NONMATCHING
// NONMATCHING: draft; the pitch the camera settles at comes from five hitscans per player (flags at 0x100 + player * 24 +
// ring * 6 + step), then the pitch is eased towards it. Not compared closely yet.
struct Matrix33 {
    float m[9];
};
struct _worldHeader;
short iatan2(float y, float x);
void matIdent(Matrix33 *m);
void matRot(Matrix33 *m, int axis, short ang);
void matUntransform(Point3 *out, Matrix33 *m, Point3 *in);
float worldHitscan(_worldHeader *w, Point3 from, Point3 to, float dist, int flags);

void Camera::doAutoPitch()
{
    int ids[4];
    int n;
    if (netNetworkMode && nmPlayersAlive) {
        if (localNmPlayersAlive) {
            n = localNmPlayersAlive;
            for (int i = 0; i < n; i++)
                ids[i] = localPlayersAlive[i];
        } else {
            if (netCamPlayer == -1)
                return;
            ids[0] = netCamPlayer;
            n = 1;
        }
    } else {
        n = localNmPlayersAlive;
        if (!n)
            return;
        for (int i = 0; i < n; i++)
            ids[i] = localPlayersAlive[i];
    }
    int span = n * 4;
    float ring = f160 ? 12000.0f : fD8 * 6000.0f + 4000.0f;
    char *self = (char *)this;
    do {
        int k = (f4C % span) / 4;
        int j = f4C % 4;
        TgtCreature *cr = ((TgtPlayer *)player)[ids[k]].creature;
        if (!cr)
            return;
        Point3 c = cr->pos;
        float sx, sy;
        if (f160) {
            sx = c.x;
            sy = c.y;
        } else {
            sx = ((float *)this)[0x18 / 4];
            sy = ((float *)this)[0x1C / 4];
        }
        Point3 d;
        d.x = worldCameraPos[0] - sx;
        d.y = worldCameraPos[1] - sy;
        d.z = 0.0f;
        float il = 1.0f / __builtin_sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        d.x *= il;
        d.y *= il;
        d.z *= il;
        Point3 up;
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = d.z;
        Point3 from;
        from.x = c.x;
        from.y = c.y;
        from.z = c.z + 40.0f;
        short yaw = (short)(iatan2(d.x, d.y) + (int)(ring * 0.5f) - (int)((float)j * (ring * 0.25f)));
        short *step = (short *)this + 0x80 / 2;
        for (int s = 1; s < 6; s++) {
            Matrix33 m;
            Point3 to;
            matIdent(&m);
            matRot(&m, 0, (short)(*step++ + 0x3FD3));
            matRot(&m, 2, yaw);
            matUntransform(&to, &m, &up);
            float r = worldHitscan((_worldHeader *)world, from, to, ((float *)this)[0xB4 / 4], 0);
            self[0x100 + ids[k] * 24 + j * 6 + s] = 0.0f < r;
        }
        f4C++;
    } while ((f48 || f16D) && f4C < span);

    int a3 = 6;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < 4; j++)
            for (int s = 5; s > 0; s--)
                if (self[0x100 + ids[i] * 24 + j * 6 + s] && s < a3)
                    a3 = s;

    short pitchNow;
    if (f9C != 0.0f) {
        f98 = 0.0f;
        short lo = ((short *)this)[0x72 / 2];
        short lv = levelPitch[zoomLevel];
        if (lv < lo)
            lo = lv;
        pitchNow = (short)((int)(pitch + (float)(lo - pitch) * zoomMag));
    } else {
        int lim = a3 - (f160 ? 2 : 1);
        if (lim < 0)
            lim = 0;
        short goal = 0x3FFF - zoomSteps[lim];
        ((short *)this)[0x72 / 2] = goal;
        short lv = levelPitch[zoomLevel];
        float lo = lv < goal ? lv : goal;
        short want = lo >= 0.0f ? (short)(int)(lo + 0.5f) : (short)(int)(lo - 0.5f);
        pitchNow = ((short *)this)[0x6A / 2];
        if (f48) {
            f98 = 0.0f;
            pitchNow = want;
        } else {
            if (f160) {
                if (pitchNow < want)
                    f98 = (float)((double)f98 + (double)(want - pitchNow) * 0.001 * 0.9999999403953552);
                else if (want < pitchNow)
                    f98 = f98 + (float)(want - pitchNow) * 0.001f * 0.99999994f;
                float v = f98 * 0.95f * (1.0f - fD4 * fD4 * fD4);
                f98 = v < 35.0f ? v : 35.0f;
                if (f98 < -15.0f)
                    f98 = -15.0f;
            } else {
                if (pitchNow < want) {
                    float t = (float)want * 6.25e-5f;
                    t = t < 1.0f ? t : 1.0f;
                    t = 0.0f > t ? 0.0f : t;
                    f98 = f98 + (float)(want - pitchNow) * 0.99999994f * ((fD8 * 0.008f + 0.002f) * t);
                } else if (want < pitchNow) {
                    f98 = f98 + (float)(want - pitchNow) * 0.001f * 0.99999994f;
                }
                f98 = f98 * 0.92f;
                float hi = ((float *)this)[0xDC / 4 + a3];
                f98 = hi < f98 ? hi : f98;
                float lw = ((float *)this)[0xE8 / 4 + a3];
                f98 = lw > f98 ? lw : f98;
            }
            if (f98 > 0.0f) {
                float cap = (float)(0x3FFF - pitchNow) * 0.05f;
                f98 = cap < f98 ? cap : f98;
            }
            pitchNow = (short)(pitchNow + (int)(f98 * 0.99999994f));
            pitch = pitchNow;
        }
    }
    ((short *)this)[0x6A / 2] = pitchNow;
}

// NONMATCHING: draft; turns the camera from the right stick (or eases it towards a goal yaw), f3C being the current turn speed.
// 230/371 aligned, size 0x5a4 vs 0x5d4.
extern int gameCombatCamera;
extern int gameReverseCameraYaw;
extern "C" float powf(float, float);
int netGetLocalPlayerNm(int);
int hudGetFadeIconPos(int, int);

void Camera::doUserYaw()
{
    if (levelFlags & 0x2000000)
        return;
    if (f9C != 0.0f)
        return;
    int idx = f40;
    int clampIt = 1;
    int steady = 0;
    int fade = 0;
    int dir;
    short *yaw = &((short *)this)[0x68 / 2];
    double ad = pad[idx].ax;
    if (ad < 0)
        ad = 0 - ad;
    float absAx = (float)ad;
    if (f38) {
        fastestRotDirection(*yaw, targetYaw, &dir);
        if (dir < 1000) {
            float v = f3C * 0.85f;
            f3C = v >= 0.0f ? (int)(v + 0.5f) : (int)(v - 0.5f);
            if (f3C < 50)
                f38 = 0;
        } else {
            f3C += f38 * 70;
        }
    } else if (((int *)this)[0x64 / 4]) {
        short cur = *yaw;
        YawCreature *cr = ((YawPlayer *)player)[netGetLocalPlayerNm(0)].creature;
        clampIt = 0;
        fade = 1;
        int r = fastestRotDirection(cur, 0x3FFF - (unsigned short)cr->heading, &dir);
        float m = (float)dir * 0.00025f;
        m = 1.0f < m ? 1.0f : m;
        f3C = (short)(int)((float)r * 70.0f * m);
    } else if (0.01f < absAx) {
        if (localNmPlayersAlive >= 3) {
            fade = 1;
        } else if (f160 && 0.7f < fD4) {
            f3C = (short)(int)((float)f3C * 0.95f);
            fade = 1;
        } else {
            float s = powf(absAx, 0.95f) * 70.0f * 8.0f;
            if (pad[idx].ax < 0.0f)
                s = -s;
            if (gameReverseCameraYaw)
                s = -s;
            f3C = (short)(int)((float)f3C + (s - (float)f3C) * 0.125f);
        }
    } else if (!gameCombatCamera || f160 || zoomLevel || zoomMag != 1.0f || gameControlPaused || localNmPlayersAlive <= 0) {
        steady = 1;
    } else {
        YawCreature *cr = ((YawPlayer *)player)[localPlayersAlive[0]].creature;
        clampIt = 0;
        int r = fastestRotDirection(*yaw, 0x3FFF - (unsigned short)cr->heading, &dir);
        float m = (float)dir * 6.25e-5f;
        m = 1.0f < m ? 1.0f : m;
        short v = (short)(int)((float)r * 124.0f * powf(m, 2.0f));
        float mag = pad[idx].stick.x * pad[idx].stick.x + pad[idx].stick.y * pad[idx].stick.y;
        short w = (short)(int)((float)v * mag);
        f3C = (short)(int)((float)f3C + ((float)w - (float)f3C) * 0.1f);
    }
    if (clampIt) {
        int c = f3C;
        if (c < -0x99)
            c = -0x99;
        if (c > 0x99)
            c = 0x99;
        f3C = c;
    }
    if (steady && f3C) {
        int v = f3C - (short)(int)((float)f3C * 0.25f);
        if (v >= -19 && v <= 19)
            v = 0;
        f3C = v;
    }
    if (fade && absAx > 0.5f) {
        fadeTimer[f40][0] = 0x78;
        fadeIconY[f40][0] = hudGetFadeIconPos(f40, 0);
    }
    *yaw += (short)(int)((float)f3C * 0.99999994f);
}
#endif

// moveCamera (unit main/playerSelectionStart): one frame of the camera move between two selection positions: the hermite blend of the
// camera position, the interpolated scene light and the yaw and pitch of the game camera.
#include "net.h"
#include "math3d.h"

struct V3 {
    float x, y, z;
};
struct LightInfo {
    float f[8];
};

extern V3 p1, p2, v1, v2;
extern int src, dst;
extern float delta;
extern float hermiteTime;
extern float hermDeltaScale;
extern float D_00482318;
extern float D_0048231C;
extern unsigned short pitch1, pitch2;
extern unsigned short yaws[];
extern LightInfo lightInfo[];
extern Matrix33 lightMats[];
extern Camera *gameCam;

void evalHermite3D(float t, Point3 *p0, Point3 *p1, Point3 *m0, Point3 *m1, Point3 *out);
void getTweeks(int i, short *a, short *b, Point3 *out);
void initPosition(int a, int b);
void matRot(Matrix33 *m, int axis, short ang);
short lerpShortRot(short a, short b, float t, float c, float d);
void cameraSetYaw(Camera *c, int v) asm("SetYaw__6Camerai");
void cameraSetPitch(Camera *c, int v) asm("SetPitch__6Camerai");
void cameraBuildMatrix(Camera *c, float a, float b, float d, Point3 *p) asm("BuildMatrix__6CamerafffP6Point3");
void lightSetSceneLights(V3 dir, int r, int g, int b, int a, int ar, int ag, int ab, int aa, int level) asm("lightSetSceneLights__FG6Point3iiiiiiiii");

static inline int roundF(float f)
{
    return (int)(f >= 0.0f ? f + 0.5f : f - 0.5f);
}

#ifdef NONMATCHING
// NONMATCHING draft, 231/483 aligned (0x6c8 vs 0x78c; ours keeps fewer float constants live across the calls and schedules the light
// rounding differently; the struct names are unit-private): written from the asm and the m2c output (blend the two camera anchors with a
// hermite curve, rotate the camera light by the blended light angles, blend the light colours, then yaw/pitch with lerpShortRot).
int moveCamera(void)
{
    V3 t1, t2, a, b, d, up, l1, l2, light;
    short s90, s92, s94, s96;
    Matrix33 m;
    float t;
    int ret = 1;

    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    if (delta == 0.0f)
        ret = 0;
    if (delta > 0.0f && dst == src)
        hermiteTime = 1.0f;
    if (delta < 0.0f && dst == src)
        hermiteTime = 0.0f;
    getTweeks(src, &s90, &s94, (Point3 *)&t1);
    getTweeks(dst, &s92, &s96, (Point3 *)&t2);
    a.x = p1.x + t1.x;
    a.y = p1.y + t1.y;
    a.z = p1.z + t1.z;
    b.x = p2.x + t2.x;
    b.y = p2.y + t2.y;
    b.z = p2.z + t2.z;
    evalHermite3D(hermiteTime, (Point3 *)&a, (Point3 *)&b, (Point3 *)&v1, (Point3 *)&v2, (Point3 *)&d);
    t = evalHermite(hermiteTime, 0.0f, 1.0f, 0.5f, 0.5f);
    m = lightMats[src];
    matRot(&m, 2, (short)(lightInfo[src].f[1] * D_00482318 * 65536.0f));
    matRot(&m, 0, (short)(lightInfo[src].f[0] * D_00482318 * 65536.0f));
    matTransform((Point3 *)&l1, &m, (Point3 *)&up);
    m = lightMats[dst];
    matRot(&m, 2, (short)(lightInfo[dst].f[1] * D_00482318 * 65536.0f));
    matRot(&m, 0, (short)(lightInfo[dst].f[0] * D_00482318 * 65536.0f));
    matTransform((Point3 *)&l2, &m, (Point3 *)&up);
    light.x = l1.x + (l2.x - l1.x) * t;
    light.y = l1.y + (l2.y - l1.y) * t;
    light.z = l1.z + (l2.z - l1.z) * t;
    {
        float *f1 = lightInfo[src].f;
        float *f2 = lightInfo[dst].f;
        lightSetSceneLights(light, roundF(f1[2] + (f2[2] - f1[2]) * t), roundF(f1[3] + (f2[3] - f1[3]) * t),
                            roundF(f1[4] + (f2[4] - f1[4]) * t), 0, roundF(f1[5] + (f2[5] - f1[5]) * t),
                            roundF(f1[6] + (f2[6] - f1[6]) * t), roundF(f1[7] + (f2[7] - f1[7]) * t), 0, 0x80);
    }
    cameraSetYaw(gameCam, lerpShortRot(yaws[src] + s90, yaws[dst] + s92, t, -1.0f, -1.0f));
    cameraSetPitch(gameCam, lerpShortRot(pitch1 + s94, pitch2 + s96, t, -1.0f, -1.0f));
    cameraBuildMatrix(gameCam, d.x, d.y, d.z, 0);
    t = hermiteTime + delta * hermDeltaScale * D_0048231C;
    if (!(t > 1.0f)) {
        hermiteTime = t;
    } else {
        hermiteTime = 0.0f;
        delta = 0.0f;
        initPosition(dst, src);
        t = hermiteTime;
    }
    if (t < 0.0f) {
        hermiteTime = 0.0f;
        delta = 0.0f;
    }
    return ret;
}
#endif

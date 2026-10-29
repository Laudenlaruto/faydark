// Lighting (main/Light).
#include "light.h"

#ifdef NONMATCHING
// 69/71: only `move a2,sp` and `lui v0,%hi(charDirectDir)` are scheduled in the opposite order.
void transformSceneLightTask()
{
    matTransform34Vec(&scene.dirA, &worldCameraMatrix, &scene.dir0);
    scene.dirA.z = -scene.dirA.z;
    Point3 v;
    Point3 *pv = &v;
    v.x = -scene.dir0.x;
    v.y = -scene.dir0.y;
    v.z = scene.dir0.z * 0.5f;
    float inv = 1.0f / sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    charDirectDir = scene.dirA;
    v.x = v.x * inv;
    v.y = v.y * inv;
    v.z = v.z * inv;
    matTransform34Vec(&scene.dirB, &worldCameraMatrix, pv);
    scene.dirB.z = -scene.dirB.z;
    charDirectDir2 = scene.dirB;
}
#endif

void lightSetSceneLights(Point3 dir, int r, int g, int b, int a, int ar, int ag, int ab, int aa, int level)
{
    float inv = 1.0f / sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    dir.x = dir.x * inv;
    dir.y = dir.y * inv;
    dir.z = dir.z * inv;
    scene.dir0 = dir;
    scene.ambient[3] = aa;
    scene.colC[0] = r;
    scene.colC[1] = g;
    scene.colC[2] = b;
    scene.colC[3] = a;
    scene.ambient[0] = ar;
    scene.ambient[1] = ag;
    scene.ambient[2] = ab;
    scene.colB[3] = aa;
    scene.colA[0] = r;
    scene.colA[1] = g;
    scene.colA[2] = b;
    scene.colA[3] = a;
    scene.colB[0] = ar;
    scene.colB[1] = ag;
    scene.colB[2] = ab;
    scene.pad34 = level;
    transformSceneLightTask();
    lightResetOptionalParams();
}

void lightPushSceneLights(Point3 dir, int r, int g, int b, int a, int ar, int ag, int ab, int aa, int level)
{
    if (interfaceMode <= 0) {
        interfaceMode++;
        Point3 d = dir;
        Point3 *pd = &d;
        savedScene = scene;
        float inv = 1.0f / sqrtf(pd->x * pd->x + d.y * d.y + d.z * d.z);
        pd->x = pd->x * inv;
        d.y = d.y * inv;
        d.z = d.z * inv;
        scene.dir0 = d;
        scene.colC[0] = r;
        scene.colC[1] = g;
        scene.colC[2] = b;
        scene.colC[3] = a;
        scene.ambient[0] = ar;
        scene.ambient[3] = aa;
        scene.colA[0] = r;
        scene.colA[1] = g;
        scene.colA[2] = b;
        scene.colA[3] = a;
        scene.colB[0] = ar;
        scene.ambient[1] = ag;
        scene.ambient[2] = ab;
        scene.colB[1] = ag;
        scene.colB[2] = ab;
        scene.colB[3] = aa;
        scene.pad34 = level;
        transformSceneLightTask();
        lightResetOptionalParams();
    }
}

void lightInit()
{
    Point3 v;
    v.x = -1.0f;
    v.y = -1.0f;
    v.z = 1.0f;
    Point3 d = v;
    Point3 *pd = &d;
    float inv = 1.0f / sqrtf(pd->x * pd->x + d.y * d.y + d.z * d.z);
    pd->x = pd->x * inv;
    d.y = d.y * inv;
    d.z = d.z * inv;
    scene.dir0 = d;
    scene.colC[0] = 0x40;
    scene.colC[1] = 0x46;
    scene.colC[2] = 0x50;
    scene.colA[0] = 0x40;
    scene.colA[1] = 0x46;
    scene.colA[2] = 0x50;
    scene.pad34 = 0x80;
    scene.ambient[0] = 0x20;
    scene.ambient[1] = 0x20;
    scene.ambient[2] = 0x20;
    scene.ambient[3] = 0;
    scene.colA[3] = 0;
    scene.colB[0] = 0x20;
    scene.colB[1] = 0x20;
    scene.colB[3] = 0;
    scene.colB[2] = 0x20;
    scene.colC[3] = 0;
    transformSceneLightTask();
    lightResetOptionalParams();
    engineAddTask(transformSceneLightTask, 12, (char *)D_00461DD0, 0);
}

void lightSetColorScale(float r, float g, float b)
{
    charScaleR = r;
    charScaleG = g;
    charScaleB = b;
    charAmbient[0] = (int)(charAmbient[0] * r);
    charAmbient[1] = (int)(charAmbient[1] * g);
    charAmbient[2] = (int)(charAmbient[2] * b);
    charDirect[0] = (int)(charDirect[0] * r);
    charDirect[1] = (int)(charDirect[1] * g);
    charDirect[2] = (int)(charDirect[2] * b);
    charDirect2[0] = (int)(charDirect2[0] * r);
    charDirect2[1] = (int)(charDirect2[1] * g);
    charDirect2[2] = (int)(charDirect2[2] * b);
}

void lightResetOptionalParams()
{
    float k = D_0047FCB8;
    charAmbient[0] = scene.colB[0];
    charAmbient[1] = scene.colB[1];
    charAmbient[2] = scene.colB[2];
    charAmbient[3] = scene.colB[3];
    charDirect[0] = scene.colA[0];
    charDirect[1] = scene.colA[1];
    charDirect[2] = scene.colA[2];
    charDirect[3] = scene.colA[3];
    charDirect2[0] = (int)(scene.ambient[0] * k);
    charDirect2[1] = (int)(scene.ambient[1] * k);
    charDirect2[2] = (int)(scene.ambient[2] * k);
    charDirect2[3] = scene.colA[3];
    charScaleB = 1.0f;
    charScaleG = 1.0f;
    charScaleR = 1.0f;
    if (interfaceMode >= 10)
        interfaceMode -= 10;
    charDirectDir = scene.dirA;
    charDirectDir2 = scene.dirB;
    ambientOnly = 0;
    disableVolumetricLighting = 0;
}

static inline void lightUnlink(Light *l)
{
    if (l->prev)
        l->prev->next = l->next;
    if (l->next)
        l->next->prev = l->prev;
}

void findLightsAtPoint(Point3 pos, Light **out, int max)
{
    int n = 0;
    int x0 = ((int)pos.y + 0x2BD4) >> 8;
    int x1 = ((int)pos.y + 0x2E2C) >> 8;
    int y0 = ((int)pos.x + 0x2BD4) >> 8;
    int y1 = ((int)pos.x + 0x2E2C) >> 8;
    x0 = x0 >= 0 ? x0 : 0;
    y0 = y0 >= 0 ? y0 : 0;
    y1 = y1 >= 0x5A ? 0x59 : y1;
    x1 = x1 >= 0x5A ? 0x59 : x1;
    for (int cy = x0; cy <= x1; cy++) {
        for (int cx = y0; cx <= y1; cx++) {
            for (Light *l = lightGrid[cy * 0x5A + cx]; l; l = l->next) {
                float r = l->radius;
                if (l->x + r < pos.x || pos.x < l->x - r)
                    continue;
                if (l->y + r < pos.y || pos.y < l->y - r)
                    continue;
                if (l->z + r < pos.z || pos.z < l->z - r)
                    continue;
                if (n < max - 1 && l->mode == interfaceMode)
                    out[n++] = l;
            }
        }
    }
    out[n] = 0;
}

void findLightsInBox_forWorld(Box box, Light **out, int max)
{
    int n = 0;
    int x0 = ((int)box.min.y + 0x2BD4) >> 8;
    int x1 = ((int)box.max.y + 0x2E2C) >> 8;
    int y0 = ((int)box.min.x + 0x2BD4) >> 8;
    int y1 = ((int)box.max.x + 0x2E2C) >> 8;
    x0 = x0 >= 0 ? x0 : 0;
    y0 = y0 >= 0 ? y0 : 0;
    y1 = y1 >= 0x5A ? 0x59 : y1;
    x1 = x1 >= 0x5A ? 0x59 : x1;
    for (int cy = x0; cy <= x1; cy++) {
        for (int cx = y0; cx <= y1; cx++) {
            for (Light *l = lightGrid[cy * 0x5A + cx]; l; l = l->next) {
                float r = l->worldRadius;
                if (r == 0.0f)
                    continue;
                if (l->x + r < box.min.x || box.max.x < l->x - r)
                    continue;
                if (l->y + r < box.min.y || box.max.y < l->y - r)
                    continue;
                if (l->z + r < box.min.z || box.max.z < l->z - r)
                    continue;
                if (n < max - 1 && l->mode == interfaceMode)
                    out[n++] = l;
            }
        }
    }
    out[n] = 0;
}

Light::~Light()
{
    lightUnlink(this);
    prev = 0;
    next = 0;
}

static inline void lightLink(Light *l)
{
    int cx = ((int)l->x + 0x2D00) >> 8;
    int cy = ((int)l->y + 0x2D00) >> 8;
    Light *slot;
    if ((unsigned)cx < 0x5A && cy >= 0 && cy < 0x5A)
        slot = (Light *)&lightGrid[cy * 0x5A + cx];
    else
        slot = (Light *)&offTheGrid_00486848;
    l->next = slot->next;
    l->prev = slot;
    slot->next = l;
    if (l->next)
        l->next->prev = l;
}

void lightAdd(Light *l)
{
    lightUnlink(l);
    int cx = ((int)l->x + 0x2D00) >> 8;
    int cy = ((int)l->y + 0x2D00) >> 8;
    l->prev = 0;
    l->next = 0;
    Light *slot;
    if ((unsigned)cx < 0x5A && cy >= 0 && cy < 0x5A)
        slot = (Light *)&lightGrid[cy * 0x5A + cx];
    else
        slot = (Light *)&offTheGrid_00486848;
    l->next = slot->next;
    l->prev = slot;
    slot->next = l;
    if (l->next)
        l->next->prev = l;
}

void lightActivate(Light *l)
{
    lightUnlink(l);
    int cx = ((int)l->x + 0x2D00) >> 8;
    int cy = ((int)l->y + 0x2D00) >> 8;
    l->prev = 0;
    l->next = 0;
    Light *slot;
    if ((unsigned)cx < 0x5A && cy >= 0 && cy < 0x5A)
        slot = (Light *)&lightGrid[cy * 0x5A + cx];
    else
        slot = (Light *)&offTheGrid_00486848;
    l->next = slot->next;
    l->prev = slot;
    slot->next = l;
    if (l->next)
        l->next->prev = l;
}

void lightDeactivate(Light *l)
{
    lightUnlink(l);
    l->prev = 0;
    l->next = 0;
}

void lightUpdatePosition(Light *l)
{
    if (l->prev) {
        lightUnlink(l);
        lightLink(l);
    }
}

void lightGetAmbient(short *out)
{
    out[0] = scene.ambient[0];
    out[1] = scene.ambient[1];
    out[2] = scene.ambient[2];
    out[3] = scene.ambient[3];
}

void lightSetCharLightBoost(float)
{
}

void lightDisableVolumetricLighting()
{
    disableVolumetricLighting = 1;
}

void lightSetAmbientOffset(short *offset)
{
    charAmbient[0] = maxInt(scene.ambient[0] + offset[0], 0);
    charAmbient[1] = maxInt(scene.ambient[1] + offset[1], 0);
    charAmbient[2] = maxInt(scene.ambient[2] + offset[2], 0);
    charAmbient[3] = maxInt(scene.ambient[3] + offset[3], 0);
}

void lightSetAmbientColor(short *color)
{
    charAmbient[0] = color[0];
    charAmbient[1] = color[1];
    charAmbient[2] = color[2];
    charAmbient[3] = color[3];
}

#ifdef NONMATCHING
// 9/13 aligned with the stores written in retail's emission order (D0,E0,A,D3,D2,D1,E3,E2,E1): the bases are right
// (charDirect[0], charDirect2[0]) but the scheduler emits D1,A,E1,D0,E0,D3,D2,E3,E2. Orders that fix the emission
// (e.g. D3,D2,E0,D1,E3,D0,E2,E1,A) move the base to element 3 instead.
void lightSetAmbientOnly()
{
    charDirect[0] = 0;
    charDirect2[0] = 0;
    ambientOnly = 1;
    charDirect[3] = 0;
    charDirect[2] = 0;
    charDirect[1] = 0;
    charDirect2[3] = 0;
    charDirect2[2] = 0;
    charDirect2[1] = 0;
}
#endif

void lightClear()
{
    interfaceMode = 0;
    lightGlobalCharLightScale(1.0f);
}

void lightPopSceneLights()
{
    if (interfaceMode > 0) {
        interfaceMode--;
        scene = savedScene;
        transformSceneLightTask();
    }
}

void lightSetPrimaryDirectional(Point3 dir, short *color)
{
    charDirect[0] = color[0];
    charDirect[1] = color[1];
    charDirect[2] = color[2];
    charDirect[3] = color[3];
    matTransform34Vec(&charDirectDir, &worldCameraMatrix, &dir);
    charDirectDir.z = -charDirectDir.z;
}

void lightSetSecondaryDirectional(Point3 dir, short *color)
{
    charDirect2[0] = color[0];
    charDirect2[1] = color[1];
    charDirect2[2] = color[2];
    charDirect2[3] = color[3];
    matTransform34Vec(&charDirectDir2, &worldCameraMatrix, &dir);
    charDirectDir2.z = -charDirectDir2.z;
}

void lightDisableLocalLights()
{
    interfaceMode += 10;
}

void lightGlobalCharLightScale(float scale)
{
    globalCharLightScale = scale;
}

#ifdef NONMATCHING
// 118/203 aligned: logic is retail's (2D length and 3D distance sqrt, 63.5f/127 scaling, 3-best selection by
// (int)(dist^2 - r^2) << 7 | index). Retail's frame is 16 bytes bigger (an unused 16-byte local before `found`;
// adding a dummy array makes 141/203 aligned but would be a fake), and the three best-key registers are numbered
// t2/t1/t3 instead of t1/t2/t3.
void lightCharacterShadow(Point3 pos, LightResult *out)
{
    Light *found[32];
    Light *top[3];
    findLightsAtPoint(pos, found, 32);
    int b0 = 0x1000001F;
    int b1 = 0x1000001F;
    int b2 = 0x1000001F;
    for (int i = 0; found[i]; i++) {
        Light *l = found[i];
        Point3 *lp = (Point3 *)&l->x;
        float dx = pos.x - lp->x;
        float dy = pos.y - lp->y;
        float dz = pos.z - lp->z;
        int key = (int)(dx * dx + dy * dy + dz * dz - l->radius * l->radius) << 7 | i;
        int hi = b0 < key ? key : b0;
        b0 = b0 < key ? b0 : key;
        int hi2 = b1 < hi ? hi : b1;
        b1 = b1 < hi ? b1 : hi;
        b2 = b2 < hi2 ? b2 : hi2;
    }
    found[31] = 0;
    top[0] = found[b0 & 0x1F];
    saveBestList[0] = top[0];
    top[1] = found[b1 & 0x1F];
    saveBestList[1] = top[1];
    top[2] = found[b2 & 0x1F];
    saveBestList[2] = top[2];
    saveValid = 1;
    int i = 0;
    for (; i < 3; i++) {
        Light *l = top[i];
        if (!l)
            break;
        Point3 d;
        Point3 *pd = &d;
        pd->x = l->x - pos.x;
        d.y = l->y - pos.y;
        float dz = l->z - pos.z;
        float flat = sqrtf(d.x * d.x + d.y * d.y);
        d.z = dz;
        float dist = sqrtf(d.x * d.x + d.y * d.y + dz * dz);
        if (flat > 63.5f) {
            float s = 127.0f / flat;
            d.y = d.y * s;
            d.x = d.x * s;
        } else {
            d.x = d.x + d.x;
            d.y = d.y + d.y;
        }
        float att = (l->radius - dist) / l->radius;
        att = att > 0.0f ? att : 0.0f;
        att = att < 1.0f ? att : 1.0f;
        out->light[i][0] = (int)d.x;
        out->light[i][1] = (int)d.y;
        out->light[i][2] = (int)(att * 126.0f);
    }
    for (; i < 3; i++)
        out->light[i][2] = 0;
    out->dirX = (int)(scene.dir0.x * 127.0f);
    out->flags = 0x18;
    out->dirY = (int)(scene.dir0.y * 127.0f);
}
#endif

#ifdef NONMATCHING
// 98/160 aligned: the sqrt loop and the k select match; retail keeps 255 in a2 (`move t5,a2` per clamp) and
// schedules the eight scale/clamp/store chains differently, mine re-loads `li 255` into t4 each time.
void lightVU0StoppedProcessing()
{
    float lens[4];
    lightResetOptionalParams();
    float v = (float)(scene.pad34 + 0x800000);
    float *vu0a = (float *)0x1100FFC0;
    vu0a[3] = D_0047FCBC;
    vu0a[2] = v;
    vu0a[0] = v;
    vu0a[1] = v;
    float *vu0b = (float *)0x1100FFD0;
    vu0b[3] = 8388608.0f;
    vu0b[0] = 8388608.0f;
    vu0b[1] = 8388608.0f;
    vu0b[2] = 8388608.0f;
    *(float *)(0x11010000 - 0x54) = worldCameraPos.z * 0.25f;
    float *m = worldCharViewMatrix;
    for (int i = 0; i < 4; i++)
        lens[i] = sqrtf(m[i] * m[i] + m[i + 4] * m[i + 4] + m[i + 8] * m[i + 8]);
    float k = globalCharLightScale;
    if (interfaceMode)
        k = 1.0f;
    int c;
#define SCALE_BYTE(dst, src)       \
    {                              \
        int v = (int)(k * (src));  \
        c = 255;                   \
        if (v < 256)               \
            c = v;                 \
        if (c < 0)                 \
            c = 0;                 \
        dst = c;                   \
    }
    SCALE_BYTE(scene.colA[0], scene.colC[0]);
    SCALE_BYTE(scene.colA[1], scene.colC[1]);
    SCALE_BYTE(scene.colA[2], scene.colC[2]);
    SCALE_BYTE(scene.colA[3], scene.colC[3]);
    SCALE_BYTE(scene.colB[0], scene.ambient[0]);
    SCALE_BYTE(scene.colB[1], scene.ambient[1]);
    SCALE_BYTE(scene.colB[2], scene.ambient[2]);
    SCALE_BYTE(scene.colB[3], scene.ambient[3]);
#undef SCALE_BYTE
    lightResetOptionalParams();
}
#endif

#ifdef NONMATCHING
// 96/154 aligned, same size: loop logic is retail's (rsqrt, 0.25 for the dead second castsFloorLight test, max/min
// clamps); float registers are numbered differently (retail: 0.25f in f8, 1.0f and 0.0f loaded inside the loop,
// accumulators f21 = g, f22 = b, f23 = r).
unsigned lightFloorSprite(Point3 pos)
{
    Light *found[32];
    float g = 0.0f;
    float r = 0.0f;
    float b = 0.0f;
    findLightsAtPoint(pos, found, 32);
    for (int i = 0; found[i]; i++) {
        Light *l = found[i];
        if (!l->castsFloorLight)
            continue;
        Point3 *lp = (Point3 *)&l->x;
        Point3 d;
        Point3 *pd = &d;
        float dx = lp->x - pos.x;
        float dy = lp->y - pos.y;
        float dz = lp->z - pos.z;
        pd->x = dx;
        d.y = dy;
        d.z = dz;
        float distSq = d.x * d.x + d.y * d.y + d.z * d.z;
        float att = (l->radius * l->radius - distSq) * l->intensity;
        if (!l->castsFloorLight)
            att *= 0.25f;
        att = att * (d.z * (1.0f / sqrtf(distSq)));
        att = att > 0.0f ? att : 0.0f;
        att = att < 1.0f ? att : 1.0f;
        b += l->colB * att;
        r += l->colR * att;
        g += l->colG * att;
    }
    float lm = scene.dir0.z;
    if (world)
        lm *= worldQueryLightMap(world, pos);
    lm = lm > 0.0f ? lm : 0.0f;
    g += scene.colC[1] * lm;
    r += scene.colC[0] * lm;
    b += scene.colC[2] * lm;
    g += scene.ambient[1];
    r += scene.ambient[0];
    b += scene.ambient[2];
    g = g > 0.0f ? g : 0.0f;
    g = g < 255.0f ? g : 255.0f;
    r = r > 0.0f ? r : 0.0f;
    r = r < 255.0f ? r : 255.0f;
    b = b > 0.0f ? b : 0.0f;
    b = b < 255.0f ? b : 255.0f;
    return (int)r | (int)g << 8 | (int)b << 16;
}
#endif

#ifdef NONMATCHING
// 38/52 aligned: same stores and constants, but the scheduler orders the stores and the 1.0f/-1.0f/D_0047FCC0 loads
// differently (retail copies 1.0f with mov.s for the loop); permuter best 710.
void lightSetupAmbientWorld(Packet *pkt, int level)
{
    unsigned *p = pkt->cur;
    *p++ = 0x6D048000;
    float *m = (float *)(p + 10);
    m[20] = -1.0f;
    p[8] = 0x1400000E;
    p[34] = 0x14000004;
    ((short *)p)[2] = level;
    m[16] = D_0047FCC0;
    ((short *)p)[0] = level;
    ((short *)p)[1] = level;
    ((short *)p)[3] = 0;
    m[0] = 1.0f;
    m[4] = 0;
    m[8] = 0;
    m[12] = 0;
    pkt->cur = p + 35;
    p[9] = 0x6C06C000;
    short *s = (short *)(p + 2);
    float *f = (float *)(p + 11);
    int i = 2;
    do {
        i--;
        s[0] = 0;
        s[1] = 0;
        s[2] = 0;
        s[3] = 0;
        s += 4;
        f[0] = 1.0f;
        f[4] = 0;
        f[8] = 0;
        f[12] = 0;
        f[16] = 0;
        f[20] = 0;
        f++;
    } while (i >= 0);
}
#endif

#ifdef NONMATCHING
// 192/308 aligned, 0x4d4 vs 0x4d8 bytes; the best-two search, the packet header and the tail match. Retail's frame is
// 32 bytes bigger: sp+0x10..0x1F is an unused 16-byte local (same unknown local as in lightCharacterShadow), pick[]
// sits at +0x20, found[] at +0x30, the direction temp at +0xB0. In the light loop retail keeps &pick in s6 and a
// separate n*4 index in s4 (one more callee-saved register), and loads 1.0f/0.0f/charScaleR inside the loop.
void lightSetupForCharacter(Packet *pkt, Point3 pos)
{
    Light *pick[4];
    Light *best[32];
    if (saveValid) {
        saveValid = 0;
        pick[0] = saveBestList[0];
        pick[1] = saveBestList[1];
    } else {
        findLightsAtPoint(pos, best, 32);
        int b0 = 0x1000001F;
        int b1 = 0x1000001F;
        for (int i = 0; best[i]; i++) {
            Light *l = best[i];
            Point3 *lp = (Point3 *)&l->x;
            float dx = pos.x - lp->x;
            float dy = pos.y - lp->y;
            float dz = pos.z - lp->z;
            int key = (int)(dx * dx + dy * dy + dz * dz - l->radius * l->radius) << 7 | i;
            int hi = b0 < key ? key : b0;
            b0 = b0 < key ? b0 : key;
            b1 = b1 < hi ? b1 : hi;
        }
        best[31] = 0;
        pick[0] = best[b0 & 0x1F];
        pick[1] = best[b1 & 0x1F];
    }
    unsigned *p = pkt->cur;
    *p++ = 0x6C03C000;
    short *sp = (short *)p;
    int r = charAmbient[0];
    sp[0x2C] = r;
    p[12] = 0x14000010;
    int g = charAmbient[1];
    sp[0x2D] = g;
    pkt->cur = p + 25;
    short *s = (short *)(p + 14);
    float *f = (float *)p;
    int b = charAmbient[2];
    sp[0x2E] = b;
    p[13] = 0x6D058000;
    p[24] = 0x14000024;
    int a = charAmbient[3];
    sp[0x2F] = a;
    int n = 0;
    if (pick[0]) {
        Light *l;
        do {
            l = pick[n];
            Point3 *lp = (Point3 *)&l->x;
            Point3 d;
            Point3 *pd = &d;
            pd->x = lp->x - pos.x;
            d.y = lp->y - pos.y;
            d.z = lp->z - pos.z;
            float lenSq = d.x * d.x + d.y * d.y + d.z * d.z;
            float inv = 1.0f / sqrtf(lenSq);
            float att = (l->radius * l->radius - lenSq) * l->intensity;
            att = att > 0.0f ? att : 0.0f;
            att = att < 1.0f ? att : 1.0f;
            s[n * 4 + 0] = (int)(l->colR * att * charScaleR);
            d.x = d.x * inv;
            s[n * 4 + 1] = (int)(l->colG * att * charScaleG);
            d.y = d.y * inv;
            d.z = d.z * inv;
            s[n * 4 + 3] = 0;
            s[n * 4 + 2] = (int)(l->colB * att * charScaleB);
            matTransform34Vec(&d, &worldCameraMatrix, &d);
            n++;
            f[n - 1] = d.x;
            f[n + 3] = d.y;
            f[n + 7] = -d.z;
        } while (n < 2 && pick[n]);
    }
    for (; n < 2; n++) {
        s[n * 4 + 0] = 0;
        s[n * 4 + 1] = 0;
        s[n * 4 + 2] = 0;
        s[n * 4 + 3] = 0;
        f[n] = 0;
        f[n + 4] = 0;
        f[n + 8] = 0;
    }
    s[8] = charDirect2[0];
    f[2] = charDirectDir2.x;
    s[9] = charDirect2[1];
    f[6] = charDirectDir2.y;
    s[10] = charDirect2[2];
    f[10] = charDirectDir2.z;
    s[11] = charDirect2[3];
    f[3] = charDirectDir.x;
    f[7] = charDirectDir.y;
    f[11] = charDirectDir.z;
    float k;
    if (world && !interfaceMode && !disableVolumetricLighting)
        k = worldQueryLightMap(world, pos);
    else
        k = 1.0f;
    s[12] = (int)(charDirect[0] * k);
    s[13] = (int)(charDirect[1] * k);
    s[14] = (int)(charDirect[2] * k);
    s[15] = (int)(charDirect[3] * k);
}
#endif

#ifdef NONMATCHING
// 96/290 aligned (0x488 vs 0x458 bytes), logic follows the asm. Retail's frame starts 16 bytes later: found[] at
// sp+0x10 (as in lightSetupForCharacter and lightCharacterShadow, so a common cause for the three), then the Box
// argument copy, then c, then pick[]; the 4-key insertion sort and the point/directional split are scheduled differently
// (retail keeps &hdr->box in s1 and hdr in s0). Packet: header word, 4 world-light colour entries (8 bytes each), then four
// float rows of 4 (w, dir x, dir z, ...); directional lights (w >= 1) fill from the back, point lights from the front.
int lightSetupForWorld(Packet *pkt, PolysetHeader *hdr)
{
    Light *found[32];
    findLightsInBox_forWorld(hdr->box, found, 32);
    Point3 c;
    Light *pick[4];
    int b0 = 0x1000001F;
    int b1 = 0x1000001F;
    int b2 = 0x1000001F;
    int b3 = 0x1000001F;
    found[31] = 0;
    c.x = (hdr->box.min.x + hdr->box.max.x) * 0.5f;
    c.y = (hdr->box.min.y + hdr->box.max.y) * 0.5f;
    c.z = (hdr->box.min.z + hdr->box.max.z) * 0.5f;
    for (int i = 0; found[i]; i++) {
        Light *l = found[i];
        Point3 *lp = (Point3 *)&l->x;
        float dx = c.x - lp->x;
        float dy = c.y - lp->y;
        float dz = c.z - lp->z;
        int key = (int)(dx * dx + dy * dy + dz * dz) << 7 | i;
        int hi = b0 < key ? key : b0;
        b0 = b0 < key ? b0 : key;
        int hi2 = b1 < hi ? hi : b1;
        b1 = b1 < hi ? b1 : hi;
        int hi3 = b2 < hi2 ? hi2 : b2;
        b2 = b2 < hi2 ? b2 : hi2;
        b3 = b3 < hi3 ? b3 : hi3;
    }
    pick[0] = found[b0 & 0x1F];
    pick[1] = found[b1 & 0x1F];
    pick[2] = found[b2 & 0x1F];
    pick[3] = found[b3 & 0x1F];
    unsigned *p = pkt->cur;
    *p++ = 0x6D048000;
    pkt->cur = p + 35;
    p[8] = 0x1400000E;
    p[9] = 0x6C06C000;
    p[34] = 0x14000004;
    short *s = (short *)p;
    float *f = (float *)(p + 10);
    int lo = 0;
    int hi = 3;
    for (int n = 0; n < 4 && pick[n]; n++) {
        Light *l = pick[n];
        float w = l->worldDirW;
        int idx;
        if (w >= 1.0f)
            idx = hi--;
        else
            idx = lo++;
        s[idx * 4 + 0] = l->worldCol[0];
        s[idx * 4 + 1] = l->worldCol[1];
        s[idx * 4 + 2] = l->worldCol[2];
        s[idx * 4 + 3] = l->worldCol[3];
        f[idx] = w;
        float *lp = &l->x;
        if (hdr->lightFlags & 1) {
            int sw = (hdr->dirFlags >> 18) & 1;
            float a = lp[sw] * 0.25f;
            float b = lp[sw ^ 1] * 0.25f;
            if (hdr->dirFlags & 0x10000)
                a = -a;
            f[idx + 4] = a;
            f[idx + 8] = (hdr->dirFlags & 0x20000) ? -b : b;
        } else {
            float yaw = hdr->yaw * D_0047FCC4;
            float pitch = hdr->pitch * D_0047FCC4;
            f[idx + 4] = (yaw * lp[0] + pitch * lp[1]) * 0.25f;
            f[idx + 8] = (-pitch * lp[0] + yaw * lp[1]) * 0.25f;
        }
        f[idx + 12] = l->z * 0.25f;
        f[idx + 16] = l->worldRadius * l->worldRadius * 0.0625f;
        f[idx + 20] = -l->worldDirZ * 16.0f;
    }
    for (int j = lo; j <= hi; j++) {
        s[j * 4 + 0] = 0;
        s[j * 4 + 1] = 0;
        s[j * 4 + 2] = 0;
        s[j * 4 + 3] = 0;
        f[j] = 1.0f;
        f[j + 4] = 0;
        f[j + 8] = 0;
        f[j + 12] = 0;
        f[j + 16] = 0;
        f[j + 20] = 0;
    }
    return lo != 0 || hi != 3;
}
#endif

void lightSetupAmbientAndDirOnly(Packet *pkt, Point3 pos, float scale)
{
    unsigned *p = pkt->cur;
    *p++ = 0x6C03C000;
    p[12] = 0x14000010;
    p[13] = 0x6D058000;
    int r = charAmbient[0];
    ((short *)p)[44] = r;
    int g = charAmbient[1];
    ((short *)p)[45] = g;
    int b = charAmbient[2];
    ((short *)p)[46] = b;
    int a = charAmbient[3];
    ((short *)p)[47] = a;
    p[24] = 0x14000024;
    pkt->cur = p + 25;
    unsigned *w = p;
    short *base = (short *)(p + 14);
    short *s = base;
    int i = 1;
    do {
        i--;
        s[0] = 0;
        s[1] = 0;
        s[2] = 0;
        s[3] = 0;
        s += 4;
        w[0] = 0;
        w[4] = 0;
        w[8] = 0;
        w++;
    } while (i >= 0);
    base[8] = charDirect2[0];
    ((float *)p)[2] = charDirectDir2.x;
    base[9] = charDirect2[1];
    ((float *)p)[6] = charDirectDir2.y;
    base[10] = charDirect2[2];
    ((float *)p)[10] = charDirectDir2.z;
    base[11] = charDirect2[3];
    ((float *)p)[3] = scene.dirA.x;
    ((float *)p)[7] = scene.dirA.y;
    ((float *)p)[11] = scene.dirA.z;
    float k = worldQueryLightMap(world, pos) * scale;
    base[12] = (int)(charDirect[0] * k);
    base[13] = (int)(charDirect[1] * k);
    base[14] = (int)(charDirect[2] * k);
    base[15] = (int)(charDirect[3] * k);
}

void lightSetupAmbientOnly(Packet *pkt)
{
    unsigned *p = pkt->cur;
    *p++ = 0x6C03C000;
    p[12] = 0x14000010;
    p[13] = 0x6D058000;
    int r = charAmbient[0];
    ((short *)p)[44] = r;
    int g = charAmbient[1];
    ((short *)p)[45] = g;
    int b = charAmbient[2];
    ((short *)p)[46] = b;
    int a = charAmbient[3];
    ((short *)p)[47] = a;
    p[24] = 0x14000024;
    pkt->cur = p + 25;
    unsigned *w = p;
    short *s = (short *)(p + 14);
    int i = 3;
    do {
        i--;
        s[0] = 0;
        s[1] = 0;
        s[2] = 0;
        s[3] = 0;
        s += 4;
        w[0] = 0;
        w[4] = 0;
        w[8] = 0;
        w++;
    } while (i >= 0);
}

void lightSetupNonDirectionalDirectional(Packet *pkt)
{
    unsigned *p = pkt->cur;
    *p++ = 0x6C03C000;
    p[12] = 0x14000010;
    p[13] = 0x6D058000;
    int r = charDirect[0];
    ((short *)p)[44] = r;
    int g = charDirect[1];
    ((short *)p)[45] = g;
    int b = charDirect[2];
    ((short *)p)[46] = b;
    int a = charDirect[3];
    ((short *)p)[47] = a;
    p[24] = 0x14000024;
    pkt->cur = p + 25;
    unsigned *w = p;
    short *s = (short *)(p + 14);
    int i = 3;
    do {
        i--;
        s[0] = 0;
        s[1] = 0;
        s[2] = 0;
        s[3] = 0;
        s += 4;
        w[0] = 0;
        w[4] = 0;
        w[8] = 0;
        w++;
    } while (i >= 0);
}

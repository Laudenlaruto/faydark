// Unit main/StaticFire.
#include "gameobject.h"

struct Smokelet {
    unsigned short x, y, age, dx, dy;
};

// Ages and moves every live smokelet in the ring buffer (f78..f7A), retiring the ones that outlived the fire's lifetime.
void StaticFire::updateSmokelets()
{
    int i = f7A;
    if (i != f78) {
        short lim = (short)(int)f58;
        Smokelet *e = (Smokelet *)f4A4;
        do {
            Smokelet *p = &e[i];
            i++;
            p->age += 7;
            p->x += p->dx;
            p->y += p->dy;
            if ((short)p->age >= lim) {
                if (++f7A == f76)
                    f7A = 0;
            }
            i = (i == f76) ? 0 : i;
        } while (i != f78);
    }
}

void memFree(void *p);

StaticFire::~StaticFire()
{
    if (f6F)
        memFree((void *)f4A4);
}

void objectAddToRunList(GameObject *o);
void objectAlwaysDraw(GameObject *o);
extern char D_004778E8[]; // "smokebomb"

void StaticFire::init()
{
    radius = 16.0f;
    heading = 0;
    c28 = 60;
    f78 = 0;
    f7A = 0;
    unsigned r = eRand() % 300;
    f68 = 25000.0f;
    flags |= 0x40001;
    f7C = -1;
    f64 = 1.0f;
    f54 = 1.0f;
    f6C = 0;
    f4C = (float)(int)r;
    newWind(heading);
    objectAddToRunList(this);
    objectAlwaysDraw(this);
    if (f6F) {
        f76 = 250;
        f4A4 = (int)memAlloc(0x9C4, D_004778E8);
        f50 = 600.0f;
    } else {
        f50 = 480.0f;
        f76 = 100;
        f4A4 = (int)text;
        if (f70)
            f50 = 240.0f;
    }
}

float sqrtf(float x);

#ifdef NONMATCHING
// NONMATCHING: 66/70 aligned; retail multiplies the sine by the scale first (f74 before f72), ours schedules the cosine first.
// Turns the wind to a new heading: a unit vector scaled to 3.73, added to the drift of every fourth smokelet from a random start.
void StaticFire::newWind(int angle)
{
    Point3 n;
    float c = icos(angle);
    float s = isin(angle);
    int i = f7A;
    n.z = 0.0f;
    float inv = 1.0f / sqrtf(c * c + s * s);
    s *= inv;
    c *= inv;
    f74 = (short)(int)(s * 3.7333331f);
    f72 = (short)(int)(c * 3.7333331f);
    n.x = c;
    n.y = s;
    int r = eRand() & 3;
    if (i != f78) {
        Smokelet *e = (Smokelet *)f4A4;
        do {
            Smokelet *p = &e[i];
            if ((i & 3) == r) {
                p->dx += f72;
                p->dy += f74;
            }
            i++;
            i = (i == f76) ? 0 : i;
        } while (i != f78);
    }
}
#endif

#ifdef NONMATCHING
// NONMATCHING: matches by itself (tools/match.py OK), but declaring addSmokelet in gameobject.h changes the code of
// Player::msg_hurt (unrelated file), so the declaration and this definition stay out of the build.
// Adds a smokelet at a random point inside the fire's sphere (folded above the ground), with a random sideways drift.
void StaticFire::addSmokelet()
{
    Point3 d;
    Point3 w;
    Point3 v;
    do {
        v.x = (float)(int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        v.y = (float)(int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        v.z = (float)(int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
    } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
    Point3 *pw = &w;
    *pw = v;
    float s = radius * f64;
    d.x = pw->x * s;
    d.y = pw->y * s;
    d.z = pw->z * s;
    if (d.z < 0.0f)
        d.z = -d.z;
    int n = f78 + 1;
    if (n == f76)
        n = 0;
    if (n != f7A) {
        Smokelet *p = &((Smokelet *)f4A4)[f78];
        p->x = (short)(int)(d.x * 16.0f);
        p->y = (short)(int)(d.y * 16.0f);
        p->age = (short)(int)(d.z * 16.0f);
        p->dx = (short)(int)(((float)(int)eRand() * 0.0000152587890625f - 0.5f) * 0.016666666f * 224.0f);
        p->dy = (short)(int)(((float)(int)eRand() * 0.0000152587890625f - 0.5f) * 0.016666666f * 224.0f);
        f78 = n;
    }
}
#endif

#ifdef NONMATCHING
extern char D_00486118[];  // "bigOne"
extern char D_004778C8[];  // "smallOne"
extern char D_004778D8[];  // "lockWind"
extern char D_00486120[];  // "radius"
extern char D_00486128[];  // "density"
extern char D_00486130[];  // "fire"

// NONMATCHING (101/155 aligned): same operations, but retail stores the zero offset to the stack first and schedules the
// Light stores around the Point3 copy differently (it is 2 instructions longer).
// A fire placed in the world: an orange light just above it, and the tags choose its size and behaviour.
StaticFire::StaticFire(Point3 at, short h, char **tags) : GameObject(at, 0, tags)
{
    Point3 lp;
    Point3 off;
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 36.0f;
    lp.x = pos.x + off.x;
    lp.y = pos.y;
    lp.z = pos.z + off.z;
    light.castsFloorLight = 0;
    *(Point3 *)&light.x = lp;
    light.worldRadius = 120.0f;
    light.worldDirZ = 6.944443885e-05f;
    light.worldDirW = 0.0f;
    light.worldCol[0] = 0xFF;
    light.worldCol[1] = 0x80;
    light.worldCol[3] = -0x10;
    light.radius = 120.0f;
    light.intensity = 6.944443885e-05f;
    light.colR = 0xFF;
    light.colG = 0x80;
    light.colB = 0;
    light.f10 = -0x10;
    light.worldCol[2] = 0;
    light.mode = 0;
    lightAdd(&light);
    f6F = findTagString(D_00486118, 0) ? findTagInt(D_00486118, 0) : 0;
    f70 = findTagString(D_004778C8, 0) ? findTagInt(D_004778C8, 0) : 0;
    init();
    if (findTagString(D_004778D8, 0))
        f6C = findTagInt(D_004778D8, 0);
    if (findTagString(D_00486120, 0))
        radius = (float)findTagInt(D_00486120, 0);
    if (findTagString(D_00486128, 0))
        f54 = (float)findTagInt(D_00486128, 0);
    f6E = findTagString(D_00486130, 0) ? findTagInt(D_00486130, 0) : 1;
}
#endif

#ifdef NONMATCHING
extern const char D_00486138[]; // "kel"
extern "C" char *strstr(const char *, const char *);
int gamePositionVisible(Point3 *p, float range);
extern char levelName[];

// NONMATCHING (123/293 aligned): retail emits min.s/max.s with the constant first ($f21,$f0; ours $f0,$f21), keeps -46/-43/-42/0.0
// in registers (we hoist 70/102 instead, one float register more) and has a 0xD0 frame (ours 0xB0: Point3 slots differ).
// Draws the flame glow sprite, then one sprite per live smokelet, colored from red-orange toward the fire's age.
void StaticFire::msg_draw()
{
    Point3 at, off, p;
    int i = f7A;
    int kel = strstr(levelName + 0x51, D_00486138) != 0;
    if (gamePositionVisible(&pos, 941.0f) && f6E && f7C && !f6D) {
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 12.0f;
        at.x = pos.x + off.x;
        at.y = pos.y;
        at.z = pos.z + 12.0f;
        P_FaceSprite(at, 26.0f, (f60 * 59.0f + 12000.0f) * f64, 185, 104, 81, 110, haloTexture2, 0, 6);
    }
    if (i != f78) {
        Smokelet *e = (Smokelet *)f4A4;
        do {
            Smokelet *s = &e[i];
            p.x = pos.x + (float)(short)s->x * 0.0625f;
            p.y = pos.y + (float)(short)s->y * 0.0625f;
            p.z = pos.z + (float)(short)s->age * 0.0625f;
            if (gamePositionVisible(&p, 941.0f)) {
                float v = (float)(short)s->age * f5C;
                if (v > 1.0f)
                    v = 1.0f;
                float t = v;
                if (f6F) {
                    t = v + v;
                    if (t > 1.0f)
                        t = 1.0f;
                }
                float r, g, b;
                if (f7C && f6E) {
                    float c0 = t * -46.0f;
                    float c1 = t * -43.0f;
                    float c2 = t * -42.0f;
                    float k = (float)(short)s->age * 0.0625f / (f60 * f64);
                    k = 1.0f - (1.0f < k ? 1.0f : k);
                    r = c0 + (188.0f - (c0 + 56.0f)) * k + 56.0f;
                    g = c1 + (83.0f - (c1 + 56.0f)) * k + 56.0f;
                    b = c2 + (69.0f - (c2 + 56.0f)) * k + 56.0f;
                } else {
                    r = (t * -46.0f + 56.0f) * 0.5f;
                    g = (t * -43.0f + 56.0f) * 0.5f;
                    b = (t * -42.0f + 56.0f) * 0.5f;
                }
                int dim = 0;
                if (kel) {
                    float k = (p.z + 480.0f) * 0.0020876825f;
                    k = 1.0f > k ? k : 1.0f;
                    k = 0.0f < k ? k : 0.0f;
                    r = (r - 70.0f) * k + 70.0f;
                    g = (g - 102.0f) * k + 102.0f;
                    b = (b - 107.0f) * k + 107.0f;
                    if (k < 0.99698496f)
                        dim = 1;
                }
                int rot = ((int)this + frameNm) * 179 % 65536;
                if (i & 1)
                    rot = -rot;
                P_FaceSprite(p, 5.0f, (f68 - 4800.0f) * t + 4800.0f, (int)r, (int)g, (int)b,
                             (int)(v * -171.0f + 171.0f), dim ? haloTexture8 : haloTexture7, rot, 1);
            }
            i++;
            i = (i == f76) ? 0 : i;
        } while (i != f78);
    }
}
#endif

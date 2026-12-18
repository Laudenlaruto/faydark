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
    n.x = c;
    f72 = (short)(int)(c * 3.7333331f);
    n.y = s;
    f74 = (short)(int)(s * 3.7333331f);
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

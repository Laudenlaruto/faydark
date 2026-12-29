// Unit main/StaticFire.
#include "gameobject.h"
#include "lightset.h"
#include "vec.h"
#include "creature.h"


// The same with its life and size given; with four or more objects close by it burns half as long.
StaticFire::StaticFire(Point3 at, float life, int n, float scale)
    : GameObject(at, 0, 0), light(at + Point3(0.0f, 0.0f, 36.0f), 255, 128, 0, 0, 120.0f, 1.0f)
{
    f6F = 0;
    f70 = 0;
    init();
    f7C = n;
    f50 = life;
    f68 *= scale;
    f6E = 1;
    GameObject *found[0x80];
    Point3 lo(pos.x - 30.0f, pos.y - 30.0f, pos.z - 30.0f);
    Point3 hi(pos.x + 30.0f, pos.y + 30.0f, pos.z + 30.0f);
    objectFindInBox(lo, hi, found, 0x80);
    int count = 0;
    for (int i = 0; found[i]; i++) {
        if (found[i] != this) {
            if (typeid(*found[i]) == typeid(StaticFire))
                lightDeactivate(&((StaticFire *)found[i])->light);
            count++;
        }
    }
    if (count >= 4)
        f7C /= 2;
}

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

// Turns the wind to a new heading: a unit vector scaled to 3.73, added to the drift of every fourth smokelet from a random start.
void StaticFire::newWind(int angle)
{
    Point3 n;
    float c = icos(angle);
    float s = isin(angle);
    int i = f7A;
    n.z = 0.0f;
    float inv = 1.0f / sqrtf(c * c + s * s);
    c *= inv;
    s *= inv;
    f74 = (short)(int)(s * 3.7333332f);
    f72 = (short)(int)(c * 3.7333332f);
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

#include "lightset.h"
#include "vec.h"

extern char D_00486118[];  // "bigOne"
extern char D_004778C8[];  // "smallOne"
extern char D_004778D8[];  // "lockWind"
extern char D_00486120[];  // "radius"
extern char D_00486128[];  // "density"
extern char D_00486130[];  // "fire"

// A fire placed in the world: an orange light just above it, and the tags choose its size and behaviour.
StaticFire::StaticFire(Point3 at, short h, char **tags) : GameObject(at, 0, tags), light(pos + Point3(0.0f, 0.0f, 36.0f), 255, 128, 0, -16, 120.0f, 0.0f)
{
    if (findTagString(D_00486118, 0))
        f6F = findTagInt(D_00486118, 0);
    else
        f6F = 0;
    if (findTagString(D_004778C8, 0))
        f70 = findTagInt(D_004778C8, 0);
    else
        f70 = 0;
    init();
    if (findTagString(D_004778D8, 0))
        f6C = findTagInt(D_004778D8, 0);
    if (findTagString(D_00486120, 0))
        radius = (float)findTagInt(D_00486120, 0);
    if (findTagString(D_00486128, 0))
        f54 = (float)findTagInt(D_00486128, 0);
    if (findTagString(D_00486130, 0))
        f6E = findTagInt(D_00486130, 0);
    else
        f6E = 1;
}

#include "creature.h"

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
        at = Point3(pos.x + off.x, pos.y, pos.z + 12.0f);
        P_FaceSprite(at, 26.0f, (f60 * 59.0f + 12000.0f) * f64, 185, 104, 81, 110, haloTexture2, 0, 6);
    }
    if (i != f78) {
        Smokelet *e = (Smokelet *)f4A4;
        do {
            p.x = pos.x + (float)(short)e[i].x * 0.0625f;
            p.y = pos.y + (float)(short)e[i].y * 0.0625f;
            p.z = pos.z + (float)(short)e[i].age * 0.0625f;
            if (gamePositionVisible(&p, 941.0f)) {
                float v = (float)(short)e[i].age * f5C;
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
                    float k = (float)(short)e[i].age * 0.0625f / (f60 * f64);
                    k = 1.0f - (1.0f < k ? 1.0f : k);
                    g = c1 + (83.0f - (c1 + 56.0f)) * k + 56.0f;
                    r = c0 + (188.0f - (c0 + 56.0f)) * k + 56.0f;
                    b = (t * -42.0f) + (69.0f - ((t * -42.0f) + 56.0f)) * k + 56.0f;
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

// The particles of the unit.
#include "particle.h"
extern ParticleDef fireParticle asm("fireParticle_008D63C0");
ParticleDef fireParticle(300, 200, 48, 88, 244, 56, 4, 26, 26.0f, 11.0f, 2.3f, 1, 1, 0, 0);
ParticleDef fireParticleCut(136, 131, 92, 136, 391, 46, 67, 0, 25.0f, 5.0f, 0.5f, 1, 1, 9, 0);
extern ParticleDef sparkParticle asm("sparkParticle_008D6460");
ParticleDef sparkParticle(375, 267, 92, 128, 55, 55, 4, 0, 5.0f, 8.0f, -0.37f, 2, 2, 0, 0);

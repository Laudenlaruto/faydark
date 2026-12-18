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

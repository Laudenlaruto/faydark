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

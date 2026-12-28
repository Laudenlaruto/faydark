// LostSoul::msg_run (main/Container), on its own.
#define LOSTSOUL_RUN            // its declaration in gameobject.h
#include "gameobject.h"
#include "creature.h"
#include "light.h"
#include "vec.h"

void P_ExtendTrail(int id, Point3 at);

inline void normalize(Point3 &v) { v *= 1.0f / sqrtf(dot(v, v)); }

inline void add(Point3 *sum, const Point3 &a, const Point3 &b)
{
    sum->x = a.x + b.x;
    sum->y = a.y + b.y;
    sum->z = a.z + b.z;
}

// Turns round and round (or, with fA4, keeps its way and rises in its last half second) with a trail that winds about its way.
void LostSoul::msg_run()
{
    if (!fA4) {
        heading += 500;
        f58 = Point3(icos(heading) * 240.0f, isin(heading) * 240.0f, 50.0f);
    } else if (f54 - frameNm < 30.0) {
        f58.z += 50.0f;
    }
    float r = 0.754f;
    int spin = 0x1AE0;
    move(f58);
    Point3 at;
    Point3 side(f58.y, -f58.x, 0.0f);
    Point3 up(0.0f, 0.0f, 1.0f);
    normalize(side);
    side *= icos(frameNm * spin) * r;
    up *= isin(frameNm * spin) * r;
    add(&at, side, up);
    at += pos;
    P_ExtendTrail(fAC, at);
    if (fA8) {
        *(Point3 *)&light.x = pos;
        lightUpdatePosition(&light);
    }
    if (frameNm >= f54)
        delete this;
}

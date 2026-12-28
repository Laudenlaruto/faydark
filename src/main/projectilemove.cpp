// Projectile::move (main/Prop), on its own.
#define POINT2_CTOR             // the constructor of Point2 in creature.h
#include "gameobject.h"
#include "vec.h"

int worldPerturbWater(_worldHeader *w, Point3 at, float strength, float radius);
int worldCheckForWater(_worldHeader *w, Point3 at, float radius, float *height);
float worldFindHeight(_worldHeader *w, Point3 at, float radius);
extern "C" int sprintf(char *buf, const char *fmt, ...);

inline void between(Point3 *way, const Point3 &a, const Point3 &b)
{
    way->x = a.x - b.x;
    way->y = a.y - b.y;
    way->z = a.z - b.z;
}

// Moves the shot by `way` (units a second). When it comes below the floor it goes back along its way until it is above again, and splashes the first
// time it gets into water. Returns 1 when it met the floor and 2 when it met an object; whoever shot it is left out.
int Projectile::move(Point3 way)
{
    int met = 0;
    way *= 1.0f / 60.0f;
    pos += way;
    objectUpdateInGrid(this);
    bool below = pos.z < worldFindHeight(world, pos, radius);
    if (below) {
        met = 1;
        Point3 back;
        for (float t = 0.1f; t < 2.0f; t += 0.1f) {
            Point3 step;
            scaleTo(&step, &way, t);
            between(&back, pos, step);
            bool above = back.z >= worldFindHeight(world, back, radius);
            if (above)
                break;
        }
        pos = back;
        if (!f50 && worldCheckForWater(world, pos, 12.0f, 0)) {
            f50 = 1;
            char name[64];
            seed = seed * 0x19660D + 0x3C6EF35F;
            sprintf(name, "foly_wtrsplash_sml%d.anm", 1);
            soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", name), this, 0.2f);
            worldPerturbWater(world, pos, 700.0f, 24.0f);
        }
    }
    Point3 lo(pos.x - radius, pos.y - radius, pos.z);
    Point3 hi(pos.x + radius, pos.y + radius, pos.z + 12.0f);
    GameObject *from = f4C.first ? (GameObject *)f4C.first->object : 0;
    GameObject *found[256];
    objectFindInBox(lo, hi, found, 256);
    for (int i = 0; found[i]; i++) {
        GameObject *o = found[i];
        if (o->flags & 0x201)
            continue;
        if (o == this)
            continue;
        if (o == from)
            continue;
        if (o->pos.z + o->height < pos.z)
            continue;
        if (pos.z + height < o->pos.z)
            continue;
        Point2 off(pos.x - o->pos.x, pos.y - o->pos.y);
        float reach = radius + o->radius;
        if (off.x * off.x + off.y * off.y < reach * reach) {
            o->msg_collision(this);
            met |= 2;
            msg_collision(o);
        }
    }
    return met;
}

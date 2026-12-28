// Creature::objectIsCrowded (main/Creature), on its own.
#include "gameobject.h"
#include "creature.h"
#include "vec.h"

float worldHitscanWithObjects(_worldHeader *w, Point3 from, Point3 to, float radius, GameObject *who, GameObject **hit, int a, int b);

// Whether so many stand round `o` that somebody else is in the way to it; looked at once in eight frames, `strict` is the answer in the others.
int Creature::objectIsCrowded(GameObject *o, float zoneRadius, float step, int strict)
{
    if (!o)
        return strict;
    if ((frameNm ^ frameSlot) & 7)
        return strict;
    int crowd = creature::numInRegion(o->pos, o->radius * 1.75f);
    if (!objectInZone(o, zoneRadius, 0x4000))
        return 0;
    short dir = 0x4000 - iatan2(o->pos.x - pos.x, o->pos.y - pos.y);
    Point3 way;
    way.x = icos(dir) * step;
    way.y = isin(dir) * step;
    way.z = 0.0f;
    Point3 from = pos;
    from.z += 13.0f;
    GameObject *hit = 0;
    float t = worldHitscanWithObjects(world, from, way, 1.0f, this, &hit, 3, 0);
    if (!strict) {
        if (crowd < 4)
            return 0;
        if (t > 0.0f && t < 1.0f) {
            if (hit == o)
                return 0;
            return 1;
        }
        return 0;
    }
    if (crowd < 3)
        return 0;
    if (t > 0.0f && t < 1.0f) {
        if (hit != o)
            return 1;
        return 0;
    }
    return 0;
}

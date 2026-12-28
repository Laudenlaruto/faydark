// Creature::objectIsCrowded (main/Creature), on its own.
#include "gameobject.h"
#include "creature.h"
#include "vec.h"

#ifdef NONMATCHING
// 125 of 131: retail tells both answers of the lenient test with a likely branch, ours works them out (xor, sltu).
float worldHitscanWithObjects(_worldHeader *w, Point3 from, Point3 to, float radius, GameObject *who, GameObject **hit, int a, int b);

// Whether so many stand round `o` that somebody else is in the way to it; looked at once in eight frames, `strict` is the answer in the others.
int Creature::objectIsCrowded(GameObject *o, float zoneRadius, float step, int strict)
{
    if (o) {
        if (!((frameNm ^ frameSlot) & 7)) {
            int n = creature::numInRegion(o->pos, o->radius * 1.75f);
            if (!objectInZone(o, zoneRadius, 0x4000))
                return 0;
            short ang = 0x4000 - iatan2(o->pos.x - pos.x, o->pos.y - pos.y);
            Point3 dir;
            dir.x = icos(ang) * step;
            dir.y = isin(ang) * step;
            dir.z = 0;
            Point3 from = pos;
            GameObject *hitObj = 0;
            from.z += 13.0f;
            float hit = worldHitscanWithObjects(world, from, dir, 1.0f, this, &hitObj, 3, 0);
            if (!strict) {
                if (n < 4)
                    return 0;
                if (0 < hit && hit < 1.0f) {
                    if (hitObj == o)
                        return 0;
                    return 1;
                }
                return 0;
            }
            if (n >= 3 && 0 < hit && hit < 1.0f && hitObj != o)
                return 1;
            return 0;
        }
    }
    return strict;
}
#endif

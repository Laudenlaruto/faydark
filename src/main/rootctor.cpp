// Root's constructor (unit main/Chest), on its own with the few declarations it needs.
#include "gameobject.h"
#include "light.h"
#include "particle.h"

void objectAddToRunList(GameObject *o);
extern const float D_0048160C;    // the starting (huge) squared distance

#ifdef NONMATCHING
// First draft, 87/246 aligned and 0x5C bytes smaller than retail (0x384 against 0x3E0): retail keeps &pos, &o->pos and the
// facing/rel locals in callee-saved registers (s4, s1, s8, f20..f25) and the two best indices at 0xF0/0xF4(sp); the
// locals that give that register use are not found yet.
// The spell Root cast by `owner` at `at`: the nearest creature (flag 0x20, not 0x8 or 0x40, not already rooted) within 360
// units, preferring one in front of the owner (a hit root grabs it for `secs` seconds and draws a trail to it); the
// first and only two candidates are kept (ahead, behind), and with none the root dies at once.
Root::Root(Point3 at, int unused, Creature *owner, float secs, _vagHeader *snd) : Projectile(at, 0, 0)
{
    int idx[2];
    int i = 0;
    float bestAhead = D_0048160C;
    float bestBehind = bestAhead;
    Light *l = &light;
    l->castsFloorLight = 0;
    l->mode = 0;
    idx[0] = -1;
    idx[1] = -1;
    secs *= 60.0f;
    flags |= 0x4001;
    f58 = (int)(frameNm + secs);
    objectAddToRunList(this);
    Point3 lo;
    lo.x = pos.x - 360.0f;
    lo.y = pos.y - 360.0f;
    lo.z = pos.z - 360.0f;
    Point3 hi;
    hi.x = pos.x + 360.0f;
    hi.y = pos.y + 360.0f;
    hi.z = pos.z + 360.0f;
    GameObject *found[32];
    objectFindInBox(lo, hi, found, 0x20);
    if (found[0]) {
        do {
            GameObject *o = found[i];
            if (o != this && o != owner && (o->flags & 0x20)) {
                float dx = o->pos.x - pos.x;
                float dy = o->pos.y - pos.y;
                float dz = o->pos.z - pos.z;
                float d2 = dx * dx + dy * dy + dz * dz;
                if (d2 < bestAhead || d2 < bestBehind) {
                    if (!(o->flags & 8) && !(o->flags & 0x40) && !((float)*(int *)((char *)o + 0x39C) > 0.0f)) {
                        // not rooted yet
                        Point3 facing;
                        facing.x = icos(owner->heading);
                        facing.y = isin(owner->heading);
                        facing.z = 0.0f;
                        Point3 rel;
                        rel.x = o->pos.x - owner->pos.x;
                        rel.y = o->pos.y - owner->pos.y;
                        rel.z = 0.0f;
                        if (facing.x * rel.x + facing.y * rel.y > 0.0f) {
                            bestAhead = d2;
                            idx[0] = i;
                        } else {
                            bestBehind = d2;
                            idx[1] = i;
                        }
                    }
                }
            }
            i++;
        } while (found[i]);
    }
    if (idx[0] != -1)
        fB0 = found[idx[0]];
    else if (idx[1] != idx[0])
        fB0 = found[idx[1]];
    else {
        fB0 = 0;
        delete this;
        return;
    }
    f54 = frameNm;
    *(int *)((char *)fB0 + 0x39C) = (int)secs;
    *(int *)((char *)fB0 + 0xFC) = frameNm;
    heading = fB0->heading;
    pos = fB0->pos;
    fB8 = P_StartTrail(5, 0x1C6, 2.0f, 0x80, 0x80, 0x80, 0x80, 0x80);
    P_ExtendTrail(fB8, pos);
    fBC = 1;
}
#endif

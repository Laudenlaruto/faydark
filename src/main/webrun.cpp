// Web::run (main/Web), on its own.
#define WEB_USER                // Web in full
#include "webstrand.h"
#include "gameobject.h"
#include "creature.h"
#include "net.h"
#include "player.h"
#include "list.h"
#include "vec.h"

void *blockAlloc(int size);
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);
extern _worldHeader *world;

inline float distance2(const Point3 &a, const Point3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

#ifdef NONMATCHING
// NONMATCHING: 275 of 278, same size and frame. All registers are right as long as `now` dies early enough: with `f38 = now + 30` behind breakWeb() (as
// retail has it, 0x20e3e0) `now` lives 177 instructions against 174 of `i`, both have 7 uses, and GCC gives `i` the better register ($s2). Here the sum
// stands in front of the call, so only that addiu is in the wrong place. Wanted: what makes `now` live 4 instructions less, or used once more.
// It flies on, three steps a frame; on the ground, or at something that is no creature, it becomes a trap. Whom it catches it pulls to p until it tears.
void Web::run(Point3 p, int now)
{
    if (now < f2C) {
        if (!f0C) {
            int i = 0;
            Point3 *here = &from;
            for (; i < 3; i++) {
                from.x += to.x * (1.0f / 60.0f);
                from.y += to.y * (1.0f / 60.0f);
                from.z += to.z * (1.0f / 60.0f);
                if (from.z <= worldFindHeight(world, from, 5.0f)) {
                    new (blockAlloc(sizeof(WebTrap))) WebTrap(p, *here);
                    breakWeb();
                    break;
                }
                if (target.first) {
                    if (((GameObject *)target.first->object)->flags & 0x20) {
                        if (((Creature *)target.first->object)->slideSpeed > 0.0f || (((GameObject *)target.first->object)->flags & 0x28) == 0x28) {
                            breakWeb();
                        } else {
                            Point3 at = ((GameObject *)target.first->object)->pos;
                            at.z += ((GameObject *)target.first->object)->height * 0.5f;
                            if (distance2(at, *here) < ((GameObject *)target.first->object)->radius) {
                                f0C = true;
                                f2C = pad34 + now;
                                active = 5;
                                f04 = 1.0f;
                            }
                        }
                    } else {
                        new (blockAlloc(sizeof(WebTrap))) WebTrap(p, *here);
                        breakWeb();
                        break;
                    }
                } else {
                    breakWeb();
                }
            }
            if (!f0C)
                return;
        }
        if (target.first && (((GameObject *)target.first->object)->flags & 0x20)) {
            if (f04 < ((GameObject *)target.first->object)->radius)
                f04 += 0.5f;
            ((Creature *)target.first->object)->slideSpeed = 160.0f;
            ((Creature *)target.first->object)->hurtDir = iatan2(((GameObject *)target.first->object)->pos.y - p.y, ((GameObject *)target.first->object)->pos.x - p.x) - 0x7FFF;
            from = ((GameObject *)target.first->object)->pos;
            from.z += ((GameObject *)target.first->object)->height * 0.5f;
            if (f38 < now && (((GameObject *)target.first->object)->flags & 0x40) && ((Player *)target.first->object)->action == PLAYER_ATTACKING) {
                int next = now + 30;
                active--;
                if (!active)
                    breakWeb();
                f38 = next;
            }
        } else if (f0C) {
            breakWeb();
        }
    } else if (f2C == now) {
        breakWeb();
    } else {
        if (f2C != 1)
            f2C = 0;
        f0C = false;
        if (life > 0)
            life -= 3;
        if (life < 0)
            life = 0;
        if (target.first) {
            listDestroy(&target);
            target.first = 0;
        }
    }
}
#endif

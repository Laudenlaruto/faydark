// Unit main/Cthulu.
#include "monsters.h"
#include "gameobject.h"

extern GameObject::resourceMap cthuluResourceMap[];
void objectAddToSlowRunList(GameObject *o);

#ifdef NONMATCHING
// NONMATCHING: 195/199 aligned: the float constants 20.0 and 0.5 take $f1/$f0 where retail has $f0/$f1 (regalloc
// "exact": the first temporary is allocated before the second).
Cthulu::Cthulu(Point3 pos, short heading, char **tags)
    : Creature(pos, heading, cthuluResourceMap, 10.0f, tags)
{
    radius = 20.0f;
    speedScale = 0.5f;
    turnSpeed = 1.0f;
    createdFrame = frameNm;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    f100 = 0;
    speedScale = (float)((double)((float)(int)eRand() * 0.0000152587890625f * 0.4f) + 0.3);
    radius = radius * speedScale;
    fE4 = speedScale * -15.0f;
    f3C0 = stunStart + eRand() % 600;
    f3C4 = eRand() & 1;
    f3C8 = 0;
    f3CC = eRand() & 1;
    flags64 |= 0x200002000LL;
    setParameters(1.4f, 1.2f, 1.0f, 1.0f, 1.0f, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[9].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.2f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(5, 0.2f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.9f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xB, 1.7f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x12, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xE, 1.0f, 4, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
#endif

// While it is lashing out (state 15, once its speed scale is over a half) everything it touches that can be hurt takes a
// hit, and it goes on to state 3; otherwise the common handling.
void Cthulu::msg_moveCollision(GameObject **others)
{
    if (state == 15 && speedScale > 0.5f) {
        GameObject **p;
        if (*(int *)others) {
            p = others;
            do {
                GameObject *o = *p;
                p++;
                if (o->flags & 0x40)
                    gameAttackResolver(o, this, (float)statA, (float)statB, 100000, 0, 0, 0x40041, 0, false);
            } while (*(int *)p);
        }
        setState(3);
        return;
    }
    Creature::msg_moveCollision(others);
}

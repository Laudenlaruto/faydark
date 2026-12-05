// Unit main/Cthulu.
#include "monsters.h"
#include "gameobject.h"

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

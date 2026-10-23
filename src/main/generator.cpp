// Generator (main/Generator).
#include "generator.h"

void Generator::msg_trigger(int id)
{
    if (spawnFlags & 1) {
        Creature *c = (Creature *)objectCreateByName(spawnName, pos, heading, 0);
        if (c)
            c->flags64 |= 0x01000000;
    }
    Creature::msg_trigger(id);
}

void Generator::setState(int s)
{
    if (setStateProcessing(&s))
        return;
    switch (s) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
        break;
    case 5:
    case 8:
    case 9:
    case 10:
        s = state;
        break;
    }
    state = s;
}

#ifdef NONMATCHING
// see Trigger::msg_save: retail returns `a1 - start` without folding it to 8
int Generator::msg_save(char *buf)
{
    char *p = buf;
    *(int *)p = state;
    p += 4;
    *(int *)p = saved;
    p += 4;
    return p - buf;
}

int Generator::msg_load(char *buf)
{
    char *p = buf;
    state = *(int *)p;
    p += 4;
    saved = *(int *)p;
    p += 4;
    return p - buf;
}
#endif

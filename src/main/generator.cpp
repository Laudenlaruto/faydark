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

int Generator::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = state;
    buf += 4;
    *(int *)buf = saved;
    buf += 4;
    return buf - start;
}

#ifdef NONMATCHING
// 8/9: retail keeps the full-width lw before the sh, ours narrows it to lhu.
int Generator::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    state = ((int *)buf)[-1];
    buf += 4;
    saved = ((int *)buf)[-1];
    return buf - start;
}
#endif

// Unit main/Skeleton.
#include "monsters.h"

// Saves what the skeleton keeps beyond the creature: f3C8, f3D0, f460 and fD0.
int Skeleton::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3C8;
    buf += 4;
    *(int *)buf = f3D0;
    buf += 4;
    *(int *)buf = f460;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

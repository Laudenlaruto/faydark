// main/MaleDarkElf
#include "monsters.h"

void MaleDarkElf::initMiniboss() { miniboss = (eRand() & 0xF) + 1; }

// Saves the creature, then the elf's own words.
int MaleDarkElf::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3C0;
    buf += 4;
    *(int *)buf = f3C4;
    buf += 4;
    *(int *)buf = f3C8;
    buf += 4;
    *(int *)buf = f458;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and sets its type again.
int MaleDarkElf::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    int t = *(int *)(buf - 4);
    buf += 4;
    f3C0 = t;
    f3C4 = *(int *)(buf - 4);
    buf += 4;
    f3C8 = *(int *)(buf - 4);
    buf += 4;
    f458 = *(int *)(buf - 4);
    buf += 4;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    return buf - start;
}

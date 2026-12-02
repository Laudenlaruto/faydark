// Unit main/Ulthork.
#include "ulthork.h"

int Ulthork::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3C0;
    buf += 4;
    *(int *)buf = phase;
    buf += 4;
    return buf - start;
}

int Ulthork::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    f3C0 = *(int *)(buf - 4);
    buf += 4;
    int v = *(int *)(buf - 4);
    glowType = 0;
    chunkSet = 0;
    phase = v;
    if (phase == 2) {
        glowType = 6;
        chunkSet = 1;
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    if (state == 10)
        f3C0 = 0;
    return buf - start;
}

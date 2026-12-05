// Unit main/NPC.
#include "gameobject.h"

// Saves the NPC: its lump name, two more names from its record, a short at 0x42A, the chunk set and the speed.
int NPC::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = objectSaveAddToStringPool(lumpName);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool((char *)this + 0x3E0);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool((char *)this + 0x400);
    buf += 4;
    *(int *)buf = *(short *)((char *)this + 0x42A);
    buf += 4;
    *(int *)buf = chunkSet;
    buf += 4;
    *(float *)buf = moveSpeed;
    buf += 4;
    return buf - start;
}

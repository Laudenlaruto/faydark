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

// Rondo: the trigger wakes it up in state 2 with its second chunk set showing.
void Rondo::msg_trigger(int id)
{
    if (id == 0) {
        chunkSet = 2;
        activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 2);
        f3C4 = 1;
    }
}

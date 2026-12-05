// Unit main/Cyclops.
#include "monsters.h"
#include "gameobject.h"

// Reads the creature's state; a cyclops that was in state 10 comes back with its c28 byte at 0x78.
int Cyclops::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    if (state == 10)
        c28 = 0x78;
    return buf - start;
}

void *blockAlloc(int size);

// Item 1 (its weapon, the two chunk bits 0x30) is knocked off: whatever chunks that hides fall away as a physical prop,
// and the active chunks are worked out again.
void Cyclops::dropItem(int item)
{
    long long dropped = 0;
    if (item == 1) {
        dropped = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
        chunkSet &= ~0x30;
        dropped ^= modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    }
    if (dropped) {
        PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
        if (prop)
            new (prop) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                              (char *)resources[1].id, (char *)resources[2].id, dropped, 0x4001, 0, 1.0f);
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
}

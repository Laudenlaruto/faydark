// Unit main/Critter.
#include "monsters.h"

__listNode *listOnewayLink(ListHead *a, ListHead *b, void *obj);

// Touching a critter: one that is dying (state 12) ignores it, one that is frightened (13) calms down into state 14, and an idle
// one (state 0 or 1) with f3CC (at 0x428) set remembers what touched it as an enemy and goes to state 7.
void Critter::msg_collision(GameObject *other)
{
    if (state == 12)
        return;
    if (state == 13) {
        setState(14);
        return;
    }
    if ((unsigned short)state < 2) {
        if (!f3CC)
            return;
        if (other)
            listOnewayLink(&enemies, (ListHead *)other, other);
        setState(7);
    }
}

// Unit main/AnimationState.

#include "animationstate.h"

void animResetFramestates(AnimationState *a)
{
    if (a->current != 0) {
        *(int *)((char *)a->current + 0x610) = 0;
        a->current = 0;
    }
    for (int i = 0; i < a->count; i++) {
        if (a->slots[i].playing != 0) {
            *(int *)((char *)a->slots[i].playing + 0x14) = 0;
            a->slots[i].playing = 0;
        }
    }
}

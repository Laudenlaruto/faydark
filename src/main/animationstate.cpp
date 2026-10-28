// Unit main/AnimationState.

// A playing animation slot (0x20 bytes); only the back-pointer is known.
struct AnimSlot {
    int *playing;               // 0x00: object whose +0x14 field points back at this slot
    char pad04[0x20 - 4];
};

struct AnimationState {
    int *current;               // 0x00: object whose +0x610 field points back at this state
    char count;                 // 0x04: number of slots
    char pad05[0x0C - 5];
    AnimSlot slots[1];          // 0x0C
};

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

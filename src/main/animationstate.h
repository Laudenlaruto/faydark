#pragma once
// Unit main/AnimationState: an object's animation player (0x108 bytes, in Creature at 0x120).

// A playing animation slot (0x20 bytes); only the back-pointer is known.
struct AnimSlot {
    int *playing;               // 0x00: object whose +0x14 field points back at this slot
    char pad04[0x20 - 4];
};

struct AnimationState {
    int *current;               // 0x00: object whose +0x610 field points back at this state
    char count;                 // 0x04: number of slots
    char f05;                   // 0x05: 8 at Creature construction
    char pad06[0x0C - 6];
    AnimSlot slots[7];          // 0x0C
    char padEC[0x108 - 0xEC];

    AnimationState() {}
    AnimationState(const AnimationState &other);    // __14AnimationStateRC14AnimationState (Creature::clone)
    ~AnimationState();                              // _$_14AnimationState (~Creature)
};

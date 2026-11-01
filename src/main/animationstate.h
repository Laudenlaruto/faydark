#pragma once
// Unit main/AnimationState: an object's animation player. AnimationState has room for one playing
// animation (0x28 bytes: Gold, Chest, Savepoint, JumpGate, CosmeticPropAnim); AnimationState4 and
// AnimationState8 add room for more (0x88, 0x108: Creature at 0x120, UserParamProp, Teleporter).
// The three copy constructors (0x162BF0, 0x162DC0, 0x163010) copy 0x28 / 0x108 bytes, then walk
// `count` slots of 0x20 bytes from 0x08.

struct AnimData;

// A playing animation (0x20 bytes).
struct AnimSlot {
    AnimData *anim;             // 0x00
    int *frame;                 // 0x04: frame state (getFreeFrameState), whose +0x14 points back at this slot
    char pad08[0x1C - 8];
    unsigned short flags;       // 0x1C: the copy gives the slot a frame state of its own only if 0x4800 is set
    char pad1E[2];
};

struct AnimationState {
    int *current;               // 0x00: object whose +0x610 field points back at this state
    char count;                 // 0x04: slots in use
    char capacity;              // 0x05: slots there is room for
#if defined(NONMATCHING) || defined(PROP_UNIT)   // only used by the Prop unit; a new name here shifts CSE hashing of matched functions
    unsigned short status;      // 0x06: 0x80 = the animation has finished
#else
    char pad06[2];
#endif
    AnimSlot slots[1];          // 0x08; the derived states continue this array

    AnimationState() { capacity = 1; }  // the `sb 1,5` the AnimationState8 copy starts with
    AnimationState(const AnimationState &other);    // __14AnimationStateRC14AnimationState
    ~AnimationState();                              // _$_14AnimationState (~Creature, through an inline one)
};

struct AnimationState4 : AnimationState {
    AnimSlot more[3];           // 0x28

    AnimationState4() { capacity = 4; }
    AnimationState4(const AnimationState4 &other);  // __15AnimationState4RC15AnimationState4
};

struct AnimationState8 : AnimationState {
    AnimSlot more[7];           // 0x28

    AnimationState8() { capacity = 8; }  // Creature's constructor stores only the 8
    AnimationState8(const AnimationState8 &other);  // __15AnimationState8RC15AnimationState8
};

#if defined(NONMATCHING) || defined(PROP_UNIT)   // see `status` above
struct Point2;
struct Point3;
// Advances the animation by one frame, moving *pos (and *vel, *turn when given) by what it carries.
void animAdvanceAnimation(AnimationState *a, Point3 *pos, Point2 *vel, short *turn);
#endif

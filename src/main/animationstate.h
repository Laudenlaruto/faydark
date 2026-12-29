#pragma once
// Unit main/AnimationState: an object's animation player. AnimationState has room for one playing
// animation (0x28 bytes: Gold, Chest, Savepoint, JumpGate, CosmeticPropAnim); AnimationState4 and
// AnimationState8 add room for more (0x88, 0x108: Creature at 0x120, UserParamProp, Teleporter).
// The three copy constructors (0x162BF0, 0x162DC0, 0x163010) copy 0x28 / 0x108 bytes, then walk
// `count` slots of 0x20 bytes from 0x08.

struct AnimData;

struct animComponent;

// The evaluated state of a playing animation (getFreeFrameState).
#ifdef ANIMFRAME_BONES           // animationstate.cpp
// What the evaluator remembers of a bone: the frame it was last worked out for, where it was then and how fast it moved.
struct AnimFrameBone {
    short time;                 // 0x00
    float x, y, z;              // 0x04
    float dx, dy, dz;           // 0x10: per frame
    float rot[4];               // 0x1C
    float rotStep[4];           // 0x2C
    AnimFrameBone() {}
};

struct AnimFrame {
    void *f00;                  // 0x00
    int f04;                    // 0x04
    int f08;                    // 0x08: 1000000 when taken
    AnimFrame *prev;            // 0x0C: list of frame states, most recently taken first
    AnimFrame *next;            // 0x10
    animComponent *owner;       // 0x14: the slot using it
    int pad18;
    AnimFrameBone bones[64];    // 0x1C: the first is how the whole animation moves
};
#else
struct AnimFrame {
    void *f00;                  // 0x00
    int f04;                    // 0x04
    int f08;                   // 0x08: 1000000 when taken
    AnimFrame *prev;            // 0x0C: list of frame states, most recently taken first
    AnimFrame *next;            // 0x10
    animComponent *owner;       // 0x14: the slot using it
    int pad18;
    short f1C;                  // 0x1C
    float f20;                  // 0x20
    float f24;                  // 0x24
    int pad28;
    float f2C;                  // 0x2C
    float f30;                  // 0x30
};
#endif

// A playing animation (0x20 bytes).
struct animComponent {
    AnimData *anim;             // 0x00
    AnimFrame *frame;           // 0x04: frame state (getFreeFrameState), whose +0x14 points back at this slot
    float f08;                  // 0x08: 1.0 when the slot is added
    float f0C;                  // 0x0C: 0.0 when added
    float f10;                  // 0x10: 1.0 when added
    float f14;                  // 0x14: 0.0 when added
    float f18;                  // 0x18: position in the animation, 0 when added
    short flags;                // 0x1C: the copy gives the slot a frame state of its own only if 0x4800 is set
    short f1E;                  // 0x1E: 0 when added
};

struct AnimationState {
    int *current;               // 0x00: object whose +0x610 field points back at this state
    char count;                 // 0x04: slots in use
    char capacity;              // 0x05: slots there is room for
    unsigned short status;      // 0x06: 0x80 = the animation has finished
    animComponent slots[1];          // 0x08; the derived states continue this array

    AnimationState() { capacity = 1; }  // the `sb 1,5` the AnimationState8 copy starts with
    AnimationState(const AnimationState &other);    // __14AnimationStateRC14AnimationState
    ~AnimationState();                              // _$_14AnimationState (~Creature, through an inline one)
};

struct AnimationState4 : AnimationState {
    animComponent more[3];           // 0x28

    AnimationState4() { capacity = 4; }
    AnimationState4(const AnimationState4 &other);  // __15AnimationState4RC15AnimationState4
};

struct AnimationState8 : AnimationState {
    animComponent more[7];           // 0x28

    AnimationState8() { capacity = 8; }  // Creature's constructor stores only the 8
    AnimationState8(const AnimationState8 &other);  // __15AnimationState8RC15AnimationState8
};

struct Point2;
struct Point3;

// An animation as loaded from a lump: the offsets in these fields become pointers (animInitAnimation).
struct AnimSoundEntry {
    char *name;                 // 0x00: 0 ends the table
    int arg;                    // 0x04: the sound it is (soundMapSound)
};

struct AnimationHeader {
    int pad00;
    int length;                 // 0x04: frames
    char *f08;                  // 0x08
    char *f0C;                  // 0x0C
    char *f10;                  // 0x10
    float f14;                  // 0x14
    char f18;                   // 0x18
    char pad19[0x34 - 0x19];
    AnimSoundEntry *sounds;     // 0x34: table of AnimSoundEntry (an offset until animInitAnimation), 0 when there is none
    char *f38;                  // 0x38: table of AnimEvent (an offset until animInitAnimation)
    char f3C;
    unsigned char soundMode;    // 0x3D
    short pad3E;
    int f40;                    // 0x40: how long its sounds last, in frames
};

// Turns the offsets inside a freshly loaded animation into pointers.
void animInitAnimation(AnimationHeader *h);
// Advances the animation by one frame, moving *pos (and *vel, *turn when given) by what it carries.
int animAdvanceAnimation(AnimationState *a, Point3 *pos, Point2 *vel, short *turn);
// The same for `time` frames (1.0 = one).
int animAdvanceAnimationTime(AnimationState *a, float time, Point3 *pos, Point2 *vel, short *turn);
// Adds an animation to a free slot (nothing happens without one); `mode` is kept in the slot and in the state's status.
void animAdd(AnimationState *a, AnimationHeader *h, int mode);
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
// The slot playing h, or 0.
animComponent *animGetAnimComponent(AnimationState *a, AnimationHeader *h);
// Takes the least recently used frame state (from a slot that has no frame state of its own yet).
AnimFrame *getFreeFrameState(void);
// Brings the slot's frame state up to its position.
void updateAnimation(animComponent *c);
// Index of the first slot with any of `flags` set, or -1000000000.
int animFindComponentWithFlags(AnimationState *a, int flags);

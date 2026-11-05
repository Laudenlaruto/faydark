// Unit main/AnimationState.

#include "animationstate.h"

void animResetFramestates(AnimationState *a)
{
    if (a->current != 0) {
        *(int *)((char *)a->current + 0x610) = 0;
        a->current = 0;
    }
    for (int i = 0; i < a->count; i++) {
        if (a->slots[i].frame != 0) {
            *(int *)((char *)a->slots[i].frame + 0x14) = 0;
            a->slots[i].frame = 0;
        }
    }
}

int animAdvanceAnimation(AnimationState *a, Point3 *pos, Point2 *vel, short *turn)
{
    return animAdvanceAnimationTime(a, 1.0f, pos, vel, turn);
}

#ifdef NONMATCHING
// 15/33 aligned, same size: retail numbers the count/capacity temporaries the other way round (a0/a1), keeps the slot
// pointer in a0, and loads 1.0 into $f0 and 0.0 into $f1 (ours the opposite), storing the four floats in the order
// 0x0C, 0x08, 0x10, 0x14; the source order of those stores and of the two locals did not change which is which.
void animAdd(AnimationState *a, AnimationHeader *h, int mode)
{
    if (h && a->count < a->capacity) {
        AnimSlot *s = &a->slots[a->count];
        a->count++;
        a->status |= mode;
        s->anim = (AnimData *)h;
        s->f18 = 0;
        s->f1E = 0;
        if (s->frame) {
            *(int *)((char *)s->frame + 0x14) = 0;
            s->frame = 0;
        }
        float one = 1.0f;
        float zero = 0.0f;
        s->flags = mode;
        s->f0C = zero;
        s->f08 = one;
        s->f10 = one;
        s->f14 = zero;
    }
}
#endif

#ifdef NONMATCHING
// 24/29 aligned: retail checks the first entry's offset before storing the table pointer back and loads it again in
// the loop body (ours keeps the first load, and in a different register); an int-typed `sounds` field loads it after
// the store instead.
void animInitAnimation(AnimationHeader *h)
{
    int base = (int)h;
    h->f08 = h->f08 + base;
    h->f10 = h->f10 + base;
    h->f0C = h->f0C + base;
    if (h->sounds) {
        AnimSoundEntry *e = (AnimSoundEntry *)((char *)h->sounds + base);
        h->sounds = e;
        while (e->offset) {
            e->offset += base;
            e++;
        }
    }
    if (h->f38)
        h->f38 = h->f38 + base;
}
#endif

#ifdef NONMATCHING
// animAdd with the four slot floats given (the first float parameter is not used). Same shape and size as retail
// (14/30 aligned): the count/capacity temporaries are numbered the other way round and the 0x14 float store is hoisted
// above the flags store; same as animAdd above, farm material.
void animAddHairy(AnimationState *a, AnimationHeader *h, float unused, float f08, float f0C, float f10, float f14, int mode)
{
    if (h && a->count < a->capacity) {
        AnimSlot *s = &a->slots[a->count++];
        a->status |= mode;
        s->anim = (AnimData *)h;
        s->f18 = 0;
        s->f1E = 0;
        if (s->frame) {
            *(int *)((char *)s->frame + 0x14) = 0;
            s->frame = 0;
        }
        s->flags = mode;
        s->f08 = f08;
        s->f0C = f0C;
        s->f10 = f10;
        s->f14 = f14;
    }
}
#endif

// The slot playing h, or 0.
AnimSlot *animGetAnimComponent(AnimationState *a, AnimationHeader *h)
{
    if (!a || !h)
        return 0;
    for (int i = 0; i < a->count; i++) {
        if (a->slots[i].anim == (AnimData *)h)
            return &a->slots[i];
    }
    return 0;
}

// animGetAnimComponent as the inline the other callers in this unit expand.
static inline AnimSlot *findComponent(AnimationState *a, AnimationHeader *h)
{
    if (!a || !h)
        return 0;
    for (int i = 0; i < a->count; i++) {
        if (a->slots[i].anim == (AnimData *)h)
            return &a->slots[i];
    }
    return 0;
}

// Sets the blend of the slot playing h (its fade and the other floats start over).
void animSetBlend(AnimationState *a, AnimationHeader *h, float blend)
{
    AnimSlot *s = findComponent(a, h);
    if (s) {
        s->f08 = blend;
        s->f10 = 1.0f;
        s->f0C = 0.0f;
        s->f14 = 0.0f;
    }
}

extern const float D_0047FF9C;      // fade times below this are instant
extern const float D_0047FFA0;

#ifdef NONMATCHING
// animInc 51/52 and animDec 48/50 aligned, same size: only the position of the constant load (retail loads 0.0 / 1.0
// into $f2 before the two lwc1 of f08/f10, ours after them) differs.
// Draft from the asm: starts fading the slot playing h in over `time` seconds (60 frames each): f0C is the blend change
// per frame (a whole unit per frame when the time is below the threshold), f10 the target.
void animInc(AnimationState *a, AnimationHeader *h, float time)
{
    AnimSlot *s = findComponent(a, h);
    if (s) {
        float zero = 0.0f;
        s->f08 = s->f10 < s->f08 ? s->f10 : s->f08;
        if (s->f08 < zero)
            s->f08 = zero;
        float rate;
        if (time < D_0047FF9C)
            rate = 1.0f;
        else
            rate = 1.0f / (time * 60.0f);
        s->f0C = rate;
        s->f10 = 1.0f;
    }
}

// The same, fading out.
void animDec(AnimationState *a, AnimationHeader *h, float time)
{
    AnimSlot *s = findComponent(a, h);
    if (s) {
        s->f08 = s->f08 < s->f10 ? s->f08 : s->f10;
        if (s->f08 > 1.0f)
            s->f08 = 1.0f;
        float rate;
        if (time < D_0047FFA0)
            rate = 1.0f;
        else
            rate = 1.0f / (time * 60.0f);
        s->f10 = 0;
        s->f0C = -rate;
    }
}
#endif

// Index of the first slot with any of `flags` set, or -1000000000 (no slot).
int animFindComponentWithFlags(AnimationState *a, int flags)
{
    for (int i = 0; i < a->count; i++) {
        if (a->slots[i].flags & flags)
            return i;
    }
    return -1000000000;
}

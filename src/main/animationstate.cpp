// Unit main/AnimationState.

#include "animationstate.h"
#include "math3d.h"
#include "light.h"          // Packet
#include "body.h"           // Quat
#include "creature.h"       // iatan2

extern unsigned int eRandState;
extern float groupVolumeScale[];    // volume of each sound group
extern float pitchTab[128];         // 1.0 in the middle (64)
struct _vagHeader;

void animResetFramestates(AnimationState *a)
{
    if (a->current != 0) {
        *(int *)((char *)a->current + 0x610) = 0;
        a->current = 0;
    }
    for (int i = 0; i < a->count; i++) {
        if (a->slots[i].frame != 0) {
            a->slots[i].frame->owner = 0;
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
        animComponent *s = &a->slots[a->count];
        a->count++;
        a->status |= mode;
        s->anim = (AnimData *)h;
        s->f18 = 0;
        s->f1E = 0;
        if (s->frame) {
            s->frame->owner = 0;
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

// Matched by the permuter farm (2 changed lines from the draft).
void animInitAnimation(AnimationHeader * h) {
    int base = (int) h;
    h->f08 = h->f08 + base;
    h->f10 = h->f10 + base;
    h->f0C = h->f0C + base;
    if (h->sounds) {
        AnimSoundEntry * e = (AnimSoundEntry *) ((char *) h->sounds + base);
        h->sounds = e;
        while (e->offset) {
            e++;
            e--;
            e->offset += base;
            e++;
        }
    }
    if (h->f38) h->f38 = h->f38 + base;
}


#ifdef NONMATCHING
// animAdd with the four slot floats given (the first float parameter is not used). Same shape and size as retail
// (14/30 aligned): the count/capacity temporaries are numbered the other way round and the 0x14 float store is hoisted
// above the flags store; same as animAdd above, farm material.
void animAddHairy(AnimationState *a, AnimationHeader *h, float unused, float f08, float f0C, float f10, float f14, int mode)
{
    if (h && a->count < a->capacity) {
        animComponent *s = &a->slots[a->count++];
        a->status |= mode;
        s->anim = (AnimData *)h;
        s->f18 = 0;
        s->f1E = 0;
        if (s->frame) {
            s->frame->owner = 0;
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
animComponent *animGetAnimComponent(AnimationState *a, AnimationHeader *h)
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
static inline animComponent *findComponent(AnimationState *a, AnimationHeader *h)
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
    animComponent *s = findComponent(a, h);
    if (s) {
        s->f08 = blend;
        s->f10 = 1.0f;
        s->f0C = 0.0f;
        s->f14 = 0.0f;
    }
}

extern const float D_0047FF44;      // fade-in times below this are instant (animAddOneShot)
extern const float D_0047FF48;      // fade-out times below this are instant (animAddOneShot)
extern const float D_0047FF4C;
extern const float D_0047FF50;      // fade times below this are instant (animAddTransitionTo)

#ifdef NONMATCHING
// 65/66 identical, same size and every instruction aligned: only the target of the first branch differs (retail jumps
// past the `lui at,0x3f80` that precedes the second 1.0 constant, ours onto it).
// Adds h in a slot of its own, fading in over `fadeIn` seconds and fading out `fadeOut` seconds before its end; it
// takes the last slot when they are all in use.
void animAddOneShot(AnimationState *a, AnimationHeader *h, float fadeIn, float fadeOut, int mode)
{
    if (h) {
        int n = a->count;
        if (n >= a->capacity) {
            n--;
            if (a->slots[n].frame) {
                a->slots[n].frame->owner = 0;
                a->slots[n].frame = 0;
            }
        }
        animComponent *s = &a->slots[n];
        a->count = n + 1;
        a->status |= mode;
        s->anim = (AnimData *)h;
        s->f18 = 0;
        s->f1E = 0;
        if (s->frame) {
            s->frame->owner = 0;
            s->frame = 0;
        }
        s->flags = mode;
        s->f08 = 0;
        float in;
        if (fadeIn < D_0047FF44)
            in = 1.0f;
        else
            in = 1.0f / (fadeIn * 60.0f);
        s->f0C = in;
        float out;
        if (fadeOut < D_0047FF48)
            out = 1.0f;
        else
            out = 1.0f / (fadeOut * 60.0f);
        s->f14 = -out;
        float seconds = (float)h->length * D_0047FF4C * 60.0f;
        s->f10 = seconds * out;
    }
}
#endif

// Adds h in a slot of its own, fading in over `time` seconds (not at all when it is the first); it takes the last slot
// when they are all in use.
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float time, int mode)
{
    if (h) {
        int n = a->count;
        if (n >= a->capacity) {
            n--;
            if (a->slots[n].frame) {
                a->slots[n].frame->owner = 0;
                a->slots[n].frame = 0;
            }
        }
        if (n == 0)
            time = 0.0f;
        animComponent *s = &a->slots[n];
        a->count = n + 1;
        a->status |= mode;
        s->anim = (AnimData *)h;
        s->f18 = 0;
        s->f1E = 0;
        if (s->frame) {
            s->frame->owner = 0;
            s->frame = 0;
        }
        s->flags = mode;
        float rate;
        s->f08 = 0;
        if (time < D_0047FF50)
            rate = 1.0f;
        else
            rate = 1.0f / (time * 60.0f);
        s->f0C = rate;
        s->f10 = 1.0f;
        s->f14 = 0;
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
    animComponent *s = findComponent(a, h);
    if (s) {
        float v = s->f10 < s->f08 ? s->f10 : s->f08;
        s->f08 = v;
        if (v < 0.0f)
            s->f08 = 0.0f;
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
    animComponent *s = findComponent(a, h);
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

#ifdef NONMATCHING
// 5/37 aligned, same size: only registers and the position of the count < capacity test differ (retail numbers
// count/capacity a0/v1 and tests after loading the previous slot's length; moving that load above the test in the
// source makes the function bigger).
// Adds h behind the last slot, positioned so that it starts where that one ends.
void animAddToEnd(AnimationState *a, AnimationHeader *h, int mode)
{
    if (h && a->count < a->capacity) {
        animComponent *s = &a->slots[a->count];
        animComponent *prev = s - 1;
        float pos = prev->f18 - (float)((AnimationHeader *)prev->anim)->length;
        a->count++;
        a->status |= mode;
        s->anim = (AnimData *)h;
        s->f18 = pos;
        if (s->frame) {
            s->frame->owner = 0;
            s->frame = 0;
        }
        s->flags = mode;
        s->f14 = 0.0f;
        s->f0C = 0.0f;
        s->f10 = 1.0f;
        s->f08 = 1.0f;
    }
}
#endif

// After a slot has been moved: brings its frame state up to the new position.
static inline void syncFrame(animComponent *s)
{
    if (s->flags & 0x800) {
        updateAnimation(s);
        AnimFrame *f = s->frame;
        float d = s->f18 - (float)f->f1C;
        f->f20 = f->f20 - (f->f20 + f->f2C * d);
        f->f24 = f->f24 - (f->f24 + f->f30 * d);
    }
}

// Jumps the newest slot to its end.
void animSetToEnd(AnimationState *a)
{
    if (a->current) {
        int *cur = a->current;
        a->current = 0;
        cur[0x610 / 4] = 0;
    }
    if (a->count) {
        int last = a->count - 1;
        animComponent *s = &a->slots[last];
        s->f18 = (float)((AnimationHeader *)s->anim)->length;
        syncFrame(s);
    }
}

extern "C" float fmodf(float, float);
extern const float D_0047FF98;
extern int frameNm;

#ifdef NONMATCHING
// 58/62 aligned, same size: retail keeps the scale (D_0047FF98) in $f21 and 60.0 in $f20, ours the opposite; the
// permuter found nothing in 100 s. rasolve: "exact" with the 60.0 constant allocated first (global allocator), i.e.
// retail's 60.0f pseudo outranks the scale; a named `const float` for it, pointer iteration and reordered
// operands did not change that. Farm material.
// Puts every slot at the position the global frame counter gives it (60 frames a second of the scale in D_0047FF98).
void animGlobalSync(AnimationState *a)
{
    for (int i = 0; i < a->count; i++) {
        animComponent *s = &a->slots[i];
        s->f18 = fmodf((float)frameNm * D_0047FF98 * 60.0f, (float)((AnimationHeader *)s->anim)->length);
        syncFrame(s);
    }
}
#endif

extern const float D_0047FF54;      // fade times below this are instant (animRemove)

#ifdef NONMATCHING
// 16/58 aligned, 4 bytes short. Retail walks the slots with separate pointers (one for the slot, one for its frame
// field, one for the destination) and re-reads count each round; ours indexes. Pointer versions are further off.
// Also animRemove below: draft from the asm, 41/107 aligned.
// Drops the slots that are not marked permanent (0x1000), keeping the others in order.
void animRemoveNonpermanentAnimations(AnimationState *a)
{
    char kept = 0;
    for (int i = 0; i < a->count; i++) {
        animComponent *s = &a->slots[i];
        if (!(s->flags & 0x1000)) {
            if (s->frame) {
                s->frame->owner = 0;
                s->frame = 0;
            }
        } else {
            a->slots[kept] = *s;
            if (s->frame && kept != i) {
                s->frame = 0;
                a->slots[kept].frame->owner = &a->slots[kept];
            }
            kept++;
        }
    }
    a->count = kept;
}

// Removes h: fades it out over `time` seconds, or at once when time is 0.
void animRemove(AnimationState *a, AnimationHeader *h, float time)
{
    if (h) {
        for (int i = 0; i < a->count; i++) {
            if (a->slots[i].anim != (AnimData *)h)
                continue;
            if (time != 0.0f) {
                animComponent *s = &a->slots[i];
                if (s->f08 > 1.0f)
                    s->f08 = 1.0f;
                float rate;
                if (time < D_0047FF54)
                    rate = 1.0f;
                else
                    rate = 1.0f / (time * 60.0f);
                s->f0C = -rate;
                if (s->f10 > 1.0f)
                    s->f10 = 1.0f;
                s->f14 = 0;
                s->flags &= 0xEFFB;
            } else {
                animResetFramestates(a);
                for (int j = i; j < a->count - 1; j++)
                    a->slots[j] = a->slots[j + 1];
                a->count--;
                i--;
            }
        }
    }
}
#endif

// The evaluated pose of an animation: a 16-byte header with the bone count at 8, then one 0x18-byte matrix per bone
// (three columns of three 1/4096 rotation entries and a 1/64 translation entry, 8 bytes each).
struct AnimBoneColumn {
    short rot[3];
    short trans;
};

struct AnimPose {
    int pad00;
    int pad04;
    short bones;
    short pad0A;
    int pad0C;
    AnimBoneColumn columns[1][3];       // [bone][column], from 0x10
};

extern AnimPose identityResult;
void evaluateAnimation(AnimationState *a, bool all);

// An evaluated pose with the bookkeeping the evaluator keeps behind it (AnimPose is its start).
struct AnimResult {
    AnimPose pose;
    char pad[0x610 - sizeof(AnimPose)];
    AnimationState *owner;      // 0x610: the state using it
    AnimResult *prev;           // 0x614: list of results, most recently used first
    AnimResult *next;           // 0x618
    int lastUsed;               // 0x61C: drawFrameNm of the last use
};

extern AnimResult *arList;
extern AnimResult *arListBack;
extern int drawFrameNm;
extern AnimResult emergencyResult;

#ifdef NONMATCHING
// Draft from the asm, 30/67 aligned, same size (0x10c): retail keeps a second copy of the result pointer (a2) for the
// pose and orders the packet stores differently. Loads the pose of a state into the packet: a DMA ref tag to the pose,
// then an MSCAL.
void animLoadBoneMatricies(Packet *p, AnimationState *a)
{
    AnimResult *r = (AnimResult *)a->current;
    if (r == &emergencyResult) {
        a->current = 0;
        r->owner = 0;
        r = 0;
    }
    if (r == 0) {
        evaluateAnimation(a, true);
        r = (AnimResult *)a->current;
    }
    AnimPose *pose;
    if (r) {
        int next = (int)r->next;
        r->lastUsed = drawFrameNm;
        if (next) {
            if (r->prev == 0)
                arListBack = r->next;
            else
                r->prev->next = r->next;
            r->next->prev = r->prev;
            r->prev = arList;
            arList->next = r;
            arList = r;
            r->next = 0;
        }
        pose = &r->pose;
    } else {
        pose = &identityResult;
    }
    unsigned long long *q = (unsigned long long *)p->cur;
    unsigned *t = p->cur + 4;
    p->cur = p->cur + 8;
    p->tag = t;
    q[1] = 0;
    q[0] = ((unsigned long long)(int)pose << 32) | ((pose->bones * 0x18 + 0x1F) >> 4) | 0x30000000;
    q[3] = 0x1400003A;
    q[2] = 0x10000000;
}
#endif

#ifdef NONMATCHING
// 41/81 aligned, 4 bytes over: retail keeps the state in s1, the bone in s0 and the matrix in s2 (ours s0, s2, s1),
// loads the pose into a1 and computes the bone's address once for the three translation entries.
// The matrix of one bone (clamped to the pose's bones) of the animation's current pose.
void animGetBoneMatrix(AnimationState *a, int bone, Matrix34 *out)
{
    if (a->current == 0)
        evaluateAnimation(a, false);
    AnimPose *pose = (AnimPose *)a->current;
    if (pose == 0)
        pose = &identityResult;
    int last = pose->bones - 1;
    bone = bone <= 0 ? 0 : bone;
    bone = bone >= last ? last : bone;
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++)
            out->m[row * 3 + col] = (float)pose->columns[bone][col].rot[row] * (1.0f / 4096.0f);
    }
    out->m[9] = (float)pose->columns[bone][0].trans * (1.0f / 64.0f);
    out->m[10] = (float)pose->columns[bone][1].trans * (1.0f / 64.0f);
    out->m[11] = (float)pose->columns[bone][2].trans * (1.0f / 64.0f);
}
#endif

#ifdef NONMATCHING
// 22/53 aligned, 4 bytes over (0xd4 vs 0xd0); rasolve: not just register allocation. Retail's loop tests p->next with a
// branch-likely and reuses it as the new back; same logic as below.
extern AnimFrame *fsList;           // the most recently taken frame state
extern AnimFrame *fsListBack;       // the least recently taken one

// Hands out the frame state at the back of the list. Frame states whose slots keep one for good (flags 0x4800) are
// moved to the front first.
AnimFrame *getFreeFrameState(void)
{
    AnimFrame *back = fsListBack;
    AnimFrame *p = back;
    if (back->owner) {
        AnimFrame *head = fsList;
        if (back->owner->flags & 0x4800) {
            AnimFrame *newBack = back;
            do {
                if (p->next) {
                    if (p->prev == 0)
                        newBack = p->next;
                    else
                        p->prev->next = p->next;
                    back = newBack;
                    p->next->prev = p->prev;
                    p->prev = head;
                    head->next = p;
                    head = p;
                    head->next = 0;
                }
                p = back;
            } while (back->owner && (back->owner->flags & 0x4800));
            fsList = head;
            fsListBack = newBack;
        }
    }
    AnimFrame *next = back->next;
    animComponent *owner = back->owner;
    fsListBack = next;
    next->prev = 0;
    if (owner)
        owner->frame = 0;
    back->prev = fsList;
    fsList->next = back;
    fsList = back;
    back->f08 = 1000000;
    back->next = 0;
    back->f20 = 0;
    back->f24 = 0;
    back->owner = 0;
    return back;
}
#endif

// The part of a frame state after its list links, copied as one block (0xF00 bytes from 0x1C).
struct FrameBlock {
    int w[0x3C0];
};

// A state copied from another one: every slot that keeps a frame state of its own (flags 0x4800) gets a fresh one with
// the contents of the original's; the others get none.
AnimationState::AnimationState(const AnimationState &other)
{
    *this = other;
    current = 0;
    for (int i = 0; i < capacity; i++) {
        if (!(slots[i].flags & 0x4800)) {
            slots[i].frame = 0;
        } else {
            AnimFrame *f = getFreeFrameState();
            slots[i].frame = f;
            f->owner = &slots[i];
            AnimFrame *src = other.slots[i].frame;
            f->f08 = src->f08;
            f->f00 = src->f00;
            f->f04 = src->f04;
            *(FrameBlock *)&f->f1C = *(FrameBlock *)&src->f1C;
        }
    }
}

AnimationState4::AnimationState4(const AnimationState4 &other)
{
    *this = other;
    current = 0;
    for (int i = 0; i < capacity; i++) {
        if (!other.slots[i].frame) {
            slots[i].frame = 0;
        } else if (!(slots[i].flags & 0x4800)) {
            slots[i].frame = 0;
        } else {
            AnimFrame *f = getFreeFrameState();
            slots[i].frame = f;
            f->owner = &slots[i];
            AnimFrame *src = other.slots[i].frame;
            f->f08 = src->f08;
            f->f00 = src->f00;
            f->f04 = src->f04;
            *(FrameBlock *)&f->f1C = *(FrameBlock *)&src->f1C;
        }
    }
}

AnimationState8::AnimationState8(const AnimationState8 &other)
{
    *this = other;
    current = 0;
    for (int i = 0; i < capacity; i++) {
        if (!other.slots[i].frame) {
            slots[i].frame = 0;
        } else if (!(slots[i].flags & 0x4800)) {
            slots[i].frame = 0;
        } else {
            AnimFrame *f = getFreeFrameState();
            slots[i].frame = f;
            f->owner = &slots[i];
            AnimFrame *src = other.slots[i].frame;
            f->f08 = src->f08;
            f->f00 = src->f00;
            f->f04 = src->f04;
            *(FrameBlock *)&f->f1C = *(FrameBlock *)&src->f1C;
        }
    }
}

#ifdef NONMATCHING
// Draft, 67/124 aligned, same size (0x1fc) but retail's frame is 16 bytes bigger: it loads glistp into a stack slot at 0(sp)
// in the middle (dead store, unexplained), computes the fsListBack address from the same register as the first loop's
// end (ours folds it into a lui) and loads the powf base before the call.
// The frame states (0xF1C bytes each) and the evaluated poses (0x620 bytes each) the animation system hands out, both
// kept in lists with the most recently used first.
struct FrameStateSlot : AnimFrame {
    char slotPad[0xF1C - sizeof(AnimFrame)];
};
extern FrameStateSlot frameStates[150];
extern AnimResult animResults[100];
extern "C" void *memset(void *, int, unsigned);
extern "C" float powf(float, float);
extern const float D_0047FF80;      // base of pitchTab: pitchTab[64 + n] = base ^ n
extern AnimFrame *fsList;
extern AnimFrame *fsListBack;

// Links all the frame states and poses into their lists, builds the identity pose (1.0 on the diagonal of every
// bone) and fills the pitch table.
void animInit(void)
{
    memset(frameStates, 0, sizeof(frameStates));
    fsList = &frameStates[0];
    frameStates[0].prev = &frameStates[1];
    for (int i = 1; i < 149; i++) {
        frameStates[i].prev = &frameStates[i + 1];
        frameStates[i].next = &frameStates[i - 1];
    }
    fsListBack = &frameStates[149];
    frameStates[149].next = &frameStates[148];

    memset(animResults, 0, sizeof(animResults));
    arList = &animResults[0];
    animResults[0].prev = &animResults[1];
    for (int i = 1; i < 99; i++) {
        animResults[i].prev = &animResults[i + 1];
        animResults[i].next = &animResults[i - 1];
    }
    arListBack = &animResults[99];
    animResults[99].next = &animResults[98];

    identityResult.pad04 = 0x6DC18000;
    identityResult.bones = 64;
    for (int i = 0; i < 64; i++) {
        for (int c = 0; c < 3; c++) {
            for (int k = 0; k < 3; k++) {
                if (c == k)
                    identityResult.columns[i][c].rot[k] = 0x1000;
            }
        }
    }
    for (int i = -64; i < 64; i++)
        pitchTab[i + 64] = powf(D_0047FF80, (float)i);
}
#endif

#ifdef NONMATCHING
// 8/10 aligned, same size: retail stores the tag pointer (0x04) last, in the delay slot of the return, after both
// quadword stores; ours moves it up to the top whatever the source order or pointer types.
// Starts a VIF packet that loads the identity matrices: a DMA tag (cnt) followed by an MSCAL.
void animLoadIdentityMatricies(Packet *p)
{
    unsigned long long *q = (unsigned long long *)p->cur;
    q[0] = 0x10000000;
    p->cur = (unsigned *)(q + 2);
    q[1] = 0x1400001E;
    p->tag = (unsigned *)q;
}
#endif

AnimationState::~AnimationState()
{
    if (current) {
        current[0x610 / 4] = 0;
        current = 0;
    }
    for (int i = 0; i < capacity; i++) {
        if (slots[i].frame) {
            slots[i].frame->owner = 0;
            slots[i].frame = 0;
        }
    }
}

// One entry of an animation's event table (0x1C bytes, ended by a time of 0x7FFFFFFF).
struct AnimSoundEvent {
    int time;                   // 0x00
    short sound;                // 0x04: index into the animation's sound table, or -1 (none), -3, -4 (special)
    char pad06[2];
    signed char group;          // 0x08: 1..6 = a random-choice group (one entry of it plays), 0 = always plays
    char pad09;
    char b0A, b0B, b0C, b0D, b0E;       // the pitch / volume / delay spreads of an animSound
    char pad0F[0x1C - 0x0F];
};

extern "C" int strcmp(const char *, const char *);
extern const char D_00463398[];
extern const char D_00483F80[];
int soundMapSound(char *name, int unused);
void soundComputeSequenceLength(AnimationHeader *h);

#ifdef NONMATCHING
// Draft from the asm, 56/158 aligned, 0x230 vs 0x278 bytes: same passes over the event table, retail uses one
// register fewer and keeps the event pointer in a register instead of re-reading h->f38 in the first pass.
// Looks up the sounds of a freshly loaded animation and cleans up its event table.
void animMapAnimationSounds(AnimationHeader *h)
{
    if (h->sounds) {
        int count = 0;
        if (h->sounds[0].offset) {
            int i = 0;
            do {
                count++;
                h->sounds[i].arg = soundMapSound((char *)h->sounds[i].offset, 0);
                i++;
            } while (h->sounds[i].offset);
        }
        AnimSoundEvent *ev = (AnimSoundEvent *)h->f38;
        if (ev[0].time != 0x7FFFFFFF) {
            for (int i = 0; ((AnimSoundEvent *)h->f38)[i].time != 0x7FFFFFFF; i++) {
                ev = (AnimSoundEvent *)h->f38;
                if (ev[i].sound >= 0) {
                    if (strcmp((char *)h->sounds[ev[i].sound].offset, D_00463398) == 0)
                        ev[i].sound = -3;
                    else if (strcmp((char *)h->sounds[ev[i].sound].offset, D_00483F80) == 0)
                        ev[i].sound = -4;
                }
            }
        }
        if (h->soundMode == 0) {
            ev = (AnimSoundEvent *)h->f38;
            for (int i = 0; ev[i].time != 0x7FFFFFFF; i++) {
                ev[i].b0A = 0;
                ev[i].b0B = 0;
                ev[i].b0C = 0;
                ev[i].b0D = 0;
                ev[i].b0E = 0;
            }
        }
        if (h->soundMode < 2) {
            ev = (AnimSoundEvent *)h->f38;
            for (int i = 0; ev[i].time != 0x7FFFFFFF; i++) {
                if (ev[i].sound < -2 || ev[i].sound >= count)
                    ev[i].sound = count ? 0 : -1;
            }
        }
        soundComputeSequenceLength(h);
        h->f40 = 60.0f;
    }
}
#endif

// A sound attached to an animation: pitch and volume entries (indices into pitchTab around 64), each with a random
// spread, and a random delay.
struct animSound {
    char pad00[0x0A];
    signed char pitch;          // 0x0A
    signed char pitchSpread;    // 0x0B: also spreads the playback rate (powf)
    signed char volume;         // 0x0C
    signed char volumeSpread;   // 0x0D
    signed char delaySpread;    // 0x0E
};

extern "C" float powf(float, float);
extern const float D_0047FF58;      // powf base
extern const float D_0047FF5C;      // seconds per delay step
int soundPlaySound(_vagHeader *snd, Point3 *at, float volume, float pitch, float pan);

// Plays the sound of an animation with the randomness its entry asks for.
void animPlaySound(void *vag, Point3 *at, animSound *snd, int group)
{
    if (vag) {
        int volume = snd->volume * 2;
        if (snd->volumeSpread > 0) {
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            volume += (int)(eRandState >> 16) % (snd->volumeSpread * 4 + 1) - snd->volumeSpread * 2;
        }
        volume += 64;
        int pitchIndex = snd->pitch + 64;
        if (volume < 0)
            volume = 0;
        if (pitchIndex < 0)
            pitchIndex = 0;
        if (volume >= 128)
            volume = 127;
        if (pitchIndex >= 128)
            pitchIndex = 127;
        float vol = pitchTab[volume];
        float rate = pitchTab[pitchIndex];
        if (snd->pitchSpread > 0) {
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            rate *= powf(D_0047FF58, (float)((int)(eRandState >> 16) % (snd->pitchSpread * 16) - snd->pitchSpread * 8) * 0.125f);
        }
        float delay;
        if (snd->delaySpread != 0) {
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            delay = (float)((int)(eRandState >> 16) % (snd->delaySpread + 1)) * D_0047FF5C;
        } else {
            delay = 0.0f;
        }
        soundPlaySound((_vagHeader *)vag, at, rate, vol * groupVolumeScale[group], delay);
    }
}

extern void (*specialHandler)(int, Point3);

// Plays the sound events first..end-1 of an animation. The events of a random-choice group (1..6) are alternatives: one
// of them is picked with equal chance, the others are skipped; negative sound numbers go to the special handler.
void playSoundGroup(AnimationHeader *h, int first, int end, Point3 *at)
{
    signed char played = 0;
    for (int i = first; i < end; i++) {
        AnimSoundEvent *e = &((AnimSoundEvent *)h->f38)[i];
        if ((unsigned char)(e->group - 1) < 6) {
            if ((played >> e->group) & 1)
                continue;
            int n = 1;
            for (int j = i + 1; j < end; j++) {
                if (((AnimSoundEvent *)h->f38)[j].group == e->group)
                    n++;
            }
            eRandState = eRandState * 0x19660D + 0x3C6EF35F;
            if (1.0f / (float)n < (float)(int)(eRandState >> 16) * (1.0f / 65536.0f))
                continue;
            played |= 1 << e->group;
        }
        if (e->sound >= 0) {
            animPlaySound((void *)h->sounds[e->sound].arg, at, (animSound *)e, (unsigned char)h->f3C);
        } else if (e->sound < -1) {
            if (specialHandler)
                specialHandler(e->sound, *at);
        }
    }
}

#ifdef NONMATCHING
// 33/41 aligned, same size: register numbering of the float temporaries only (rasolve: partial, 36/41 at best).
// Takes the heading out of a rotation: returns it and leaves the rotation without it.
int extractRotation(Quat *q)
{
    float y = q->y;
    float x = q->x;
    float z = q->z;
    float w = q->w;
    float s = 2.0f * (x * y + z * w);
    int heading = iatan2(s, x * x - y * y - z * z + w * w);
    Quat undo;
    makeQuaternion(&undo, (short)-heading, 0.0f, 0.0f, 1.0f);
    quatMul(q, &undo, q);
    return heading;
}
#endif

// Puts the newest slot at a random position of its animation.
void animRandomizeTime(AnimationState *a)
{
    if (a->count) {
        int last = a->count - 1;
        animComponent *s = &a->slots[last];
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        s->f18 = (float)(int)(eRandState >> 16) *(1.0f / 65536.0f) * (float)((AnimationHeader *)s->anim)->length;
        syncFrame(s);
    }
}

// Puts the newest slot at the position of the one before it (the start if that is past its end).
void animMatchTime(AnimationState *a)
{
    if (a->count >= 2) {
        int last = a->count - 1;
        animComponent *s = &a->slots[last];
        s->f18 = (s - 1)->f18;
        if ((float)((AnimationHeader *)s->anim)->length <= s->f18)
            s->f18 = 0.0f;
        syncFrame(s);
    }
}

// Jumps the newest slot to its end at full blend.
void animSetToEndFullyBlended(AnimationState *a)
{
    if (a->current) {
        int *cur = a->current;
        a->current = 0;
        cur[0x610 / 4] = 0;
    }
    if (a->count) {
        int last = a->count - 1;
        animComponent *s = &a->slots[last];
        float one = 1.0f;
        s->f08 = one;
        s->f10 = one;
        s->f18 = (float)((AnimationHeader *)s->anim)->length;
    }
}

#ifdef NONMATCHING
// 33/42 aligned, same size: the integers match (one variable for the offset and the index); left: retail has the
// group's scale in $f0 and the result in $f1 copied to $f0 in the return's delay slot (rasolve: partial, 35/42).

// The volume of an animation sound of a group: the group's scale times a table entry picked around the middle (64)
// with a random offset of up to `variance` * 2 below it, clamped to 0..1.
float animGetVolumeScale(int group, int variance)
{
    int range = variance * 2;
    int offset = 0;
    if (variance > 0) {
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        offset = (int)(eRandState >> 16) % (range + 1) - range;
    }
    offset += 64;
    if (offset < 0)
        offset = 0;
    if (offset >= 128)
        offset = 127;
    float scale = groupVolumeScale[group];
    float v = pitchTab[offset] * scale;
    if (v < 0.0f)
        v = 0.0f;
    if (v > 1.0f)
        v = 1.0f;
    return v;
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

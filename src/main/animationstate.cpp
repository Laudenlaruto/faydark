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

// Puts h in the next free slot, playing at full weight. The slot address is taken before the capacity test.
void animAdd(AnimationState *a, AnimationHeader *h, int mode)
{
    if (!h)
        return;
    animComponent *s = &a->slots[a->count];
    if (a->count < a->capacity) {
        a->count = a->count + 1;
        s->anim = (AnimData *)h;
        a->status |= mode;
        AnimFrame *f = s->frame;
        s->f18 = 0;
        s->f1E = 0;
        if (f) {
            f->owner = 0;
            s->frame = 0;
        }
        s->flags = mode;
        float one = 1.0f;
        float zero = 0.0f;
        s->f10 = one;
        s->f08 = one;
        s->f14 = zero;
        s->f0C = zero;
    }
}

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


// animAdd with the four slot floats given (the first float parameter is not used).
void animAddHairy(AnimationState *a, AnimationHeader *h, float unused, float f08, float f0C, float f10, float f14, int mode)
{
    if (!h)
        return;
    animComponent *s = &a->slots[a->count];
    if (a->count < a->capacity) {
        a->count = a->count + 1;
        s->anim = (AnimData *)h;
        a->status |= mode;
        AnimFrame *f = s->frame;
        s->f18 = 0;
        s->f1E = 0;
        if (f) {
            f->owner = 0;
            s->frame = 0;
        }
        s->f08 = f08;
        s->f0C = f0C;
        s->f10 = f10;
        s->f14 = f14;
        s->flags = mode;
    }
}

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

// Adds h behind the last slot, positioned so that it starts where that one ends.
void animAddToEnd(AnimationState *a, AnimationHeader *h, int mode)
{
    if (!h)
        return;
    animComponent *s = &a->slots[a->count];
    animComponent *prev = s - 1;
    float fa = (float)((AnimationHeader *)prev->anim)->length;
    float fb = prev->f18;
    if (a->count < a->capacity) {
        a->count = a->count + 1;
        s->anim = (AnimData *)h;
        a->status |= mode;
        AnimFrame *f = s->frame;
        s->f18 = fb - fa;
        if (f) {
            f->owner = 0;
            s->frame = 0;
        }
        s->flags = mode;
        float one = 1.0f;
        s->f14 = 0.0f;
        s->f0C = 0.0f;
        s->f08 = one;
        s->f10 = one;
    }
}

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

// 105/107 aligned, same size: retail has branch-likely forms (`bnel`, `bc1fl`) for the slot test and the time == 0 test
// where we emit plain `bne`/`bc1f` with the same delay-slot instruction.
// Removes h: fades it out over `time` seconds, or at once when time is 0.
void animRemove(AnimationState *a, AnimationHeader *h, float time)
{
    if (!h)
        return;
    for (int i = 0; i < a->count; i++) {
        if (a->slots[i].anim != (AnimData *)h)
            continue;
        if (time == 0.0f) {
            animResetFramestates(a);
            for (int j = i; j < a->count - 1; j++)
                a->slots[j] = a->slots[j + 1];
            a->count--;
            i--;
        } else {
            animComponent *s = &a->slots[i];
            float rate;
            if (s->f08 > 1.0f)
                s->f08 = 1.0f;
            if (time < D_0047FF54)
                rate = 1.0f;
            else
                rate = 1.0f / (time * 60.0f);
            s->f0C = -rate;
            if (s->f10 > 1.0f)
                s->f10 = 1.0f;
            s->f14 = 0;
            s->flags &= 0xEFFB;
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

// Matched by the permuter farm (2 changed lines from the draft).
int extractRotation(Quat * q) {
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    float s = 2.0f * (x * y + z * w);
    int heading = iatan2(s, x * x - y * y - z * z + w * w);
    Quat undo;
    makeQuaternion(& undo, (short) - heading, 0.0f, 0.0f, 1.0f);
    quatMul(q, & undo, q);
    return heading;
}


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

#ifdef NONMATCHING
// 307/312 (all code identical to retail): only the five float literals differ, because tools/place_data.py puts this
// function's .lit4 at 0x483F84 instead of 0x47FF84 (the 0x4000 comes from the vote of the five literal loads); the
// literals are the right values (0.99999995f assembles to 0x3F7FFFFF). Using the D_0047FF84.. externs instead changes
// the schedule (loads sink into the stores). Needs a look at place_data for functions whose pool has 5 literals.
// Every 16th frame the volume scale of the 300 sound groups goes back to its default (just under 1), with a few
// groups quieter: 0.9 (10, 14, 21, 31..34, 43), 0.85 (5, 18, 40), 0.8 (12) and 0.65 (72).
void animFrame(void)
{
    if (drawFrameNm & 15)
        return;
    const float full = 0.99999995f;
    groupVolumeScale[12] = 0.8f;
    groupVolumeScale[0] = full; groupVolumeScale[1] = full; groupVolumeScale[2] = full; groupVolumeScale[3] = full;
    groupVolumeScale[4] = full; groupVolumeScale[5] = 0.85f;
    groupVolumeScale[6] = full; groupVolumeScale[7] = full; groupVolumeScale[8] = full; groupVolumeScale[9] = full;
    groupVolumeScale[10] = 0.9f; groupVolumeScale[11] = full; groupVolumeScale[13] = full; groupVolumeScale[14] = 0.9f;
    groupVolumeScale[15] = full; groupVolumeScale[16] = full; groupVolumeScale[17] = full; groupVolumeScale[18] = 0.85f;
    groupVolumeScale[19] = full; groupVolumeScale[20] = full; groupVolumeScale[21] = 0.9f;
    groupVolumeScale[22] = full; groupVolumeScale[23] = full; groupVolumeScale[24] = full; groupVolumeScale[25] = full;
    groupVolumeScale[26] = full; groupVolumeScale[27] = full; groupVolumeScale[28] = full; groupVolumeScale[29] = full;
    groupVolumeScale[30] = full; groupVolumeScale[31] = 0.9f; groupVolumeScale[32] = 0.9f; groupVolumeScale[33] = 0.9f;
    groupVolumeScale[34] = 0.9f;
    groupVolumeScale[35] = full; groupVolumeScale[36] = full; groupVolumeScale[37] = full; groupVolumeScale[38] = full;
    groupVolumeScale[39] = full; groupVolumeScale[40] = 0.85f; groupVolumeScale[41] = full; groupVolumeScale[42] = full;
    groupVolumeScale[43] = 0.9f;
    groupVolumeScale[44] = full; groupVolumeScale[45] = full; groupVolumeScale[46] = full; groupVolumeScale[47] = full;
    groupVolumeScale[48] = full; groupVolumeScale[49] = full; groupVolumeScale[50] = full; groupVolumeScale[51] = full;
    groupVolumeScale[52] = full; groupVolumeScale[53] = full; groupVolumeScale[54] = full; groupVolumeScale[55] = full;
    groupVolumeScale[56] = full; groupVolumeScale[57] = full; groupVolumeScale[58] = full; groupVolumeScale[59] = full;
    groupVolumeScale[60] = full; groupVolumeScale[61] = full; groupVolumeScale[62] = full; groupVolumeScale[63] = full;
    groupVolumeScale[64] = full; groupVolumeScale[65] = full; groupVolumeScale[66] = full; groupVolumeScale[67] = full;
    groupVolumeScale[72] = 0.65f;
    groupVolumeScale[68] = full; groupVolumeScale[69] = full; groupVolumeScale[70] = full; groupVolumeScale[71] = full;
    groupVolumeScale[73] = full; groupVolumeScale[74] = full; groupVolumeScale[75] = full; groupVolumeScale[76] = full;
    groupVolumeScale[77] = full; groupVolumeScale[78] = full; groupVolumeScale[79] = full; groupVolumeScale[80] = full;
    groupVolumeScale[81] = full; groupVolumeScale[82] = full; groupVolumeScale[83] = full; groupVolumeScale[84] = full;
    groupVolumeScale[85] = full; groupVolumeScale[86] = full; groupVolumeScale[87] = full; groupVolumeScale[88] = full;
    groupVolumeScale[89] = full; groupVolumeScale[90] = full; groupVolumeScale[91] = full; groupVolumeScale[92] = full;
    groupVolumeScale[93] = full; groupVolumeScale[94] = full; groupVolumeScale[95] = full; groupVolumeScale[96] = full;
    groupVolumeScale[97] = full; groupVolumeScale[98] = full; groupVolumeScale[99] = full; groupVolumeScale[100] = full;
    groupVolumeScale[101] = full; groupVolumeScale[102] = full; groupVolumeScale[103] = full; groupVolumeScale[104] = full;
    groupVolumeScale[105] = full; groupVolumeScale[106] = full; groupVolumeScale[107] = full; groupVolumeScale[108] = full;
    groupVolumeScale[109] = full; groupVolumeScale[110] = full; groupVolumeScale[111] = full; groupVolumeScale[112] = full;
    groupVolumeScale[113] = full; groupVolumeScale[114] = full; groupVolumeScale[115] = full; groupVolumeScale[116] = full;
    groupVolumeScale[117] = full; groupVolumeScale[118] = full; groupVolumeScale[119] = full; groupVolumeScale[120] = full;
    groupVolumeScale[121] = full; groupVolumeScale[122] = full; groupVolumeScale[123] = full; groupVolumeScale[124] = full;
    groupVolumeScale[125] = full; groupVolumeScale[126] = full; groupVolumeScale[127] = full; groupVolumeScale[128] = full;
    groupVolumeScale[129] = full; groupVolumeScale[130] = full; groupVolumeScale[131] = full; groupVolumeScale[132] = full;
    groupVolumeScale[133] = full; groupVolumeScale[134] = full; groupVolumeScale[135] = full; groupVolumeScale[136] = full;
    groupVolumeScale[137] = full; groupVolumeScale[138] = full; groupVolumeScale[139] = full; groupVolumeScale[140] = full;
    groupVolumeScale[141] = full; groupVolumeScale[142] = full; groupVolumeScale[143] = full; groupVolumeScale[144] = full;
    groupVolumeScale[145] = full; groupVolumeScale[146] = full; groupVolumeScale[147] = full; groupVolumeScale[148] = full;
    groupVolumeScale[149] = full; groupVolumeScale[150] = full; groupVolumeScale[151] = full; groupVolumeScale[152] = full;
    groupVolumeScale[153] = full; groupVolumeScale[154] = full; groupVolumeScale[155] = full; groupVolumeScale[156] = full;
    groupVolumeScale[157] = full; groupVolumeScale[158] = full; groupVolumeScale[159] = full; groupVolumeScale[160] = full;
    groupVolumeScale[161] = full; groupVolumeScale[162] = full; groupVolumeScale[163] = full; groupVolumeScale[164] = full;
    groupVolumeScale[165] = full; groupVolumeScale[166] = full; groupVolumeScale[167] = full; groupVolumeScale[168] = full;
    groupVolumeScale[169] = full; groupVolumeScale[170] = full; groupVolumeScale[171] = full; groupVolumeScale[172] = full;
    groupVolumeScale[173] = full; groupVolumeScale[174] = full; groupVolumeScale[175] = full; groupVolumeScale[176] = full;
    groupVolumeScale[177] = full; groupVolumeScale[178] = full; groupVolumeScale[179] = full; groupVolumeScale[180] = full;
    groupVolumeScale[181] = full; groupVolumeScale[182] = full; groupVolumeScale[183] = full; groupVolumeScale[184] = full;
    groupVolumeScale[185] = full; groupVolumeScale[186] = full; groupVolumeScale[187] = full; groupVolumeScale[188] = full;
    groupVolumeScale[189] = full; groupVolumeScale[190] = full; groupVolumeScale[191] = full; groupVolumeScale[192] = full;
    groupVolumeScale[193] = full; groupVolumeScale[194] = full; groupVolumeScale[195] = full; groupVolumeScale[196] = full;
    groupVolumeScale[197] = full; groupVolumeScale[198] = full; groupVolumeScale[199] = full; groupVolumeScale[200] = full;
    groupVolumeScale[201] = full; groupVolumeScale[202] = full; groupVolumeScale[203] = full; groupVolumeScale[204] = full;
    groupVolumeScale[205] = full; groupVolumeScale[206] = full; groupVolumeScale[207] = full; groupVolumeScale[208] = full;
    groupVolumeScale[209] = full; groupVolumeScale[210] = full; groupVolumeScale[211] = full; groupVolumeScale[212] = full;
    groupVolumeScale[213] = full; groupVolumeScale[214] = full; groupVolumeScale[215] = full; groupVolumeScale[216] = full;
    groupVolumeScale[217] = full; groupVolumeScale[218] = full; groupVolumeScale[219] = full; groupVolumeScale[220] = full;
    groupVolumeScale[221] = full; groupVolumeScale[222] = full; groupVolumeScale[223] = full; groupVolumeScale[224] = full;
    groupVolumeScale[225] = full; groupVolumeScale[226] = full; groupVolumeScale[227] = full; groupVolumeScale[228] = full;
    groupVolumeScale[229] = full; groupVolumeScale[230] = full; groupVolumeScale[231] = full; groupVolumeScale[232] = full;
    groupVolumeScale[233] = full; groupVolumeScale[234] = full; groupVolumeScale[235] = full; groupVolumeScale[236] = full;
    groupVolumeScale[237] = full; groupVolumeScale[238] = full; groupVolumeScale[239] = full; groupVolumeScale[240] = full;
    groupVolumeScale[241] = full; groupVolumeScale[242] = full; groupVolumeScale[243] = full; groupVolumeScale[244] = full;
    groupVolumeScale[245] = full; groupVolumeScale[246] = full; groupVolumeScale[247] = full; groupVolumeScale[248] = full;
    groupVolumeScale[249] = full; groupVolumeScale[250] = full; groupVolumeScale[251] = full; groupVolumeScale[252] = full;
    groupVolumeScale[253] = full; groupVolumeScale[254] = full; groupVolumeScale[255] = full; groupVolumeScale[256] = full;
    groupVolumeScale[257] = full; groupVolumeScale[258] = full; groupVolumeScale[259] = full; groupVolumeScale[260] = full;
    groupVolumeScale[261] = full; groupVolumeScale[262] = full; groupVolumeScale[263] = full; groupVolumeScale[264] = full;
    groupVolumeScale[265] = full; groupVolumeScale[266] = full; groupVolumeScale[267] = full; groupVolumeScale[268] = full;
    groupVolumeScale[269] = full; groupVolumeScale[270] = full; groupVolumeScale[271] = full;
    groupVolumeScale[272] = full; groupVolumeScale[273] = full; groupVolumeScale[274] = full; groupVolumeScale[275] = full;
    groupVolumeScale[276] = full; groupVolumeScale[277] = full; groupVolumeScale[278] = full; groupVolumeScale[279] = full;
    groupVolumeScale[280] = full; groupVolumeScale[281] = full; groupVolumeScale[282] = full; groupVolumeScale[283] = full;
    groupVolumeScale[284] = full; groupVolumeScale[285] = full; groupVolumeScale[286] = full; groupVolumeScale[287] = full;
    groupVolumeScale[288] = full; groupVolumeScale[289] = full; groupVolumeScale[290] = full; groupVolumeScale[291] = full;
    groupVolumeScale[292] = full; groupVolumeScale[293] = full; groupVolumeScale[294] = full; groupVolumeScale[295] = full;
    groupVolumeScale[296] = full; groupVolumeScale[297] = full; groupVolumeScale[298] = full;
    groupVolumeScale[299] = full;
}
#endif

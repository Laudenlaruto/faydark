// evaluateAnimation (unit main/AnimationState): works out the pose of an animation state.
#ifdef NONMATCHING
#include "animmotion.h"
#include "light.h"          // Packet

// The pose of a state, as it goes to the VU: a tag, then three rows of four shorts per bone.
struct PoseResult {
    int pad00;                  // 0x000
    unsigned unpack;            // 0x004: the VIF code
    short bones;                // 0x008
    short pad0A[3];
    short rows[64][3][4];       // 0x010
    AnimationState *owner;      // 0x610
    PoseResult *prev;           // 0x614: list of poses, most recently used first
    PoseResult *next;           // 0x618
    int lastUsed;               // 0x61C: drawFrameNm
};

// How a bone stands within its parent.
struct BonePlace {
    Quat rot;                   // 0x00
    Point3 pos;                 // 0x10
    int pad1C;
    BonePlace() {}
};

extern PoseResult *arList;
extern PoseResult *arListBack;
extern PoseResult emergencyResult;
extern int drawFrameNm;
extern unsigned long long *glistp;
void quatNormalize(Quat *q);
int extractRotation(Quat *q);

// The minimum and maximum as the EE computes them.
static inline float minF(float a, float b)
{
    float r;
    asm("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline float maxF(float a, float b)
{
    float r;
    asm("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline Quat operator-(const Quat &a) { return Quat(-a.w, -a.x, -a.y, -a.z); }
static inline float lengthSq(float w, float x, float y, float z) { return w * w + x * x + y * y + z * z; }

// Takes the pose out of the list and puts it back in front.
static inline void moveToFront(PoseResult *r)
{
    if (r->next) {
        if (r->prev)
            r->prev->next = r->next;
        else
            arListBack = r->next;
        r->next->prev = r->prev;
        r->prev = arList;
        arList->next = r;
        arList = r;
        r->next = 0;
    }
}

// Draft, complete: 615 instructions for 619, more than half in the same place, most of the rest differ in registers only (retail has the state in s5, the
// slot number in s4, the bone in s6). Retail's VU0 part is inline assembly: vcallms 0x10 at 0x162610, and in the loop from 0x162640 lqc2, pextlh, psraw, qmtc2, ctc2,
// vcallms 0x20, qmfc2.i and ppach.
// Works out the pose of `a`: the topmost slot that covers all bones gives the start, the slots above it are blended in by their weights, and the
// VU turns the places of the bones into the matrices of the model. With `all` nothing happens (current = 0) when every pose was used in the last
// three frames; else the emergency pose is taken.
void evaluateAnimation(AnimationState *a, bool all)
{
    PoseResult *r = arListBack;
    while (r != arList && r->lastUsed >= drawFrameNm - 3)
        r = r->next;
    if (r == arList) {
        if (all) {
            a->current = 0;
            return;
        }
        a->current = (int *)&emergencyResult;
    } else
        a->current = (int *)r;
    unsigned long missing = -1;
    int i;
    for (i = a->count - 1; i >= 0; i--) {
        if (minF(a->slots[i].weightIn, a->slots[i].weightOut) >= 1.0f && a->slots[i].position >= 0.0f) {
            missing &= ((AnimationHeader *)a->slots[i].anim)->mask;
            if (!missing)
                break;
        }
    }
    if (i < 0) {
        a->current = 0;
        return;
    }
    if (((PoseResult *)a->current)->owner)
        ((PoseResult *)a->current)->owner->current = 0;
    ((PoseResult *)a->current)->owner = a;
    moveToFront((PoseResult *)a->current);
    animComponent *slot = &a->slots[i];
    char store[65 * 32];
    BonePlace *places = (BonePlace *)store;
    int bones = ((AnimationHeader *)slot->anim)->numBones;
    updateAnimation(slot);
    AnimFrame *frame = slot->frame;
    float time = slot->position;
    int b;
    for (b = 0; b < bones; b++) {
        places[b].rot = frame->bones[b].rot + frame->bones[b].spin * (time - frame->bones[b].rotTime);
        if (b == 0 && (slot->flags & 0x4000))
            extractRotation(&places[b].rot);
        float d = time - frame->bones[b].time;
        if (b != 0 || !(slot->flags & 0x800)) {
            places[b].pos.x = frame->bones[b].pos.x + frame->bones[b].vel.x * d;
            places[b].pos.y = frame->bones[b].pos.y + frame->bones[b].vel.y * d;
        } else {
            places[b].pos.x = 0.0f;
            places[b].pos.y = 0.0f;
        }
        places[b].pos.z = frame->bones[b].pos.z + frame->bones[b].vel.z * d;
    }
    for (i++; i < a->count; i++) {
        slot = &a->slots[i];
        time = slot->position;
        if (time < 0.0f)
            continue;
        float weight = minF(slot->weightIn, slot->weightOut);
        weight = minF(maxF(weight, 0.0f), 1.0f);
        if (slot->flags & 0x100)
            weight = evalHermite(weight, 0.0f, 1.0f, 0.0f, 0.0f);
        if (weight < 0.001f)
            continue;
        updateAnimation(slot);
        frame = slot->frame;
        for (b = 0; b < bones; b++) {
            if ((int)(((long)((AnimationHeader *)slot->anim)->mask >> b) & 1))
                continue;
            Quat rot;
            rot = frame->bones[b].rot + frame->bones[b].spin * (time - frame->bones[b].rotTime);
            if (b == 0 && (slot->flags & 0x4000))
                extractRotation(&rot);
            Quat was = places[b].rot;
            float apart = lengthSq(was.w - rot.w, was.x - rot.x, was.y - rot.y, was.z - rot.z);
            float together = lengthSq(was.w + rot.w, was.x + rot.x, was.y + rot.y, was.z + rot.z);
            if (together < apart) {
                rot.x = -rot.x;
                rot.y = -rot.y;
                rot.z = -rot.z;
                rot.w = -rot.w;
            }
            while (rot.w - was.w > 3.1415925f)
                rot.w -= 6.283185f;
            while (was.w - rot.w < -3.1415925f)
                rot.w += 6.283185f;
            float keep = 1.0f - weight;
            places[b].rot.w = was.w * keep + rot.w * weight;
            places[b].rot.x = was.x * keep + rot.x * weight;
            places[b].rot.y = was.y * keep + rot.y * weight;
            places[b].rot.z = was.z * keep + rot.z * weight;
            float d = time - frame->bones[b].time;
            if (b != 0 || !(slot->flags & 0x800)) {
                places[b].pos.x = places[b].pos.x * keep + (frame->bones[b].pos.x + frame->bones[b].vel.x * d) * weight;
                places[b].pos.y = places[b].pos.y * keep + (frame->bones[b].pos.y + frame->bones[b].vel.y * d) * weight;
            } else {
                places[b].pos.x *= keep;
                places[b].pos.y *= keep;
            }
            places[b].pos.z = places[b].pos.z * (1.0f - weight) + (frame->bones[b].pos.z + frame->bones[b].vel.z * d) * weight;
        }
    }
    AnimationHeader *h = (AnimationHeader *)slot->anim;
    PoseResult *pose = (PoseResult *)a->current;
    long *offsets = (long *)h->f0C;
    signed char *parents = (signed char *)h->f10;
    Packet pk;
    pk.cur = (unsigned *)glistp;
    pose->unpack = 0x60000000 | 0x1000000 | ((bones * 3 + 1) << 16) | 0xC008000;
    pose->bones = bones;
    asm volatile("vcallms 0x10");
    quatNormalize(&places[0].rot);
    int n;
    for (n = 0; n < bones; n++) {
        long offset = offsets[n];
        int parent = parents[n] * 3;
        asm volatile("lqc2 $vf5,0(%0)
	pextlh %1,%1,$0
	lqc2 $vf12,16(%0)
	psraw %1,%1,10
	qmtc2 %1,$vf10
	ctc2 %2,$vi1
	vcallms 0x20" : : "r" (&places[n]), "r" (offset), "r" (parent));
        Quat *q = &places[n + 1].rot;
        float s = 1.0f / sqrtf(q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z);
        q->z *= s;
        q->w *= s;
        q->x *= s;
        q->y *= s;
        long row;
        asm volatile("qmfc2.i %0,$vf25
	ppach %0,$0,%0" : "=r" (row));
        ((long *)pose->rows[n])[0] = row;
        asm volatile("qmfc2.i %0,$vf26
	ppach %0,$0,%0" : "=r" (row));
        ((long *)pose->rows[n])[1] = row;
        asm volatile("qmfc2.i %0,$vf27
	ppach %0,$0,%0" : "=r" (row));
        ((long *)pose->rows[n])[2] = row;
    }
    if (n < 64) {
        for (int k = 0; k < 12; k++)
            pose->rows[n][0][k] = 0;
    }
}
#endif

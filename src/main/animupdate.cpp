// updateAnimation (unit main/AnimationState): decodes an animation's motion up to the slot's position.
#include "animmotion.h"

extern AnimFrame *fsList;           // the most recently taken frame state
extern AnimFrame *fsListBack;       // the least recently taken one

// The motion of an animation is a stream of bits, in 16-bit words with the first bit on top. The next `n` bits (at most 17), unsigned or signed.
static inline unsigned peek(unsigned short *base, int pos)
{
    int i = pos >> 4;
    return ((base[i] << 16) | base[i + 1]) << (pos & 15);
}
static inline unsigned getBits(unsigned short *base, int &pos, int n)
{
    unsigned bits = peek(base, pos) >> (32 - n);
    pos += n;
    return bits;
}
static inline int getSigned(unsigned short *base, int &pos, int n)
{
    int bits = (int)peek(base, pos) >> (32 - n);
    pos += n;
    return bits;
}

static inline void skipBits(int &pos, int n) { pos += n; }

// Puts a frame state in front of the list as the most recently used one.
static inline void useFrame(AnimFrame *f)
{
    if (f->next) {
        if (f->prev)
            f->prev->next = f->next;
        else
            fsListBack = f->next;
        f->next->prev = f->prev;
        f->prev = fsList;
        fsList->next = f;
        fsList = f;
        f->next = 0;
    }
}

#ifdef NONMATCHING
// 548/562 (560 instructions of 562): retail keeps a copy of the slot's new time for the position branch (0x161a3c: move s0,s5; used at 0x161a84 and
// 0x161ba8), which also swaps the registers of the two bit fields before it, and the products of the first loop come in another order (0x161858).
// Decodes the motion up to the slot's position: from the start when the frame state is behind it (the first frame of every bone, the turn of the whole
// animation), then one change after the other: a step in time, a bit that tells whether a bone's position or its rotation changes, and the bone.
void updateAnimation(animComponent *c)
{
    AnimFrame *f = c->frame;
    if (!f) {
        f = getFreeFrameState();
        f->owner = c;
        c->frame = f;
    }
    useFrame(c->frame);
    f = c->frame;
    int target = (int)c->f18;
    int count = ((AnimationHeader *)c->anim)->pad00;
    if (target < f->time) {
        f->time = 0;
        unsigned short *stream = (unsigned short *)((AnimationHeader *)c->anim)->f08;
        int bit = 0;
        for (int i = 0; i < count; i++) {
            f->bones[i].rotTime = 0;
            f->bones[i].time = 0;
            int n = getBits(stream, bit, 4);
            if (!(c->flags & 0x800) || i != 0) {
                f->bones[i].pos.x = getSigned(stream, bit, n + 1) * (1.0f / 64.0f);
                f->bones[i].pos.y = getSigned(stream, bit, n + 1) * (1.0f / 64.0f);
            } else {
                skipBits(bit, n + 1);
                skipBits(bit, n + 1);
            }
            f->bones[i].pos.z = getSigned(stream, bit, n + 1) * (1.0f / 64.0f);
            int m = getBits(stream, bit, 4);
            f->bones[i].rot.w = getSigned(stream, bit, m + 1) * (1.0f / 4096.0f);
            f->bones[i].rot.x = getSigned(stream, bit, m + 1) * (1.0f / 4096.0f);
            f->bones[i].rot.y = getSigned(stream, bit, m + 1) * (1.0f / 4096.0f);
            f->bones[i].rot.z = getSigned(stream, bit, m + 1) * (1.0f / 4096.0f);
            f->bones[i].vel.x = f->bones[i].vel.y = f->bones[i].vel.z = 0.0f;
            f->bones[i].spin.w = f->bones[i].spin.x = f->bones[i].spin.y = f->bones[i].spin.z = 0.0f;
        }
        f->bit = bit;
        f->stream = stream;
        f->yaw = yawOf(&f->bones[0].rot);
    }
    while (1) {
        unsigned short *stream = f->stream;
        int bit = f->bit;
        int next = f->time + getBits(stream, bit, 8);
        if (next > target)
            break;
        f->time = next;
        int moves = getBits(stream, bit, 1);
        int bone = getBits(stream, bit, 6);
        if (moves) {
            f->bones[bone].pos += f->bones[bone].vel * (f->time - f->bones[bone].time);
            int n = getBits(stream, bit, 4) + 1;
            f->bones[bone].vel.x = getSigned(stream, bit, n) * (1.0f / 256.0f);
            f->bones[bone].vel.y = getSigned(stream, bit, n) * (1.0f / 256.0f);
            f->bones[bone].vel.z = getSigned(stream, bit, n) * (1.0f / 256.0f);
            f->bones[bone].time = f->time;
        } else {
            f->bones[bone].rot += f->bones[bone].spin * (next - f->bones[bone].rotTime);
            int n = getBits(stream, bit, 4) + 1;
            f->bones[bone].spin.w = getSigned(stream, bit, n) * (1.0f / 131072.0f);
            f->bones[bone].spin.x = getSigned(stream, bit, n) * (1.0f / 131072.0f);
            f->bones[bone].spin.y = getSigned(stream, bit, n) * (1.0f / 131072.0f);
            f->bones[bone].spin.z = getSigned(stream, bit, n) * (1.0f / 131072.0f);
            f->bones[bone].rotTime = next;
        }
        f->bit = bit;
    }
}
#endif

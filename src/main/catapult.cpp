// Catapult (main/Catapult).
#include "creature.h"

extern char D_00477798[];       // "catapult.lmp"
extern char D_004777D8[];       // "catapult.anm"

class Catapult : public GameObject {
public:
    char pad4C[0x5C - 0x4C];
    AnimationState anim;        // 0x5C
    int msg_save(char *buf);
    int msg_load(char *buf);
    void msg_trigger(int id);
};

// One byte: whether the animation is playing.
int Catapult::msg_save(char *buf)
{
    char *p = buf;
    *buf = anim.count > 0;
    buf++;
    return buf - p;
}

// Starts the animation again when it was playing.
int Catapult::msg_load(char *buf)
{
    char *p = buf;
    buf++;
    if (buf[-1]) {
        animInitState(&anim);
        animAdd(&anim, (AnimationHeader *)lumpFindResource(D_00477798, D_004777D8), 1);
    }
    return buf - p;
}

// Restarts the animation.
void Catapult::msg_trigger(int id)
{
    animInitState(&anim);
    animAdd(&anim, (AnimationHeader *)lumpFindResource(D_00477798, D_004777D8), 1);
}

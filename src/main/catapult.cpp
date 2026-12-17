// Catapult (main/Catapult).
#include "creature.h"

extern char D_00477798[];       // "catapult.lmp"
extern char D_004777D8[];       // "catapult.anm"

#ifdef NONMATCHING
struct CatapultFields {
    char pad4C[0x58 - 0x4C];
    GameObject *shot;           // 0x58: deleted with the catapult in a cutscene
};

// The animation player is a base class (its destructor is called with 0, a member's with 2).
class Catapult : public GameObject, public CatapultFields, public AnimationState {
public:
    char padAnimEnd[0xF8 - 0x5C - sizeof(AnimationState)];
    ListHead targets;           // 0xF8: nodes whose objects are deleted with it
    ~Catapult();
    AnimationState *animState() { return this; }
    int msg_save(char *buf);
    int msg_load(char *buf);
    void msg_trigger(int id);
};

extern signed char cutMode;

// NONMATCHING (matches under match.py, instruction for instruction): the animation state has to be a base class (retail
// calls its destructor with 0, a member's gets 2), which makes this the key function of Catapult and puts its vtable
// into the object; tools/place_data.py then trips over a relocation against a COMMON symbol and the build stops.
Catapult::~Catapult()
{
    for (ListNode *n = targets.first; n != 0;) {
        ListNode *next = n->next;
        if (n->object) {
            delete (GameObject *)n->object;
            n->object = 0;
        }
        n = next;
    }
    if (shot != 0 && cutMode != 0)
        delete shot;
}
#else
class Catapult : public GameObject {
public:
    char pad4C[0x5C - 0x4C];
    AnimationState anim;        // 0x5C
    AnimationState *animState() { return &anim; }
    int msg_save(char *buf);
    int msg_load(char *buf);
    void msg_trigger(int id);
};
#endif

// One byte: whether the animation is playing.
int Catapult::msg_save(char *buf)
{
    char *p = buf;
    *buf = animState()->count > 0;
    buf++;
    return buf - p;
}

// Starts the animation again when it was playing.
int Catapult::msg_load(char *buf)
{
    char *p = buf;
    buf++;
    if (buf[-1]) {
        animInitState(animState());
        animAdd(animState(), (AnimationHeader *)lumpFindResource(D_00477798, D_004777D8), 1);
    }
    return buf - p;
}

// Restarts the animation.
void Catapult::msg_trigger(int id)
{
    animInitState(animState());
    animAdd(animState(), (AnimationHeader *)lumpFindResource(D_00477798, D_004777D8), 1);
}

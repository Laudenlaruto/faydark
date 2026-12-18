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
    void msg_draw();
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

#ifdef NONMATCHING
// NONMATCHING: 57/148 aligned, size 0x21c vs 0x258: retail goes through memory for the view axis and the camera offset
// (store, reload, normalise in place, dot product read back) and spills one more value around the shadow draw; the
// order and scheduling of those loads and stores does not follow from the source shape tried here.
#include "world.h"
float sqrtf(float x);
void modelResetOptionalParams(void);
void modelSetShadowScale(float f);
void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);

// Draws the catapult, with a shadow when the camera is looking along it (skipped when its top half-word is set).
void Catapult::msg_draw()
{
    if (*(int *)((char *)this + 0x54) & 0xFFFF0000)
        return;
    Point3 *p = &pos;
    Point3 d;
    d.x = p->x - worldCameraPos.x;
    d.y = p->y - worldCameraPos.y;
    d.z = p->z - worldCameraPos.z;
    Point3 f;
    f.x = worldViewMatrix.m[2];
    f.y = worldViewMatrix.m[6];
    f.z = worldViewMatrix.m[10];
    float inv = 1.0f / sqrtf(f.x * f.x + f.y * f.y + f.z * f.z);
    f.x *= inv;
    f.y *= inv;
    f.z *= inv;
    modelSetShadowScale(2.917963982f);
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading + 0x4000);
    _drawRecord *rec = 0;
    if (d.x * f.x + d.y * f.y + d.z * f.z < -244.0f)
        rec = modelDrawShadow((_modelHeader *)resources[1].anim, 1, &mat, animState(), 0);
    if (*((char *)this + 0x55))
        modelDraw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0, pos, &mat, animState(), -1, rec, 0);
    else
        modelDraw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0, pos, &mat, 0, -1, rec, 0);
    modelResetOptionalParams();
}
#endif

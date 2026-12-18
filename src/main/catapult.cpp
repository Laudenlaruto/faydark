// Catapult (main/Catapult).
#include "creature.h"

extern char D_00477798[];       // "catapult.lmp"
extern char D_004777D8[];       // "catapult.anm"

#ifdef NONMATCHING
class FireBomblet;
struct CatapultFields {
    signed char active;         // 0x4C: objectActiveProcessing result
    char pad4D;
    signed char loaded;         // 0x4E: a bomblet is held
    char pad4F;
    char *script;               // 0x50: script started when firing
    signed char fired;          // 0x54
    signed char animating;      // 0x55
    signed char hidden;         // 0x56: "hide" tag, no blockers around it
    signed char disabled;       // 0x57
    GameObject *shot;           // 0x58: deleted with the catapult in a cutscene
};

// The animation player is a base class (its destructor is called with 0, a member's with 2).
class Catapult : public GameObject, public CatapultFields, public AnimationState4 {
public:
    Catapult(Point3 pos, short heading, char **tags);
    Point3 attach;             // 0xE4: where the bomblet is held
    float speed;                // 0xF0: launch speed
    int delay;                  // 0xF4: frames before it acts
    ListHead targets;           // 0xF8: nodes whose objects are deleted with it
    ~Catapult();
    void msg_run();
    void msg_hurt(float damage, GameObject *from, int kind);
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
#include "prop.h"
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

#include "gameobject.h"
#include "vec.h"
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float scale);

// NONMATCHING: 148/155 aligned, same size; only the scheduling of the launch velocity (retail loads the 0.5 constant
// before the speed and multiplies z first) differs.
// Fires a held bomblet once the animation reaches the release point, and keeps it in the arm until then.
void Catapult::msg_run()
{
    if (disabled)
        return;
    active = objectActiveProcessing(this, active, 0x640);
    if (!active)
        return;
    if (delay) {
        delay--;
        return;
    }
    float t = slots[0].f18;
    if (!fired && !loaded) {
        if (t < 2.100179911f) {
            fired = 1;
            if (script && !scriptStart(script)) {
                animating = 0;
            } else {
                Point3 vel;
                vel.x = icos(heading);
                vel.y = isin(heading);
                vel.z = speed * 0.5f;
                vel.x *= speed;
                vel.y *= speed;
                FireBomblet *b = new (blockAlloc(sizeof(FireBomblet)))
                    FireBomblet(pos, heading - 0x8000, 0, pos + Point3(0.0f, 0.0f, 100.0f), &vel, 1);
                shot = b;
                if (b)
                    b->setHold(1);
                animating = 1;
                loaded = 1;
            }
        }
    } else if (t > 158.5796814f) {
        if (loaded) {
            if (shot)
                ((FireBomblet *)shot)->setHold(0);
            shot = 0;
            loaded = 0;
        }
        fired = 0;
    }
    if (count)
        animAdvanceAnimation(animState(), &pos, 0, 0);
    if (shot)
        modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, heading, animState(), 0, &((FireBomblet *)shot)->pos,
                                  &attach, 1.0f);
}

extern char D_004777E8[];       // "reduceCarnage"
extern char D_004777F8[];       // "catapult_broken.vif"
extern char D_00477810[];       // "catapult_broken.tex"
extern char D_00477828[];       // "deathScript"
void objectAddToRunList(GameObject *o);

struct CatapultBroken {
    char pad00[0x12];
    signed char pieces;         // 0x12
};

// NONMATCHING: 108/162 aligned, size 0x280 vs 0x290: retail keeps the high half of the tex string address in a saved
// register across the piece loop (and spills `from`), mine reloads it inside the loop.
// Destroyed: scatters its pieces as props (some burning), lets the held bomblet fly at the attacker, runs its death script.
void Catapult::msg_hurt(float damage, GameObject *from, int kind)
{
    if (disabled)
        return;
    disabled = 1;
    if (!active)
        objectAddToRunList(this);
    int reduce = 0;
    if (findTagString(D_004777E8, 0))
        reduce = findTagInt(D_004777E8, 0) != 0;
    CatapultBroken *broken = (CatapultBroken *)lumpFindResource(D_00477798, D_004777F8);
    for (int i = 0; i < broken->pieces; i++) {
        if (!reduce || (unsigned short)(eRand() & 1)) {
            PhProp *prop = new (blockAlloc(sizeof(PhProp)))
                PhProp(pos, D_00477798, D_004777F8, D_00477810, 1 << i, 0x216, 0, 1.0f);
            if (prop && !(eRand() & 7))
                prop->setOnFire(1);
        }
    }
    if (loaded && shot && !cutMode) {
        FireBomblet *b = (FireBomblet *)shot;
        b->setHold(0);
        b->detach();
        Point3 *v = &((FireBomblet *)shot)->f4C;
        shot = 0;
        v->x = pos.x - from->pos.x;
        v->y = pos.y - from->pos.y;
        v->z = pos.z - from->pos.z;
        float r = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
        v->x *= r;
        v->y *= r;
        v->z *= r;
        v->x *= 4.0f;
        v->y *= 4.0f;
        v->z *= 4.0f;
        loaded = 0;
    }
    char *death = findTagString(D_00477828, 0);
    if (death)
        scriptStart(death);
    objectAddToDeleteList(this);
}

extern GameObject::resourceMap catapultResourceMap[];
extern char D_004777C8[];       // "launchvel"
extern char D_004860E0[];       // "stagger"
extern char D_004860E8[];       // "script"
extern char D_004860F0[];       // "hide"
extern char D_004860F8[];       // "cutHold"
#include "list.h"

// NONMATCHING: 226/236 aligned, same size 0x3b0; only the scheduling of a few stores after the tag lookups differs.
// Sets up the animation, the launch speed, and a ring of blockers around the catapult unless hidden.
Catapult::Catapult(Point3 pos, short heading, char **tags) : GameObject(pos, catapultResourceMap, tags)
{
    ListHead *list = &targets;
    list->first = 0;
    c28 = 0x48;
    this->heading = heading;
    radius = 0;
    flags = 0;
    shot = 0;
    animating = 0;
    fired = 0;
    loaded = 0;
    if (findTagString(D_004777C8, 0))
        speed = findTagInt(D_004777C8, 0) * 0.01666666567f;
    else
        speed = 5.516665936f;
    if (findTagString(D_004860E0, 0))
        delay = findTagInt(D_004860E0, 0) * 60;
    else
        delay = 0;
    script = findTagString(D_004860E8, 0);
    if (findTagString(D_004860F0, 0))
        hidden = findTagInt(D_004860F0, 0);
    else
        hidden = 0;
    objectAddToRunList(this);
    animInitState(animState());
    disabled = 0;
    if (findTagInt(D_004860F8, 0))
        delay = 0;
    else
        animAdd(animState(), (AnimationHeader *)lumpFindResource(D_00477798, D_004777D8), 1);
    if (!hidden) {
        Point3 fwd(icos(this->heading), isin(this->heading), 0.0f);
        Point3 side(icos(this->heading + 0x4000), isin(this->heading + 0x4000), 0.0f);
        for (int i = -3; i < 5; i++) {
            for (int j = -1; j < 2; j++) {
                if ((unsigned)(i + 2) >= 6 || j != 0) {
                    Blocker *b = new (blockAlloc(sizeof(Blocker))) Blocker(this->pos, this->heading, 0);
                    if (b) {
                        float a = i * 22.5f;
                        float c = j * 22.5f;
                        b->flags |= 0x4000;
                        b->pos.x += fwd.x * a + side.x * c;
                        b->pos.y += fwd.y * a + side.y * c;
                        if (i < 0)
                            b->radius = 30.0f + 8.0f;
                        else
                            b->radius = 30.0f;
                        listOnewayLink(list,(ListHead *)b, b);
                    }
                }
            }
        }
    }
}
#endif

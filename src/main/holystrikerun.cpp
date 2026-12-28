// HolyStrike::msg_run (unit main/SkillHolyStrike), on its own: the HolyStrike object as holystrikector.cpp has it.
#include "gameobject.h"
#include "creature.h"
#include "insphere.h"
#include "list.h"
#include "vec.h"

float icos(int a);
float isin(int a);
void P_ExtendTrail(int id, Point3 p);
extern int frameNm;
extern char D_00486460[];       // "fx.lmp"
extern char D_004790E8[];       // the sound of the end
extern ParticleDef holystrikeParticle1, holystrikeParticle2, holystrikeParticle3;

class HolyStrikeSkill {
public:
    char pad00[0x60];
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual int getRankValue(int index, int rank);      // vtable slot 0x58
};

class HolyStrike : public Projectile {
public:
    ListHead f54;               // 0x54: the owner's link
    ListHead targets;           // 0x58: the creatures it may hit, the best first
    short rank;                 // 0x5C
    int stop;                   // 0x60: frame it expires
    int hitFrom;                // 0x64: frame it starts to turn to its target
    HolyStrikeSkill *skill;     // 0x68
    Point3 dir;                 // 0x6C: how it flies, 450 units a second
    int hit;                    // 0x78: it has hurt something
    int trail;                  // 0x7C
    void msg_run();
};

// *r = *a + *b.
inline void vecAdd(Point3 *r, const Point3 *a, const Point3 *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; }

// Flies on in a shower of sparks and turns to its target as fast as the skill's rank lets it. Ends in a flash when it hits the
// ground, has hurt something and flies into something else, or when its time is over.
void HolyStrike::msg_run()
{
    Point3 vel, at;
    for (int i = 0; i < 5; i++) {
        inSphere(this, &at);
        at *= 7.499983f;
        at += pos;
        inSphere(this, &vel);
        vel *= 16.0f;
        P_AddParticle(&holystrikeParticle1, &at, &vel, 0.0f);
    }
    for (int i = 0; i < 10; i++) {
        inSphere(this, &at);
        at *= 9.999841f;
        at += pos;
        inSphere(this, &vel);
        vel *= 12.499759f;
        P_AddParticle(&holystrikeParticle2, &at, &vel, 0.0f);
    }
    for (int i = 0; i < 9; i++) {
        inSphere(this, &at);
        at *= 9.999949f;
        at += pos;
        inSphere(this, &vel);
        vel *= 19.999907f;
        P_AddParticle(&holystrikeParticle3, &at, &vel, 0.0f);
    }

    Point3 beside;
    Point3 side(dir.y, -dir.x, 0.0f);
    Point3 up(0.0f, 0.0f, 1.0f);
    side *= 1.0f / sqrtf(dot(side, side));
    vecAdd(&beside, &side, &up);
    beside += pos;
    P_ExtendTrail(trail, pos);

    if (targets.first && hitFrom < frameNm) {
        int most = skill->getRankValue(2, rank) * 0xB6;
        GameObject *target = (GameObject *)targets.first->object;
        int turn = iatan2(target->pos.y - pos.y, target->pos.x - pos.x) - heading;
        if ((turn < 0 ? -turn : turn) < most)
            heading += turn;
        else if (turn > 0)
            heading += most;
        else
            heading -= most;
        dir.x = icos(heading) * 450.0f;
        dir.y = isin(heading) * 450.0f;
        dir.z = 0.0f;
    }
    int bumped = move(dir);
    if ((bumped & 2) && hit)
        stop = 0;
    if (bumped & 1)
        stop = 0;
    if (frameNm < stop)
        return;

    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486460, D_004790E8), this, 1.0f);
    new (blockAlloc(0xBC)) LightEffect(pos, 255.0f, 200.0f, 135.0f, -32.0f, 0.0f, 0.0f, 0.0f, 0.0f, 240.0f, 120.0f, 0.5f, 1.0f);
    for (int i = 0; i < 25; i++) {
        inSphere(this, &at);
        at *= 7.499983f;
        at += pos;
        inSphere(this, &vel);
        vel *= 96.0f;
        P_AddParticle(&holystrikeParticle1, &at, &vel, 0.0f);
        inSphere(this, &at);
        at *= 9.999841f;
        at += pos;
        inSphere(this, &vel);
        vel *= 74.998551f;
        P_AddParticle(&holystrikeParticle2, &at, &vel, 0.0f);
        inSphere(this, &at);
        at *= 9.999949f;
        at += pos;
        inSphere(this, &vel);
        vel *= 119.99944f;
        P_AddParticle(&holystrikeParticle3, &at, &vel, 0.0f);
    }
    delete this;
}

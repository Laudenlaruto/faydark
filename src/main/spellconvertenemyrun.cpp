// SpellConvertEnemy::run (unit main/SkillConvertEnemy), on its own: the constructor's file declares the creatures by hand.
#include "gameobject.h"
#include "creature.h"
#include "particle.h"
#include "vec.h"

void *blockAlloc(int size);
float icos(int a);
float isin(int a);
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void P_SetParticleSystemMatrix(int id, Matrix34 *m);
void P_OpenParticleSystem(int id);
void P_CloseParticleSystem(int id);
unsigned short *textGetString(char *name);
extern ParticleDef convertP asm("convertP_008D6B90");    // static in the unit
extern char D_004861C8[];       // "immune"
extern char D_004861D0[];       // "resist"

// The skill, as far as run reads it: the vptr sits at 0x60.
struct ConvertSkill {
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

class SpellConvertEnemy : public Spell {
public:
    ListHead victims;           // 0x18
    int startFrame;             // 0x1C
    int particles[20];          // 0x20: a particle system for each of them
    unsigned short angle;       // 0x70
    float time;                 // 0x74: how long it lasts already
    virtual ~SpellConvertEnemy();
    virtual void run(Point3 p, short heading);
};

// To the nearest int.
#define ROUND(x) ((x) >= 0.0f ? (int)((x) + 0.5f) : (int)((x) - 0.5f))

#ifdef NONMATCHING
// NONMATCHING: 295 of 298 instructions, same size: where the chance is halved and rounded, retail tests with bc1f and has the `+ 0.5f` arm first,
// ours tests with bc1t and has the arms the other way round.
// Four seconds long particles turn around the victims, then each of them is charmed or not; big ones resist better, and undead are immune.
void SpellConvertEnemy::run(Point3 p, short heading)
{
    int decide;
    int chance = 0;
    Point3 at, vel, dir;
    float frames = ((ConvertSkill *)skill)->getRankValue(1, rank) * 60;
    time += 0.12189825f;
    angle += 0x172D;
    dir.x = icos((short)angle);
    dir.y = isin((short)angle);
    dir.z = 0.0f;
    dir *= 0.5f;
    decide = time > 4.0f;
    if (decide)
        chance = ((ConvertSkill *)skill)->getRankValue(2, rank);
    int i = 0;
    for (ListNode *n = victims.first; n; n = n->next) {
        Creature *c = (Creature *)n->object;
        if (!c)
            continue;
        if (decide) {
            if (*(char *)&c->fAC == 0x10) {
                new (blockAlloc(0x98)) FlyingText(c->pos, 0, 0, 0, 0, 0, textGetString(D_004861C8));
                continue;
            }
            int odds, big;
            if (c->radius > 20.0f) {
                big = 1;
                odds = ROUND(chance * 0.5f);
            } else {
                big = 0;
                odds = chance;
            }
            if ((int)((unsigned)syncRand() % 100 + 1) < odds) {
                *(float *)c->flash.pad14 = frames * 0.016666666f;       // the charm in seconds
                c->flags64 |= 0x400000;
                c->charm((int)frames);
            } else if (big) {
                new (blockAlloc(0x98)) FlyingText(c->pos, 0, 0, 0, 0, 0, textGetString(D_004861D0));
            }
        } else {
            Matrix34 m;
            matMakeTransYaw(&m, c->pos, c->heading);
            P_SetParticleSystemMatrix(particles[i], &m);
            at = dir * c->radius;
            at.z = time * c->radius;
            vel = dir * 6.8499995f;
            P_OpenParticleSystem(particles[i]);
            P_AddParticle(&convertP, &at, &vel, 0.0f);
            P_CloseParticleSystem(particles[i]);
        }
        i++;
    }
    if (decide)
        delete this;
}
#endif

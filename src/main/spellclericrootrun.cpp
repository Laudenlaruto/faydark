// SpellClericRoot::run (unit main/SkillRoot). Like spellcoldweaponsrun.cpp it includes creature.h, which owns Spell, so the
// spell is declared here by what it defines; rank and skill (0x00, 0x08) are read through accessors.
#include "creature.h"
#include "vec.h"

extern int frameNm;
extern unsigned int syncRandState;
extern ParticleDef clericroots;
extern ParticleDef miss_008D8330;
extern ParticleDef magic_008D82E0;
void P_OpenParticleSystem(int id);
void P_CloseParticleSystem(int id);
void P_SetParticleSystemMatrix(int id, Matrix34 *m);
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);

class Skill {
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

class SpellClericRoot : public Spell {
public:
    float age;                  // 0x18: seconds since the cast
    int phase;                  // 0x1C: 0 casting, 1 holding
    int length;                 // 0x20: seconds the root holds
    int particles;              // 0x24: the particle system id
    void run(Point3 p, short heading);
    Skill *getSkill() { return *(Skill **)((char *)this + 8); }
    int getRank() { return *(char *)this; }
    Point3 inSphere()
    {
        Point3 v;
        do {
            v.x = 2.0f * ((float)(int)eRand() * 0.000015258789f) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * 0.000015258789f) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * 0.000015258789f) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        return v;
    }
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 194/403 aligned (60 identical), size 0x648 vs 0x64c (register allocation and the failure burst differ). Magic gathers at the target's feet; once it has, there is a chance by rank
// that the target is held for the spell's length (its glow turns green) and roots grow from its model until the spell ends.
void SpellClericRoot::run(Point3 p, short heading)
{
    Point3 pos = p;
    Point3 shot;
    Point3 at;
    age += 0.01666666567f;
    Creature *c = (Creature *)caster;
    switch (phase) {
    case 0: {
        Matrix34 m;
        matMakeTransYaw(&m, c->pos, c->heading);
        P_OpenParticleSystem(particles);
        P_SetParticleSystemMatrix(particles, &m);
        for (int i = 5; i >= 0; i--) {
            Point3 at;
            at.x = ((float)(int)eRand() * 0.000015258789f + -0.5f) * ((Creature *)caster)->radius * 1.248984933f;
            at.y = ((float)(int)eRand() * 0.000015258789f + -0.5f) * ((Creature *)caster)->radius * 1.248984933f;
            at.z = ((Creature *)caster)->height + 12.0f;
            Point3 vel;
            vel.x = 0.0f;
            vel.y = 0.0f;
            vel.z = -76.0f;
            shot = vel;
            P_AddParticle(&magic_008D82E0, &at, &shot, 0.0f);
        }
        P_CloseParticleSystem(particles);
        if (age > 0.5189939737f) {
            syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
            c = (Creature *)caster;
            if ((int)((syncRandState >> 16) % 100U) + 1 < getSkill()->getRankValue(2, getRank())) {
                c->stateTimer = length * 0x3C;
                c->glow.r = 4;
                c->glow.g = 0x5C;
                c->glow.pad = 0x51;
                phase++;
                c->glow.r2 = 4;
                c->glow.g2 = 0x5C;
                c->glow.b2 = 0;
                c->glow.b = 0;
                c->glow.a = 0x51;
            } else {
                at.x = c->pos.x;
                at.y = c->pos.y;
                at.z = c->pos.z + c->height;
                for (int i = 0; i < 100; i++) {
                    Point3 d = inSphere();
                    Point3 vel;
                    vel.x = d.x * 21.0f;
                    vel.y = d.y * 21.0f;
                    vel.z = d.z * 21.0f;
                    shot = vel;
                    P_AddParticle(&miss_008D8330, &at, &shot, 0.0f);
                }
                delete this;
                return;
            }
        }
        break;
    }
    case 1: {
        int n = modelGetNmShadowPoints(((Creature *)caster)->getModel());
        for (int i = 0; i < 0x16; i++) {
            _modelHeader *model = ((Creature *)caster)->getModel();
            int k = (int)eRand() % n;
            Creature *cc = (Creature *)caster;
            at = cc->pos;
            modelGetShadowPos(model, &cc->animation, at, cc->heading, k, &at, 0, 0, 1.0f);
            Point3 d = inSphere();
            Point3 vel;
            vel.x = 0.0f;
            vel.y = 0.0f;
            vel.z = 0.0f;
            shot = vel;
            P_AddParticle(&clericroots, &at, &shot, 0.0f);
        }
    }
    }
    if ((float)length < age - 0.5189939737f)
        delete this;
}
#endif

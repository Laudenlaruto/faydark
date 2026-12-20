// SpellRangerCriticalHit::run (unit main/SkillRangerCriticalHit). Like spellrootrun.cpp it includes creature.h, which owns Spell, so
// the spell is declared here by what it defines; rank and skill (0x00, 0x08) are read through accessors.
#include "creature.h"
#include "vec.h"
#include "light.h"

extern int frameNm;
struct PlayerGold;
extern char player[];
extern int nmPlayersAlive;
extern int playersAlive[];
extern ParticleDef aura_008D8470;
void P_OpenParticleSystem(int id);
void P_CloseParticleSystem(int id);
void P_SetParticleSystemMatrix(int id, Matrix34 *m);
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void lightUpdatePosition(Light *l);
Creature *netGetLocalObject(Creature *c);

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

class SpellRangerCriticalHit : public Spell {
public:
    float age;                  // 0x18
    Light light;                // 0x1C
    int particles;              // 0x58
    void run(Point3 p, short heading);
    void runEffect(Creature *c);
    Skill *getSkill() { return *(Skill **)((char *)this + 8); }
    int getRank() { return *(char *)this; }
    Point3 inSphere()
    {
        Point3 v;
        do {
            v.x = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
            v.y = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
            v.z = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        return v;
    }
};

#ifdef NONMATCHING
// NONMATCHING: first draft from the SpellCriticalHit::run shape, 102/350 aligned, size 0x578 vs 0x56c (the particle loops and
// the Point3 temporaries are laid out differently; the particles here get no velocity).
// The aura's pulse: the caster's light follows it, a ring of particles of the skill's range spins around the local player,
// and every other living player inside that range gets the effect too.
void SpellRangerCriticalHit::run(Point3 p, short heading)
{
    Point3 at = p;
    age -= 0.016666666f;
    if (age < 0.0f) {
        delete this;
        return;
    }
    Creature *c = (Creature *)caster;
    runEffect(c);
    int n = 0;
    Point3 lp;
    lp.x = c->pos.x + 0.0f;
    lp.y = c->pos.y;
    lp.z = c->pos.z + 60.0f;
    *(Point3 *)&light.x = lp;
    lightUpdatePosition(&light);
    int count = getRank() + 0x36;
    float range = (float)(getSkill()->getRankValue(1, getRank()) * 12);
    Creature *lo = netGetLocalObject((Creature *)caster);
    P_OpenParticleSystem(particles);
    Matrix34 m;
    Point3 up;
    up.x = lo->pos.x + 0.0f;
    up.y = lo->pos.y;
    up.z = lo->pos.z + 55.0f;
    matMakeTransYaw(&m, up, 0);
    P_SetParticleSystemMatrix(particles, &m);
    for (n = 0; n < count; n++) {
        Point3 a = inSphere();
        if (a.z < 0.0f)
            a.z = -a.z;
        Point3 pos;
        pos.x = a.x * range;
        pos.y = a.y * range;
        pos.z = a.z * range;
        inSphere();
        Point3 vel;
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
        P_AddParticle(&aura_008D8470, &pos, &vel, 0.0f);
    }
    P_CloseParticleSystem(particles);
    for (int i = 0; i < nmPlayersAlive; i++) {
        Creature *o = *(Creature **)(player + playersAlive[i] * 0x5DB0 + 0x5570);
        if (o == (Creature *)caster)
            continue;
        float dx = ((Creature *)caster)->pos.x - o->pos.x;
        float dy = ((Creature *)caster)->pos.y - o->pos.y;
        float dz = ((Creature *)caster)->pos.z - o->pos.z;
        if (dx * dx + dy * dy + dz * dz < range)
            runEffect(o);
    }
}
#endif

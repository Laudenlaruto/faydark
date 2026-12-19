// SpellHealing::run (unit main/SkillHealing). Like spellrootrun.cpp it includes creature.h, which owns Spell, so the
// spell is declared here by what it defines; rank and skill (0x00, 0x08) are read through accessors.
#include "creature.h"
#include "vec.h"

extern int frameNm;
extern int nmPlayersAlive;
extern int playersAlive[];
extern ParticleDef aura_008D7770;
float sqrtf(float x);
void P_OpenParticleSystem(int id);
void P_CloseParticleSystem(int id);
void P_SetParticleSystemMatrix(int id, Matrix34 *m);
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
Creature *netGetLocalObject(Creature *c);

// One slot of the global player[] array, as far as the spell reads it.
struct HealSlot {
    char pad00[0xAC];
    float hp;                   // 0xAC
    float maxHp;                // 0xB0
    char pad0B4[0x5570 - 0xB4];
    Creature *creature;         // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern HealSlot player[];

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

class SpellHealing : public Spell {
public:
    Creature *target;           // 0x18
    float age;                  // 0x1C
    float healPerFrame;         // 0x20
    int particles;              // 0x24
    void run(Point3 p, short heading);
    Skill *getSkill() { return *(Skill **)((char *)this + 8); }
    int getRank() { return *(char *)this; }
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 130/396 aligned, size 0x630 vs 0x640 (the Point3 temporaries and the sphere loops are laid out differently).
// Heals every living player within the skill's range (the target by the per-frame amount, the others by a share of their
// own maximum), tints them green for the first second, and rains particles from a sphere around the local player.
void SpellHealing::run(Point3 p, short heading)
{
    Point3 at = p;
    float range = (float)(getSkill()->getRankValue(1, getRank()) * 12);
    int hit[4];
    int nHit = 0;
    for (int i = 0; i < nmPlayersAlive; i++) {
        int n = playersAlive[i];
        Point3 *mine = &((Creature *)caster)->pos;
        Point3 *his = &player[n].creature->pos;
        float dx = mine->x - his->x;
        float dy = mine->y - his->y;
        float dz = mine->z - his->z;
        if (dx * dx + dy * dy + dz * dz <= range)
            hit[nHit++] = n;
    }
    for (int j = 0; j < nHit; j++) {
        HealSlot *s = &player[hit[j]];
        if (s->hp + 1.0f <= s->maxHp) {
            if (s->creature != target)
                s->hp += s->maxHp * 0.0166502f * ((float)getSkill()->getRankValue(2, getRank()) * 0.01f);
            else
                s->hp += healPerFrame;
        }
        if (age < 0.000988960f) {
            Creature *c = player[hit[j]].creature;
            c->glow.pad = 0x32;
            c->glow.r2 = 0x35;
            c->glow.r = 0x35;
            c->glow.g2 = 0x14;
            c->glow.g = 0x14;
            c->glow.b2 = 0xD;
            c->glow.b = 0xD;
            c->glow.a = 0x32;
        }
    }
    int count = getRank() * 0x19 + 0x2D;
    Creature *lo = netGetLocalObject((Creature *)caster);
    P_OpenParticleSystem(particles);
    Matrix34 m;
    Point3 up;
    up.x = lo->pos.x + 0.0f;
    up.y = lo->pos.y;
    up.z = lo->pos.z + 19.0f;
    matMakeTransYaw(&m, up, (short)(frameNm * 0x5F));
    P_SetParticleSystemMatrix(particles, &m);
    for (int i = 0; i < count; i++) {
        Point3 a;
        do {
            a.x = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
            a.y = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
            a.z = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
        } while (a.x * a.x + a.y * a.y + a.z * a.z > 1.0f);
        float inv = 1.0f / sqrtf(a.x * a.x + a.y * a.y + a.z * a.z);
        a.x *= inv;
        a.y *= inv;
        a.z *= inv;
        if (a.z < 0.0f)
            a.z = -a.z;
        Point3 pos;
        pos.x = a.x * range;
        pos.y = a.y * range;
        pos.z = a.z * range;
        Point3 b;
        do {
            b.x = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
            b.y = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
            b.z = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
        } while (b.x * b.x + b.y * b.y + b.z * b.z > 1.0f);
        Point3 vel;
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
        P_AddParticle(&aura_008D7770, &pos, &vel, 0.0f);
    }
    P_CloseParticleSystem(particles);
    age += 0.016666666f;
    if (age > 1.00098896f)
        delete this;
}
#endif

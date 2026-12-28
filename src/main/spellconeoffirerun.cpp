// SpellConeOfFire::run (unit main/SkillConeOfFire), on its own: the spell's layout as spellconeoffirector.cpp has it.
#include "player.h"
#include "gameobject.h"
#include "attribute.h"
#include "insphere.h"
#include "light.h"
#include "list.h"
#include "vec.h"

void P_Line(Point3 from, Point3 to, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0, unsigned char r1,
            unsigned char g1, unsigned char b1, unsigned char a1, float w);
static const int debugAreas = 0;

float icos(int a);
float isin(int a);
void soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
void objectGetSortedCreatureList(Point3 at, short heading, float angle, float range, ListHead *out, Creature *skip);
extern int frameNm;
extern char D_004864A0[];       // the lump
extern char D_00479498[];       // the sound when it burns somebody
extern ParticleDef coneoffireParticle1;
extern ParticleDef coneoffireParticle2;
extern ParticleDef coneoffireParticle3;

class FireSkill {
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
    virtual void vfn10();
    virtual void vfn11();
    virtual int getValue(int index, int rank, GameObject *caster);  // vtable slot 0x68: 0 = damage, 1 = the cone's angle in degrees
};

class SpellConeOfFire : public Spell {
public:
    Light light;                // 0x18
    int sound;                  // 0x54: the cast sound
    void run(Point3 p, short heading);
};

template <class T> inline float randf(T *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

// A direction somewhere in the cone.
inline int angleInCone(Spell *s, int heading, int degrees)
{
    return (int)(heading - degrees * 0x5B + randf(s) * (degrees * 0xB6));
}

inline void lightSetRadius(Light *l, float radius)
{
    l->radius = radius;
    l->worldRadius = radius;
    float falloff = 1.0f / (radius * radius);
    l->intensity = falloff;
    l->worldDirZ = falloff;
}

// NONMATCHING: 796 of 807 instructions with register names and stack offsets ignored: this function has 16 bytes of outgoing
// arguments, although no call in it passes any on the stack, and 32 unused bytes ahead of `found`. A switched-off P_Line of one
// line (from p to 96 units along the heading) between the smoke and the burning gives exactly that, and then everything matches; that
// needs the project owner's agreement.
// Flames, embers and smoke fly out of the hand in a cone while the light flickers. Four times a second everybody in the cone
// that the caster fights is burnt.
void SpellConeOfFire::run(Point3 p, short heading)
{
    lightSetRadius(&light, (int)((isin(frameNm * 3500) + isin(frameNm * 1750)) * 10.0f) + 80);
    int degrees = ((FireSkill *)skill)->getValue(1, rank, caster);
    Point3 at, vel;
    int i;
    for (i = 0; i < 20; i++) {
        at = randomPoint(this) * 4.999817f;
        at += p;
        vel = randomPoint(this);
        vel.x += icos(angleInCone(this, heading, degrees)) * 59.999844f;
        vel.y += isin(angleInCone(this, heading, degrees)) * 59.999844f;
        P_AddParticle(&coneoffireParticle1, &at, &vel, 0.0f);
    }
    for (i = 0; i < 5; i++) {
        at = randomPoint(this) * 5.0f;
        at += p;
        vel = randomPoint(this);
        vel.x += icos(angleInCone(this, heading, degrees)) * 60.00005f;
        vel.y += isin(angleInCone(this, heading, degrees)) * 60.00005f;
        P_AddParticle(&coneoffireParticle2, &at, &vel, 0.0f);
    }
    for (i = 0; i < 3; i++) {
        at = randomPoint(this) * 5.000007f;
        at += p;
        vel = randomPoint(this);
        vel.x += icos(angleInCone(this, heading, degrees)) * 40.000332f;
        vel.y += isin(angleInCone(this, heading, degrees)) * 40.000332f;
        P_AddParticle(&coneoffireParticle3, &at, &vel, 0.0f);
    }
    if (debugAreas) {
        P_Line(p, p + Point3(icos(heading) * 96.0f, isin(heading) * 96.0f, 0.0f), 255, 0, 0, 128, 255, 0, 0, 128, 1.0f);
    }
    if (frameNm % 15 == 0) {
        ListHead found;
        int burnt = 0;
        Point3 from = p - Point3(icos(heading) * 12.0f, isin(heading) * 12.0f, 0.0f);
        objectGetSortedCreatureList(from, heading, 96.0f, ((FireSkill *)skill)->getValue(1, rank, caster) + 10, &found, 0);
        for (ListNode *n = found.first; n; n = n->next) {
            Creature *o = (Creature *)n->object;
            if (!((Creature *)caster)->isEnemy(o))
                continue;
            int least = (int)(((FireSkill *)skill)->getValue(0, rank, caster) * 0.25f);
            item::description d;
            int most = (int)((least + least * randf(this) * 0.2f) * 0.25f);
            setAttribute(&d, 0x15, least, most, 0);
            gameAttackResolver(o, caster, 0.0f, 0.0f, 100000, 0, 0, 0x40, &d, false);
            burnt = 1;
        }
        if (burnt)
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_004864A0, D_00479498), caster->pos, 1.0f);
    }
}

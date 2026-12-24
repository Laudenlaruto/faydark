// SpellDiseaseShield::run (unit main/SkillDiseaseShield), on its own: the spell is declared here by what it defines.
#include "creature.h"
#include "attribute.h"
#include "vec.h"
#include "insphere.h"

int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
extern int frameNm;
extern ParticleDef diseaseshieldParticle1;
extern ParticleDef diseaseshieldParticle2;
extern _texture *haloTexture5;
extern char D_00486198[];       // "fx.lmp"
extern char D_00477C78[];       // the sound of a hit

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
    virtual int getRankValue(int index, int rank);              // vtable slot 0x58
    virtual void vfn11();
    virtual int getValue(int index, int rank, GameObject *who);  // vtable slot 0x68
};

class SpellDiseaseShield : public Spell {
public:
    Point3 dirs[16];            // 0x18: where the sparks sit, relative to the caster
    Point3 vels[16];            // 0xD8
    Point3 at;                  // 0x198: where the caster was a frame ago
    int frames;                 // 0x1A4: the frame the shield ends on
    int radius;                 // 0x1A8
    float grown;                // 0x1AC: the radius it has reached, half a unit more each frame
    void run(Point3 p, short heading);
};

void P_Line(Point3 from, Point3 to, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0, unsigned char r1,
            unsigned char g1, unsigned char b1, unsigned char a1, float w);

// Draws the square an area effect searches; switched off. Inferred from the stack frame like the one in
// spelllightningweaponsrun.cpp, and listed in tools/fakematch_exceptions.txt.
static const int debugAreas = 0;

static inline float random01(Spell *s) { return (int)s->eRand() * 0.0000152587890625f; }

// A copy of a, scaled.
static inline Point3 scaled(Point3 a, float s) { return Point3(a.x * s, a.y * s, a.z * s); }

// How many particles go into a circle of radius r.
static inline float area(float r) { return r * 3.14159f; }
static inline int sprayCount(float r, float density) { return (int)(density * r * area(r)); }

// The cloud grows around the caster and sprays two kinds of particles, as many as its area asks for. Sixteen sparks are pushed about at
// random and pulled back by springs. Twice a second it damages the enemies in reach, and sounds if it hit any.
void SpellDiseaseShield::run(Point3 p, short heading)
{
    if (frames > frameNm) {
        Point3 vel, pos, drift;
        drift = (caster->pos - at) * 6.0f;
        drift.z = 0.0f;
        if (grown < radius)
            grown += 0.5f;
        for (int i = 0; i < sprayCount(grown, 0.0008333333f); i++) {
            inSphere(this, &pos);
            // probably a macro in the original (tools/fakematch_exceptions.txt)
            do {
                pos.z *= 0.4f;
                pos *= grown * 0.75f;
            } while (0);
            vel = pos;
            if (vel.z < 0.0f)
                vel.z = -vel.z;
            vel *= 0.4f;
            pos += p;
            pos.z -= ((Creature *)caster)->height * 0.25f;
            vel += drift;
            P_AddParticle(&diseaseshieldParticle1, &pos, &vel, 0.0f);
        }
        for (int i = 0; i < sprayCount(grown, 0.00041666665f); i++) {
            inSphere(this, &pos);
            pos *= grown * 0.33f;
            pos += p;
            inSphere(this, &vel);
            vel.z *= 0.3f;
            if (vel.z < 0.0f)
                vel.z = -vel.z;
            vel *= 14.0f;
            vel += drift;
            P_AddParticle(&diseaseshieldParticle2, &pos, &vel, 0.0f);
        }
        for (int i = 0; i < 16; i++) {
            Point3 push, spot;
            inSphere(this, &push);
            push *= 1.5f;
            if (dirs[i].x * dirs[i].x + dirs[i].y * dirs[i].y + dirs[i].z * dirs[i].z > grown * grown * 0.833333f)
                push += scaled(dirs[i], -0.02f);
            vels[i] += push;
            vels[i] *= 0.8f;
            dirs[i] += vels[i];
            spot = dirs[i] + caster->pos;
            spot.z += ((Creature *)caster)->height * 0.75f;
            P_FaceSprite(spot, 30.0f, 400.0f, 0, 0, 0, 200, haloTexture5, 0, 0);
        }
        at = caster->pos;
        if (frameNm % 30 == 0) {
            float r = (int)grown;
            if (debugAreas) {
                P_Line(Point3(p.x - r, p.y - r, p.z), Point3(p.x + r, p.y - r, p.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
                P_Line(Point3(p.x + r, p.y - r, p.z), Point3(p.x + r, p.y + r, p.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
                P_Line(Point3(p.x + r, p.y + r, p.z), Point3(p.x - r, p.y + r, p.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
                P_Line(Point3(p.x - r, p.y + r, p.z), Point3(p.x - r, p.y - r, p.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
            }
            GameObject *found[64];
            Point3 lo(p.x - r, p.y - r, p.z - r);
            Point3 hi(p.x + r, p.y + r, p.z + r);
            objectFindInBox(lo, hi, found, 64);
            int any = 0;
            for (int i = 0; found[i]; i++) {
                GameObject *o = found[i];
                if (((Creature *)caster)->isEnemy(o)) {
                    int value = skill->getValue(0, rank, caster);
                    item::description weapon;
                    setAttribute(&weapon, 38, value, value, 0);
                    float damage = value;
                    gameAttackResolver(o, caster, damage, (damage + damage * random01(this) * 0.2f) * 0.5f, 100000, 0, 0, 0x40, &weapon, false);
                    any = 1;
                }
            }
            if (any)
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486198, D_00477C78), caster->pos, 1.0f);
        }
    } else
        delete this;
}

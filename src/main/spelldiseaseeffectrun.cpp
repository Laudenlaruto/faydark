// SpellDiseaseEffect::run (unit main/SpellDiseaseEffect), on its own: creature.h's Spell does not go with the constructor's file.
#include "creature.h"
#include "attribute.h"
#include "insphere.h"
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
void P_FaceSprite(Point3 at, float size, float spin, int r, int g, int b, int a, _texture *tex, short blend, int layer);
extern _texture *haloTexture5;

class SpellDiseaseEffect : public Spell {
public:
    ListHead victims;           // 0x18: who cast it
    Point3 dirs[16];            // 0x1C
    Point3 vels[16];            // 0xDC
    Creature *f19C;             // 0x19C: who is ill
    int f1A0;                   // frame the effect ends
    int f1A4;                   // duration in seconds
    int f1A8;                   // rank
    Skill *f1AC;

    SpellDiseaseEffect(int seconds, int rank, Creature *c, GameObject *target, Skill *skill);
    virtual ~SpellDiseaseEffect();
    virtual void run(Point3 p, short heading);
};

inline float randf(Spell *s) { return (float)(int)s->eRand() * 0.0000152587890625f; }
inline Point3 scaled(Point3 v, float s) { return Point3(v.x * s, v.y * s, v.z * s); }

// Sixteen dark sparks swarm around the ill creature, which glows yellow. Twice a second it infects the enemies of the caster around it,
// for half the time it has left itself, and is hurt.
void SpellDiseaseEffect::run(Point3 p, short heading)
{
    if (frameNm < f1A0) {
        for (int i = 0; i < 16; i++) {
            Point3 kick, at;
            inSphere(this, &kick);
            kick *= 1.5f;
            float reach = f19C->radius * 2.0f;
            if (dirs[i].x * dirs[i].x + dirs[i].y * dirs[i].y + dirs[i].z * dirs[i].z > reach * reach * 0.83333f)
                kick += scaled(dirs[i], -0.02f);
            vels[i] += kick;
            vels[i] *= 0.8f;
            dirs[i] += vels[i];
            at = dirs[i] + p;
            P_FaceSprite(at, 30.0f, 400.0f, 0, 0, 0, 200, haloTexture5, 0, 0);
        }
        f19C->glow.g2 = f19C->glow.r2 = 255;
        f19C->glow.pad = f19C->glow.b2 = 0;
        if (f1A4 >= 2 && frameNm % 30 == 0) {
            float reach = (int)(f19C->radius * 2.0f);
            GameObject *found[64];
            Point3 lo(p.x - reach, p.y - reach, p.z - reach);
            Point3 hi(p.x + reach, p.y + reach, p.z + reach);
            objectFindInBox(lo, hi, found, 64);
            for (int i = 0; found[i]; i++) {
                Creature *c = (Creature *)found[i];
                if (victims.first && (c->flags & 0x20) && ((Creature *)victims.first->object)->isEnemy(c)
                    && !c->checkIfSpellIsRunning(typeid(SpellDiseaseEffect))) {
                    SpellDiseaseEffect *s = new (blockAlloc(sizeof(SpellDiseaseEffect))) SpellDiseaseEffect(
                        (int)(f1A4 * 0.5f - c->resist[3] * 5.0f), 0, c, (GameObject *)victims.first->object, f1AC);
                    c->addSpell(s);
                }
            }
        }
        if (frameNm % 30 == 0 && victims.first) {
            item::description d;
            int damage = (int)(f1AC->getCasterValue(0, f1A8, (GameObject *)victims.first->object) * 0.5f);
            if (damage <= 0)
                damage = 1;
            float least = damage;
            gameAttackResolver(f19C, 0, least, least + least * randf(this) * 0.2f, 100000, 0, 0, 0xC040, &d, false);
        }
    } else {
        delete this;
    }
}

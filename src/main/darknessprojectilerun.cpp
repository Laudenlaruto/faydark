// DarknessProjectile::msg_run (unit main/SkillDarkness), on its own.
#include "gameobject.h"
#include "creature.h"
#include "insphere.h"
#include "light.h"
#include "list.h"
#include "particle.h"
#include "vec.h"

void objectAddToDeleteList(GameObject *o);
extern ParticleDef darkParticle;

// The skill as far as msg_run reads it.
struct DarknessSkill {
    char pad00[0x60];
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void getRampDamage(int index, int rank, float scale, int flag, int *lo, int *hi);   // vtable slot 0x48
    virtual void vfn9();
    virtual int getRankValue(int index, int rank);                                              // vtable slot 0x58
};

class DarknessProjectile : public GameObject {
public:
    Point3 vel;                 // 0x4C
    Light light;                // 0x58
    int life;                   // 0x94: frames left
    int rank;                   // 0x98
    int flying;                 // 0x9C
    char settled;               // 0xA0: it has found somebody and stays over him
    ListHead fA4;
    ListHead caster;            // 0xA8
    DarknessSkill *skill;       // 0xAC
    void msg_run();
};

// Flies until it reaches the ground or an enemy of its caster. There it hangs over the first one it touched, and every half second
// it may confuse those below it.
void DarknessProjectile::msg_run()
{
    Point3 at, v;
    int r = rank;
    float reach = 24.0f;
    if (settled == 1) {
        if (frameNm % 30 == 0) {
            Point3 lo(pos.x - reach, pos.y - reach, pos.z - reach);
            Point3 hi(pos.x + reach, pos.y + reach, pos.z + reach);
            if (caster.first) {
                GameObject *found[128];
                objectFindInBox(lo, hi, found, 128);
                for (int i = 0; found[i]; i++) {
                    if (((Creature *)caster.first->object)->isEnemy(found[i]) && ((Creature *)found[i])->hitPoints > 0.0f
                        && ((Creature *)found[i])->confuseTimer == 0) {
                        int chance = skill->getRankValue(0, r);
                        if ((int)(eRand() % 100 + 1) < chance) {
                            int frames = skill->getRankValue(3, r) * 60;
                            if (isBoss(found[i]))
                                frames = (frames >> 1) + 1;
                            ((Creature *)found[i])->confuse(frames);
                        }
                    }
                }
            }
        }
    } else {
        if (flying) {
            pos += vel;
            if (worldFindHeight(world, pos, 24.0f) > pos.z)
                flying = 0;
        }
        Point3 lo(pos.x - reach, pos.y - reach, pos.z - reach);
        Point3 hi(pos.x + reach, pos.y + reach, pos.z + reach);
        if (caster.first) {
            GameObject *found[128];
            objectFindInBox(lo, hi, found, 128);
            for (int i = 0; found[i]; i++) {
                if (((Creature *)caster.first->object)->isEnemy(found[i])) {
                    if (!settled) {
                        life = skill->getRankValue(2, r) * 60;
                        settled = 1;
                        pos = found[i]->pos + Point3(0.0f, 0.0f, 36.0f);
                    }
                    if (((Creature *)caster.first->object)->isEnemy(found[i])) {
                        int least, most;
                        skill->getRampDamage(1, r, 0.2f, 0, &least, &most);
                        gameAttackResolver(found[i], (GameObject *)caster.first->object, least, most, 100000, 0, 0, 0x40, 0, false);
                    }
                }
            }
        }
    }
    *(Point3 *)&light.x = pos;
    lightUpdatePosition(&light);
    for (int i = 0; i < 8; i++) {
        at = randomPoint(this);
        v = vel + at * -0.31666664f;
        at = at * 2.0f * 12.0f + pos;
        P_AddParticle(&darkParticle, &at, &v, 0.0f);
    }
    if (--life == -1) {
        objectAddToDeleteList(this);
        lightDeactivate(&light);
    }
}

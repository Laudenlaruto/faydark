// BlindingLightEffect::BlindingLightEffect (unit main/SkillBlindingLight), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"

extern int frameNm;
void *blockAlloc(int size);
void objectAddToRunList(GameObject *o);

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

class SpellBlindingLight : public Spell {
public:
    SpellBlindingLight(int rank, Creature *caster, Creature *target, Skill *skill);
};

class BlindingLightEffect : public GameObject {
public:
    int endFrame;               // 0x4C
    int radius;                 // 0x50
    BlindingLightEffect(Point3 at, int rank, Creature *caster, Skill *skill);
};

// Blinds the enemies in the radius by chance, then spawns the light and the shaft.
BlindingLightEffect::BlindingLightEffect(Point3 at, int rank, Creature *caster, Skill *skill) : GameObject(at, 0, 0)
{
    GameObject *list[64];
    flags |= 0x421B;
    endFrame = frameNm + 60;
    radius = skill->getRankValue(3, rank) * 12;
    float r = radius;
    Point3 lo(pos.x - r, pos.y - r, pos.z - r);
    Point3 hi(pos.x + r, pos.y + r, pos.z + r);
    objectFindInBox(lo, hi, list, 64);
    int i = 0;
    while (list[i]) {
        Creature *c = (Creature *)list[i];
        i++;
        if (caster->isEnemy(c)) {
            int chance = skill->getRankValue(0, rank);
            if (isBoss(c))
                chance = chance / 2 + 1;
            if ((float)(int)eRand() * 0.0000152587890625f * 100.0f < (float)chance) {
                SpellBlindingLight *s = (SpellBlindingLight *)blockAlloc(0x20);
                if (s)
                    new (s) SpellBlindingLight(rank, caster, c, skill);
                c->addSpell(s);
                c->confuse(skill->getRankValue(2, rank) * 60);
            }
        }
    }
    void *mem = blockAlloc(0xBC);
    if (mem)
        new (mem) LightEffect(pos, 86.0f, 128.0f, 250.0f, -32.0f, 0, 0, 0, 0, (float)(radius + 0x18),
                              (float)(radius / 2 + 0x18), 0.5999999762f, 1.0f);
    void *mem2 = blockAlloc(0x5C);
    if (mem2)
        new (mem2) GlowingShaft(pos, 60, 86, 128, 250);
    objectAddToRunList(this);
}

// The particles of the unit.
#include "particle.h"
ParticleDef blindinglightParticle1(250, 200, 100, 255, 0, 0, 0, 0, 40.0f, 10.0f, -5.0f, 1, 1, 9, 0);
ParticleDef blindinglightParticle2(255, 200, 170, 128, 250, 225, 135, 0, 38.0f, 20.0f, 1.4f, 1, 2, 15, 0);
ParticleDef blindinglightParticle3(86, 126, 250, 134, 4, 63, 105, 0, 20.0f, 0.0f, 1.4f, 2, 2, 15, 0);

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

// A creature as far as the blinding light sees it: the blind call, the twenty-seventh virtual.
class BlindableCreature : public Creature {
public:
    virtual void vfnD0();
    virtual void blind(int length);                     // 0xD8
};

class BlindingLightEffect : public GameObject {
public:
    int endFrame;               // 0x4C
    int radius;                 // 0x50
    BlindingLightEffect(Point3 at, int rank, Creature *caster, Skill *skill);
};

#ifdef NONMATCHING
// NONMATCHING: 152/241 aligned, 0x3c4 vs 0x394: retail passes the LightEffect two trailing float stack args (0.6f, 1.0f) where
// the declared owner/flag go, and its blind loop keeps a byte offset in one register; the frame is 16 bytes too big.
// Blinds the enemies in the radius by chance, then spawns the light and the shaft.
BlindingLightEffect::BlindingLightEffect(Point3 at, int rank, Creature *caster, Skill *skill) : GameObject(at, 0, 0)
{
    GameObject *list[64];
    endFrame = frameNm + 60;
    flags |= 0x421B;
    radius = skill->getRankValue(3, rank) * 12;
    float r = radius;
    objectFindInBox(Point3(pos.x - r, pos.y - r, pos.z - r), Point3(pos.x + r, pos.y + r, pos.z + r), list, 64);
    int i = 0;
    while (list[i]) {
        BlindableCreature *c = (BlindableCreature *)list[i];
        i++;
        if (caster->isEnemy(c)) {
            unsigned chance = skill->getRankValue(0, rank);
            if (isBoss(c))
                chance = chance / 2 + 1;
            if ((float)eRand() * 0.0000152587890625f * 100.0f < (float)chance) {
                void *mem = blockAlloc(0x20);
                SpellBlindingLight *s = 0;
                if (mem)
                    s = new (mem) SpellBlindingLight(rank, caster, c, skill);
                c->addSpell(s);
                c->blind(skill->getRankValue(2, rank) * 60);
            }
        }
    }
    void *mem = blockAlloc(0xBC);
    if (mem)
        new (mem) LightEffect(pos, 0, 0, 86.0f, 128.0f, 250.0f, -32.0f, 0, 0, 0, 0, (float)(radius + 0x18),
                              (float)(radius / 2 + 0x18), (GameObject *)0, 0);
    void *mem2 = blockAlloc(0x5C);
    if (mem2)
        new (mem2) GlowingShaft(pos, 60, 86, 128, 250);
    objectAddToRunList(this);
}
#endif

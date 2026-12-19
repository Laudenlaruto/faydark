// SkillRepulseUndead::cast (unit main/SkillRepulseUndead), on its own.
#include "gameobject.h"
#include "creature.h"
#include "vec.h"

void *blockAlloc(int size);
float icos(int a);
float isin(int a);
void gameRadialDamage(GameObject *src, Point3 center, int damage, float inner, float radius, int hurtKind, int minDamage,
                      int ignoreMask);
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);

class SkillRepulseUndead {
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
    int cast(int rank, Creature *c, Point3 at, short heading);
};

#ifdef NONMATCHING
// NONMATCHING: 107/185 aligned, size 0x2e4 vs 0x2dc: the Point3 start/off copies and the constant register assignment differ.
// Sends a ring of lost souls outward from the caster, flashes a light and hurts the undead around.
int SkillRepulseUndead::cast(int rank, Creature *c, Point3 at, short heading)
{
    int angle = 0;
    Point3 vel;
    Point3 start;
    Point3 off;
    do {
        vel.x = icos(angle) * 450.0f;
        vel.y = isin(angle) * 450.0f;
        vel.z = 50.0f;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 36.0f;
        start = at;
        start += off;
        void *mem = blockAlloc(0xB0);
        if (mem)
            new (mem) LostSoul(start, vel, angle, 0, 1, 0);
        angle += 0x10000 / (rank + 4);
    } while (angle <= 0xFFFF);
    void *fx = blockAlloc(0xBC);
    if (fx) {
        Point3 p;
        Point3 off2;
        off2.x = 0.0f;
        off2.y = 0.0f;
        off2.z = 36.0f;
        p.x = at.x + off2.x;
        p.y = at.y;
        p.z = at.z + off2.z;
        new (fx) LightEffect(p, 100.0f, 100.0f, 255.0f, -96.0f, 0, 0, 0, 0, 120.0f, 360.0f, 0.0f, 1.0f);
    }
    int damage = getRankValue(0, rank);
    int range = getRankValue(1, rank);
    gameRadialDamage(c, at, damage, (float)(range * 12), (float)(range * 24), 0x0A100900, 0x40, 0);
    soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "spel_he_repulse.anm"), at, 1.0f);
    return 0;
}
#endif

// SkillMultiFire::cast (main/SkillMultiFire), on its own: the missile weapon and item headers stay out of skill.h's way.
#include "gameobject.h"
#include "creature.h"

#ifdef NONMATCHING
class SkillMultiFire {
public:
    char pad00[0x60];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int getRankValue(int index, int rank);  // vtable slot 0x58
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual int getRank(int level, int flag);       // vtable slot 0x78
    int cast(int rank, Creature *c, Point3 at, short heading);
};
extern unsigned int syncRandState;
void *lumpFindResource(char *, char *);
extern char D_00486290[];
extern char D_004783C8[];

// NONMATCHING draft (not yet compared, from the m2c draft; the missile arguments are in m2c order and partly guessed): a
// flash at the caster, then one missile weapon per skill count fanned out 0x42D heading steps apart, each at a random
// height spread, with the damage range scaled from the caster's attack rating when it is a player.
int SkillMultiFire::cast(int rank, Creature *c, Point3 at, short heading)
{
    int flags = 0;
    Point3 dir = at;
    int count = getRank(20, 0);
    item::description *desc = 0;
    int bonus = 0;
    int bonusHi = 0;
    void *fx = blockAlloc(0xBC);
    if (fx) {
        Point3 p(at.x + 0.0f, at.y, at.z + 20.0f);
        new (fx) LightEffect(p, 0, 0, 124.0f, 115.0f, 204.0f, 0, 0, 0, 0, 0, 130.091568f, 60.0f, 0, 0);
    }
    int n = getRankValue(2, count);
    float speed = (float)getRankValue(1, count);
    short h = heading - (int)(534.5f * (n - 1));
    float lo;
    float hi;
    if (c->flags & 0x40) {
        float scale = (float)getRankValue(0, rank) * 0.009999999776f / (float)n;
        lo = scale;
        hi = scale;
        flags = 0x40000;
    } else {
        lo = (float)getRankValue(0, rank);
        hi = lo;
    }
    for (int i = 0; i < n; i++) {
        Point3 vel(icos(h) * speed, isin(h) * speed, 0.0f);
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        dir.z = at.z - ((float)(syncRandState >> 16) * 0.0000152587890625f * 6.0f) - 6.0f;
        void *m = blockAlloc(0x1C4);
        if (m)
            new (m) MissileWeapon(0, 0, 0, dir, vel, 0, c, 0, 0, (int)lo, (int)hi, bonus, bonusHi, 10000, flags | 0x40000000, 0);
        h += 0x42D;
    }
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486290, D_004783C8), (GameObject *)c, 1.0f);
    return 0;
}
#endif

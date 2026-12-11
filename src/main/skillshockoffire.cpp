// SkillShockOfFire (main/SkillShockOfFire).
#include "skill.h"
#include "vec.h"

extern const float D_00482D4C;
float icos(int a);
float isin(int a);
void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

struct _vagHeader;
class Sparks {
public:
    Sparks(Point3 pos, Point3 dir, Creature *owner, _vagHeader *v1, _vagHeader *v2, int a, int b, int c, int d);
};

// Throws a burst of sparks along the heading, scaled by the rank.
int SkillShockOfFire::cast(int rank, Creature *c, Point3 at, short heading)
{
    int lo, hi;
    int r = getRank(rank, 20);
    getRange(D_00482D4C, 0, r, 0, &lo, &hi);
    int a = getRankValue(1, r);
    int b = getRankValue(2, r);
    int z = b * 12;
    float s = getRankValue(3, r);
    Point3 v;
    v.x = icos(heading) * s;
    v.y = isin(heading) * s;
    v.z = 0.0f;
    new (blockAlloc(0xB8)) Sparks(at, v, c, 0, 0, lo, hi, a, z);
    return 0;
}

extern const float D_00482D54;
extern const float D_00482D58;
extern const float D_00482D5C;
extern const float D_00482D60;
extern const float D_00482D64;
extern const float D_00482D68;
extern const float D_00482D6C;

#ifdef NONMATCHING
// Store order follows retail; the constant-load and store scheduling is not reproduced (same as SkillFrostStorm::initRamps).
void SkillShockOfFire::initRamps()
{
    f58 = 1.0f;
    f18 = 162;
    f24 = D_00482D54;
    f1A = 45;
    f28 = D_00482D58;
    f2C = D_00482D5C;
    f30 = D_00482D60;
    f20 = 81;
    f34 = D_00482D64;
    f42 = 3;
    f4C = D_00482D68;
    f44 = 5;
    f3C = 10;
    f46 = 2;
    f54 = D_00482D6C;
    f3E = 1;
    f48 = 243;
    f0E = 1;
    f10 = 5;
    f12 = 5;
    f1C = 2;
    f14 = 1;
    f1E = 243;
    f16 = 1;
    f38 = 1;
    f3A = 5;
    f50 = 1.0f;
}
#endif

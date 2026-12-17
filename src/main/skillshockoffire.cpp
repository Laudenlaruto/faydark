// SkillShockOfFire (main/SkillShockOfFire).
#include "skill.h"
#include "vec.h"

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
    getRange(0.2f, 0, r, 0, &lo, &hi);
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


#ifdef NONMATCHING
// Store order follows retail; the constant-load and store scheduling is not reproduced (same as SkillFrostStorm::initRamps).
void SkillShockOfFire::initRamps()
{
    f58 = 1.0f;
    f18 = 162;
    f24 = 7.999818f;
    f1A = 45;
    f28 = 2.00196f;
    f2C = 1.299978f;
    f30 = 5.884973f;
    f20 = 81;
    f34 = 5.002824f;
    f42 = 3;
    f4C = 2.999987f;
    f44 = 5;
    f3C = 10;
    f46 = 2;
    f54 = 0.1f;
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

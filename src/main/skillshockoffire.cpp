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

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


// Sets the per-rank ramps: the first set ramp by ramp, then the second.
void SkillShockOfFire::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 162;
    rampRate[0] = 7.999818f;
    rampLevel[1] = 5;
    rampBase[1] = 45;
    rampRate[1] = 2.00196f;
    rampLevel[2] = 5;
    rampBase[2] = 2;
    rampRate[2] = 1.299978f;
    rampLevel[3] = 1;
    rampBase[3] = 243;
    rampRate[3] = 5.884973f;
    rampLevel[4] = 1;
    rampBase[4] = 81;
    rampRate[4] = 5.002824f;
    rampLevel2[0] = 1;
    rampBase2[0] = 3;
    rampRate2[0] = 2.999987f;
    rampLevel2[1] = 5;
    rampBase2[1] = 5;
    rampRate2[1] = 1.0f;
    rampLevel2[2] = 10;
    rampBase2[2] = 2;
    rampRate2[2] = 0.1f;
    rampLevel2[3] = 1;
    rampBase2[3] = 243;
    rampRate2[3] = 1.0f;
}

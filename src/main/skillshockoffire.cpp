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

// Volatile view: retail's store order survives only through volatile stores (see rampview.h).
struct ShockView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, f22;
    volatile float f24, f28, f2C, f30, f34;
    volatile short f38, f3A, f3C, f3E, f40, f42, f44, f46, f48, f4A;
    volatile float f4C, f50, f54, f58;
};

void SkillShockOfFire::initRamps()
{
    ShockView *a = (ShockView *)this;
    a->f58 = 1.0f;
    a->f18 = 162;
    a->f24 = D_00482D54;
    a->f1A = 45;
    a->f28 = D_00482D58;
    a->f2C = D_00482D5C;
    a->f30 = D_00482D60;
    a->f20 = 81;
    a->f34 = D_00482D64;
    a->f42 = 3;
    a->f4C = D_00482D68;
    a->f44 = 5;
    a->f3C = 10;
    a->f46 = 2;
    a->f54 = D_00482D6C;
    a->f3E = 1;
    a->f48 = 243;
    a->f0E = 1;
    a->f10 = 5;
    a->f12 = 5;
    a->f1C = 2;
    a->f14 = 1;
    a->f1E = 243;
    a->f16 = 1;
    a->f38 = 1;
    a->f3A = 5;
    a->f50 = 1.0f;
}

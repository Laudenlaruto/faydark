// Unit main/SkillDarkness.
#include "skill.h"

#include "vec.h"

void *blockAlloc(int size);
float icos(int a);
float isin(int a);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class GameObject;
struct DarknessCaster {
    char pad00[0x10];
    Point3 pos;                 // 0x10
};
class DarknessProjectile {
public:
    DarknessProjectile(Point3 at, Point3 dir, Skill *skill, int rank, GameObject *caster);
};

inline void scale(Point3 &a, float s)
{
    a.x *= s;
    a.y *= s;
    a.z *= s;
}

inline Point3 raised(const Point3 &a, const Point3 &o) { return Point3(a.x + o.x, a.y, a.z + o.z); }

// Throws a darkness bolt along the heading from 36 units above the caster.
int SkillDarkness::cast(int rank, Creature *c, Point3 at, short heading)
{
    Point3 dir(icos(heading), isin(heading), 0.0f);
    scale(dir, 373.0f);
    void *mem = blockAlloc(0xB0);
    if (mem)
        new (mem) DarknessProjectile(raised(((DarknessCaster *)c)->pos, Point3(0.0f, 0.0f, 36.0f)), dir, this, rank,
                                     (GameObject *)c);
    return 0;
}

// Sets the per-rank ramps: base values and the rate each rank adds.
void SkillDarkness::initRamps()
{
    f18 = 0x32;
    f24 = 1.9999799729f;
    f1A = 0x14;
    f28 = 3.0000019074f;
    f2C = 0.3330029846f;
    f30 = 0.5000009537f;
    f0E = 1;
    f10 = 1;
    f12 = 1;
    f1C = 1;
    f14 = 1;
    f1E = 1;
    f16 = 1;
    f20 = 0x21;
    f34 = 3.9998338226f;
}

// The particles of the unit.
#include "particle.h"
ParticleDef darkParticle(33, 33, 33, 63, 7, 6, 7, 63, 93.0f, 0.9f, 0.9f, 1, 0, 6, 0);

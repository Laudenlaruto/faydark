// SkillShock::cast (unit main/ShockProjectile), on its own: the ShockProjectile class is not declared yet.
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class GameObject;

class ShockProjectile {
public:
    ShockProjectile(Point3 at, short heading, GameObject *caster, Skill *skill, int rank);
};

// Starts the shock projectile; the caller gets no handle back.
int SkillShock::cast(int rank, Creature *c, Point3 at, short heading)
{
    ShockProjectile *s = (ShockProjectile *)blockAlloc(0x198);
    if (s != 0)
        new (s) ShockProjectile(at, heading, (GameObject *)c, this, rank);
    return 0;
}

#ifdef NONMATCHING
// 26/27 aligned, same size: retail stores in source order (f0E, f1A, f16, f38 last); ours hoists the last `= 1` store
// to the front, into the slot after the li, whatever order the four are written in.
extern const float D_00482600;
extern const float D_00482604;
extern const float D_00482608;
extern const float D_0048260C;
extern const float D_00482610;

// Shock's per-rank tables.
void SkillShock::initRamps()
{
    float a = D_00482600;
    float b = D_00482604;
    float c = D_00482608;
    float d = D_0048260C;
    float e = D_00482610;
    f18 = 0x39;
    f50 = e;
    f24 = a;
    f10 = 5;
    f28 = b;
    f20 = 0x20;
    f34 = c;
    f42 = 2;
    f4C = d;
    f3A = 10;
    f44 = 1;
    f1A = 1;
    f16 = 1;
    f38 = 1;
    f0E = 1;
}
#endif

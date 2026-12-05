// SkillShockOfFrost (main/SkillShockOfFrost).
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class GameObject;
class ShockOfFrost {
public:
    ShockOfFrost(Point3 at, short heading, int rank, GameObject *caster, Skill *skill);
};

// Starts a shock of frost at `at`, facing `heading`.
int SkillShockOfFrost::cast(int rank, Creature *c, Point3 at, short heading)
{
    new (blockAlloc(0xD0)) ShockOfFrost(at, heading, rank, (GameObject *)c, this);
    return 0;
}

// SkillFireStorm (main/SkillFireStorm).
#include "skill.h"
#include "vec.h"

struct _worldHeader;
extern _worldHeader *world;
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);
int playerGetSkillRank(int p, int skill);
float icos(int a);
float isin(int a);

// The parts of the casting player canCast reads.
struct FireStormCaster {
    char pad00[0x0C];
    int flags;                  // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[0x38 - 0x1C];
    short heading;              // 0x38
    char pad3A[0x3C0 - 0x3A];
    int slot;                   // 0x3C0
};

// A player can cast it only where the ground twelve steps ahead is within 0x48 of their own height.
int SkillFireStorm::canCast(Creature *c)
{
    FireStormCaster *p = (FireStormCaster *)c;
    if (p->flags & 0x40) {
        float reach = getRankValue(1, playerGetSkillRank(p->slot, 7));
        Point3 at;
        at.x = icos(p->heading) * reach * 12.0f;
        at.y = isin(p->heading) * reach * 12.0f;
        at.z = 0.0f;
        Point3 *q = &p->pos;
        at.x += q->x;
        at.y += q->y;
        int d = (int)(worldFindHeight(world, at, reach) - p->pos.z);
        d = __builtin_abs(d);
        if (d >= 0x49)
            return 0;
    }
    return 1;
}

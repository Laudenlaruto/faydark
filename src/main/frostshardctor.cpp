// FrostShard::FrostShard (unit main/SkillShockOfFrost), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"

float icos(int a);
float isin(int a);
void objectAddToRunList(GameObject *o);
extern int frameNm;

class FrostShard : public Projectile {
public:
    ListHead f54;               // 0x54: the owner's link
    short f58;
    char pad5A[0x60 - 0x5A];
    Point3 vel;                 // 0x60
    int stop;                   // 0x6C: frame it expires
    int f70;
    Skill *skill;               // 0x74
    GameObject *target;         // 0x78
    FrostShard(Point3 at, short heading, int rank, GameObject *caster, Skill *skill, GameObject *target);
};

// A shard that flies along its heading at 350 a second for a second.
FrostShard::FrostShard(Point3 at, short h, int rank, GameObject *caster, Skill *sk, GameObject *tg)
    : Projectile(at, caster, 0)
{
    ListHead *link = &f54;
    link->first = 0;
    if (caster)
        listOnewayLink(link, (ListHead *)caster, caster);
    f58 = rank;
    heading = h;
    vel = Point3(icos(heading) * 350.0f, isin(heading) * 350.0f, 0.0f);
    stop = frameNm + 60;
    skill = sk;
    target = tg;
    f70 = 0;
    objectAddToRunList(this);
}

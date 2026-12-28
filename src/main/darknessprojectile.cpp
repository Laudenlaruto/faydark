// DarknessProjectile's constructor (unit main/SkillDarkness), on its own: SkillDarkness::cast in skilldarkness.cpp only needs the
// declaration. msg_run is in darknessprojectilerun.cpp.
#include "gameobject.h"
#include "creature.h"
#include "light.h"
#include "lightset.h"
#include "list.h"
#include "vec.h"

extern char D_004861B0[];       // "fx.lmp"
extern char D_00477D78[];       // the sound of the cast
void objectAddToRunList(GameObject *o);

class DarknessProjectile : public GameObject {
public:
    Point3 vel;                 // 0x4C
    Light light;                // 0x58
    int life;                   // 0x94: frames left
    int rank;                   // 0x98
    int flying;                 // 0x9C
    char settled;               // 0xA0: it has found somebody and stays over him
    ListHead fA4;
    ListHead caster;            // 0xA8
    Skill *skill;               // 0xAC
    DarknessProjectile(Point3 at, Point3 dir, Skill *skill, int rank, GameObject *caster);
};

// It carries a light that takes light away: as dark as the place is bright.
DarknessProjectile::DarknessProjectile(Point3 at, Point3 dir, Skill *s, int r, GameObject *c)
    : GameObject(at, 0, 0), light(at, -126, -126, -126, 0, 168.0f, 0.0f)
{
    flags |= 0x4001;
    vel = dir * 0.016666666f;
    life = 108;
    skill = s;
    rank = r;
    settled = 0;
    flying = 1;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004861B0, D_00477D78), c, 1.0f);
    if (c)
        listOnewayLink(&caster, &c->list00, c);
    short ambient[4];
    lightGetAmbient(ambient);
    light.colR = 1 - ambient[0];
    light.colG = 1 - ambient[1];
    light.colB = 1 - ambient[2];
    objectAddToRunList(this);
}

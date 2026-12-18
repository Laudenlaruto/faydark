// DarknessProjectile (unit main/SkillDarkness), on its own: SkillDarkness::cast in skilldarkness.cpp only needs the declaration.
#include "gameobject.h"
#include "creature.h"
#include "light.h"
#include "vec.h"

extern GameObject::resourceMap D_00477D78[];
extern char D_004861B0[];
extern char D_00477D78s[];
void objectAddToRunList(GameObject *o);

class DarknessProjectile : public GameObject {
public:
    Point3 f4C;                 // velocity
    Light light;                // 0x58
    Point3 f88;
    int f94;
    int f98;                    // rank
    int f9C;
    int fA0;
    ListHead fA4;
    ListHead fA8;               // the caster
    Skill *fAC;
    DarknessProjectile(Point3 at, Point3 dir, Skill *skill, int rank, GameObject *caster);
};

#ifdef NONMATCHING
// NONMATCHING draft of the constructor (48/136 aligned, size 0x1e0 vs 0x220; the Light field stores and the GameObject
// base arguments are guesses): a dark light riding on the bolt, 0x6C frames of life.
DarknessProjectile::DarknessProjectile(Point3 at, Point3 dir, Skill *skill, int rank, GameObject *caster)
    : GameObject(at, 0, 0)
{
    short amb[4];
    Light *l = &light;
    f88 = at;
    l->worldRadius = 168.0f;
    l->worldDirZ = 3.543083585e-05f;
    l->radius = 168.0f;
    l->intensity = 3.543083585e-05f;
    l->colR = -0x7E;
    l->colG = -0x7E;
    l->colB = -0x7E;
    l->f10 = -0x7E;
    l->worldCol[0] = -0x7E;
    l->worldCol[1] = -0x7E;
    l->worldCol[2] = 0;
    l->worldCol[3] = 0;
    l->castsFloorLight = 0;
    l->mode = 0;
    lightAdd(l);
    fA4.first = 0;
    fA8.first = 0;
    flags |= 0x4001;
    f4C.x = dir.x * 0.01666666567325592f;
    f4C.y = dir.y * 0.01666666567325592f;
    f4C.z = dir.z * 0.01666666567325592f;
    f94 = 0x6C;
    fAC = skill;
    f98 = rank;
    f9C = 1;
    fA0 = 0;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004861B0, D_00477D78s), caster, 1.0f);
    if (caster)
        listOnewayLink(&fA8, &caster->list00, caster);
    lightGetAmbient(amb);
    l->colR = 1 - amb[0];
    l->colG = 1 - amb[1];
    l->colB = 1 - amb[2];
    objectAddToRunList(this);
}
#endif

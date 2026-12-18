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
    void msg_run();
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

#ifdef NONMATCHING
// NONMATCHING skeleton of msg_run (33/456 aligned, size 0x224 vs 0x720: the drain, the first-hit branch with its
// attack call and the particle arithmetic are not written yet; see the m2c draft): the bolt flies until it falls to the
// floor or touches an enemy of its caster, then sits on it and drains everything in a 24-unit box every 30 frames;
// eight dark particles per frame, and it deletes itself when its 0x6C-frame life runs out.
extern ParticleDef darkParticle;
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *vel, float life);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
void objectAddToDeleteList(GameObject *o);
void lightUpdatePosition(Light *l);
void lightDeactivate(Light *l);
int isBoss(GameObject *o);

void DarknessProjectile::msg_run()
{
    if (fA0 == 1) {
        if (frameNm % 30 == 0 && fA8.first) {
            GameObject *list[128];
            objectFindInBox(Point3(pos.x - 24.0f, pos.y - 24.0f, pos.z - 24.0f),
                            Point3(pos.x + 24.0f, pos.y + 24.0f, pos.z + 24.0f), list, 128);
            for (GameObject **o = list; *o; o++) {
                Creature *c = (Creature *)fA8.first->object;
                if (c->isEnemy(*o)) {
                    // drains the victim by a rank-scaled amount, halved for bosses
                }
            }
        }
    } else {
        if (f9C) {
            pos += f4C;
            if (pos.z < worldFindHeight(world, pos, 24.0f))
                f9C = 0;
        }
    }
    f88 = pos;
    lightUpdatePosition(&light);
    Point3 v;
    Point3 at;
    for (int i = 0; i < 8; i++) {
        P_AddParticle(&darkParticle, &at, &v, 0.0f);
    }
    if (--f94 == -1) {
        objectAddToDeleteList(this);
        lightDeactivate(&light);
    }
}
#endif

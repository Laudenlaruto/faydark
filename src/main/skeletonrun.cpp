// Skeleton::msg_run (main/Skeleton), on its own.
#define SKELETON_RUN            // its declaration in monsters.h
#include "monsters.h"
#include "insphere.h"
#include "vec.h"

void *blockAlloc(int size);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern float worldDifficulty;
extern Skill *skills[];
extern char D_00485910[];       // the lump of the bow's sounds
extern const char D_00474088[]; // the sound's name, with a number

// The arrows of the ranger skills, by what is used.
class ColdArrowProjectile {
public:
    char pad00[0xB0];
    ColdArrowProjectile(Point3 at, short heading, GameObject *caster, int power, Skill *skill);
};
class ExplodeArrowProjectile {
public:
    char pad00[0x74];
    ExplodeArrowProjectile(Point3 at, short heading, GameObject *caster, int power, Skill *skill);
};
class FireArrowProjectile {
public:
    char pad00[0xB0];
    FireArrowProjectile(Point3 at, short heading, GameObject *caster, int power, Skill *skill);
};
class PoisonArrowProjectile {
public:
    char pad00[0xB0];
    PoisonArrowProjectile(Point3 at, short heading, GameObject *caster, int power, Skill *skill);
};
class MultiFireProjectile {
public:
    char pad00[0x78];
    MultiFireProjectile(Point3 at, short heading, GameObject *caster, int power, Skill *skill);
};

// The skill, as far as msg_run reads it: the vptr sits at 0x60.
struct ArrowSkill {
    char pad00[0x60];
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual int getPower(int index, int difficulty);    // vtable slot 0x60
};

// f3C8 is the kind of skeleton: 4 = archer. fD0 is the kind of arrow.
void Skeleton::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    if (!objectActivationCheck(600))
        return;
    int adv = creatureAdvanceAnimation(1.0f);
    slideBack(0.7f);
    vfn19b();
    switch (state) {
    case 0:
        if (f3CC && enemyInZone(200.0f, 0x7FFF))
            setState(3);
        else if (enemies.first)
            setState(3);
        else if (f100 < stunStart)
            setState(1);
        break;
    case 1:
        if (f3CC && enemyInZone(200.0f, 0x7FFF))
            setState(3);
        else if (enemies.first)
            setState(3);
        else
            smartWander();
        break;
    case 3:
        if (!enemies.first) {
            setState(0);
        } else if (f3C8 == 4) {
            if (enemyInZone2(0.0f, 400.0f, heading, 0x7D0, 0.0f, 1))
                setState(14);
            else if (enemyInZone2(0.0f, 400.0f, heading, 0x7FFF, 0.0f, 1))
                turnToFaceEnemy();
            else
                steerAndRouteToEnemy();
        } else {
            if (enemyInZone(radius + 20.0f, 0x1770)) {
                setState(6);
            } else if (objectIsCrowded((GameObject *)enemies.first->object, 300.0f, radius * 3.0f, 0)) {
                f100 = stunStart + eRand() % 240 + 240;
                setState(5);
            } else if (enemyInZone(radius + 20.0f, 0x7FFF)) {
                turnToFaceEnemy();
            } else {
                steerAndRouteToEnemy();
            }
        }
        break;
    case 5:
        if (f3C8 == 4 && enemyInZone(400.0f, 0x7D0)) {
            setState(14);
        } else if (f3C8 != 4 && enemyInZone(radius + 20.0f, 0x1770)) {
            setState(6);
        } else if (bExitStatePersueIdle()) {
            if (f100 < stunStart)
                setState(3);
            else if (enemies.first && !objectIsCrowded((GameObject *)enemies.first->object, 300.0f, radius * 3.0f, 1))
                setState(3);
        }
        break;
    case 15:
        if (f100 < stunStart)
            setState(3);
        break;
    case 6:
        if (enemies.first) {
            if (adv & 1)
                produceMeleeDamage(36.0f, statA, statB, statC, 8, &attack);
            if (animation.status & 8)
                turnToFaceEnemy();
            else
                flags64 |= 0x200;
        }
        if (!(animation.status & 8))
            f100 = f100 - 1;
        if (f100 <= 0)
            setState(3);
        break;
    case 14:
        if (!enemies.first) {
            setState(0);
        } else {
            Point3 target = pos + Point3(icos(heading), isin(heading), 0.0f) * 300.0f;
            findEnemyLeadPosition(400.0f, &target);
            if (adv & 1) {
                f464 = false;
                Point3 from(pos.x, pos.y, pos.z + height * 0.5f + 12.0f);
                Point3 vel = target - from;
                short yaw = iatan2(vel.y, vel.x);
                int turn = yaw - heading;
                if ((turn < 0 ? -turn : turn) > 1000) {
                    target = pos + Point3(icos(heading), isin(heading), 0.0f) * 300.0f;
                    yaw = iatan2(vel.y, vel.x);
                }
                vel *= 1.0f / sqrtf(dot(vel, vel));
                vel *= 400.0f;
                vel += randomPoint(this) * 48.0f;
                char name[0x40];
                sprintf(name, D_00474088, (eRand() & 3) + 1);
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485910, name), this, 1.0f);
                switch ((int)fD0) {
                case 1:
                    new (blockAlloc(sizeof(ColdArrowProjectile))) ColdArrowProjectile(from, yaw, this, (int)worldDifficulty, skills[44]);
                    break;
                case 2:
                    new (blockAlloc(sizeof(ExplodeArrowProjectile))) ExplodeArrowProjectile(from, yaw, this, (int)worldDifficulty, skills[47]);
                    break;
                case 3:
                    new (blockAlloc(sizeof(FireArrowProjectile))) FireArrowProjectile(from, yaw, this, (int)worldDifficulty, skills[43]);
                    break;
                case 4: {
                    int count = ((ArrowSkill *)skills[46])->getPower(2, (int)worldDifficulty);
                    short a = yaw - (int)(count * 0.5f * 500.0f);
                    for (int i = 0; i < count; i++) {
                        new (blockAlloc(sizeof(MultiFireProjectile))) MultiFireProjectile(from, a, this, (int)worldDifficulty, skills[46]);
                        a += 1000;
                    }
                    break;
                }
                default:
                    new (blockAlloc(sizeof(MissileWeapon))) MissileWeapon(0, (_modelHeader *)item::globalItem[0].resource0,
                                                                          (_texture *)item::globalItem[0].resource1, from, vel, yaw - 0x4000, this, 0,
                                                                          0, statA, statB / 2, 0, 0, statC, 4, 0);
                    break;
                }
            }
            if (adv & 2)
                f464 = true;
            if (animation.status & 8)
                turnToFace(0, target);
        }
        if (!(animation.status & 8))
            f100 = f100 - 1;
        if (f100 <= 0)
            setState(3);
        break;
    case 9:
        if (stunEnd < stunStart)
            setState(0);
        break;
    case 8:
        if (!(animation.status & 0x10))
            setState(3);
        break;
    case 10:
        objectRemoveFromRunList(this);
        break;
    }
}

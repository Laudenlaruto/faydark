// MaleDarkElf::msg_run (main/MaleDarkElf), on its own.
#define MALEDARKELF_RUN         // its declaration in monsters.h
#include "monsters.h"
#include "vec.h"

void *blockAlloc(int size);
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir, float scale);
void floorAdd(Point3 pos, short heading, float size, int a, int b);
extern "C" int sprintf(char *buf, const char *fmt, ...);
int iatan2(float y, float x);
extern float worldDifficulty;
extern Skill *skills[];
extern char D_00486090[];       // the lump of the bow's sounds
extern const char D_00477628[]; // the sound's name, with a number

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

inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

// f3C0 is the kind of elf: 0 = archer, 4 = spear, the others fight hand to hand.
void MaleDarkElf::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    if (!objectActivationCheck(600))
        return;
    int adv = creatureAdvanceAnimation(1.0f);
    slideBack(0.8f);
    vfn19b();
    switch (state) {
    case 0: {
        float home = homeRadius;
        homeRadius = 1000.0f;
        if (enemyInZone(300.0f, 0x7FFF))
            setState(3);
        else if (enemyInZone(400.0f, 0x3E80))
            setState(3);
        homeRadius = home;
        if (state == 0 && bFarFromHome())
            setState(1);
        else if (state == 0 && f100 < stunStart)
            setState(1);
        break;
    }
    case 1: {
        float home = homeRadius;
        homeRadius = 1000.0f;
        if (enemyInZone(300.0f, 0x7FFF))
            setState(0);
        else if (enemyInZone(400.0f, 0x3E80))
            setState(0);
        else
            smartWander();
        homeRadius = home;
        break;
    }
    case 7:
        if (f100 > stunStart && enemies.first)
            flee2((GameObject *)enemies.first->object);
        else
            setState(0);
        break;
    case 3:
        if (!enemies.first) {
            setState(0);
        } else if (f3C0 == 1 || f3C0 == 2 || f3C0 == 3 || f3C0 == 5) {
            if (enemyInZone(radius + 30.0f, 0x1770)) {
                setState(6);
            } else if (objectIsCrowded((GameObject *)enemies.first->object, 400.0f, radius * 3.0f, 0)) {
                f100 = stunStart + eRand() % 240 + 240;
                setState(5);
            } else if (enemyInZone(radius + 30.0f, 0x7FFF)) {
                turnToFaceEnemy();
            } else {
                steerAndRouteToEnemy();
            }
        } else if (f3C0 == 4) {
            if (enemyInZone(radius + 30.0f, 0x1770)) {
                setState(6);
            } else if (enemyInZone(radius + 30.0f, 0x7FFF)) {
                turnToFaceEnemy();
            } else if (enemyInZone2(0.0f, 400.0f, heading, 0x7D0, 0.0f, 1)) {
                unsigned short which = eRand() & 1;
                if (which)
                    setState(13);
                else
                    setState(14);
            } else {
                steerAndRouteToEnemy();
            }
        } else if (f3C0 == 0) {
            if (alternateEnemyInZone(0.0f, 80.0f, 0, 0x7FFF))
                setState(7);
            else if (enemyInZone2(0.0f, 400.0f, heading, 0x7D0, 0.0f, 1))
                setState(15);
            else
                steerAndRouteToEnemy();
        }
        break;
    case 5:
        if ((f3C0 == 1 || f3C0 == 2 || f3C0 == 3 || f3C0 == 5) && enemyInZone(radius + 30.0f, 0x1770)) {
            setState(6);
        } else if (f3C0 == 4 && enemyInZone(radius + 30.0f, 0x1770)) {
            setState(6);
        } else if (f3C0 == 0 && enemyInZone2(0.0f, 400.0f, heading, 0x7D0, 0.0f, 1)) {
            setState(15);
        } else if (bExitStatePersueIdle()) {
            if (f100 < stunStart)
                setState(3);
            else if (enemies.first && !objectIsCrowded((GameObject *)enemies.first->object, 400.0f, radius * 3.0f, 1))
                setState(3);
        }
        break;
    case 16:
        if (f100 < stunStart)
            setState(3);
        break;
    case 6:
        move2(Point3(0.0f, 0.0f, 0.0f));
        if (enemies.first) {
            if (adv & 1) {
                int least = statA;
                int most = statB;
                if ((int)fD0 == 2 && randf(this) < 0.5f) {
                    least *= 2;
                    most *= 2;
                    creatureSlamEffect((Creature *)enemies.first->object, 1);
                }
                produceMeleeDamage(36.0f, least, most, statC, 8, &attack);
            }
            if (animation.status & 8)
                turnToFaceEnemy();
            else if (f3C0 == 2 || f3C0 == 3 || f3C0 == 5 || f3C0 == 4)
                flags64 |= 0x200;
        }
        if (!(animation.status & 8))
            f100 = f100 - 1;
        if (f100 <= 0)
            setState(3);
        break;
    case 13:
    case 14:
    case 15:
        if (!enemies.first) {
            setState(0);
        } else {
            Point3 target = pos + Point3(icos(heading), isin(heading), 0.0f) * 300.0f;
            findEnemyLeadPosition(400.0f, &target);
            if (adv & 1) {
                if (f3C0 == 0) {
                    f3C8 = 66;
                } else {
                    f3C4 = 54;
                    f3C8 = 56;
                }
            }
            if (adv & 6) {
                Point3 from(pos.x, pos.y, pos.z + 60.0f);
                Point3 dir;
                if (f3C0 != 0)
                    modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, heading - 0x4000, &animation, (adv & 2) ? 1 : 0, &from, &dir,
                                              1.0f);
                short yaw = 0x4000 - iatan2(target.x - from.x, target.y - from.y);
                short turn = yaw - heading;
                if (turn > 1000)
                    yaw = heading + 1000;
                else if (turn < -1000)
                    yaw = heading - 1000;
                float speed = 400.0f;
                yaw = yaw + (int)(eRand() % 1800) - 900;
                Point3 vel(icos(yaw) * speed, isin(yaw) * speed, (int)(eRand() % 60) - 30);
                char name[0x40];
                sprintf(name, D_00477628, (eRand() & 3) + 1);
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486090, name), this, 1.0f);
                if (f3C0 == 0) {
                    f3C8 = 0;
                    switch ((int)fD0) {
                    case 1:
                        new (blockAlloc(sizeof(ColdArrowProjectile))) ColdArrowProjectile(pos + Point3(0.0f, 0.0f, height * 0.5f + 12.0f), yaw, this, (int)worldDifficulty, skills[44]);
                        break;
                    case 2:
                        new (blockAlloc(sizeof(ExplodeArrowProjectile))) ExplodeArrowProjectile(pos + Point3(0.0f, 0.0f, height * 0.5f + 12.0f), yaw, this, (int)worldDifficulty, skills[47]);
                        break;
                    case 3:
                        new (blockAlloc(sizeof(FireArrowProjectile))) FireArrowProjectile(pos + Point3(0.0f, 0.0f, height * 0.5f + 12.0f), yaw, this, (int)worldDifficulty, skills[43]);
                        break;
                    case 4:
                        new (blockAlloc(sizeof(PoisonArrowProjectile))) PoisonArrowProjectile(pos + Point3(0.0f, 0.0f, height * 0.5f + 12.0f), yaw, this, (int)worldDifficulty, skills[45]);
                        break;
                    case 5: {
                        int count = ((ArrowSkill *)skills[46])->getPower(2, (int)worldDifficulty);
                        short a = yaw - (int)(count * 0.5f * 500.0f);
                        for (int i = 0; i < count; i++) {
                            new (blockAlloc(sizeof(MultiFireProjectile)))
                                MultiFireProjectile(pos + Point3(0.0f, 0.0f, height * 0.5f + 12.0f), a, this, (int)worldDifficulty, skills[46]);
                            a += 1000;
                        }
                        break;
                    }
                    default:
                        new (blockAlloc(sizeof(MissileWeapon))) MissileWeapon(0, (_modelHeader *)item::globalItem[0].resource0,
                                                                              (_texture *)item::globalItem[0].resource1, from, vel, yaw - 0x4000,
                                                                              this, 0, 0, statA, statB / 2, 0, 0, statC, 4, 0);
                        break;
                    }
                } else {
                    if (adv & 1)
                        f3C8 = 0;
                    if (adv & 2)
                        f3C4 = 0;
                    MissileWeapon *m = new (blockAlloc(sizeof(MissileWeapon)))
                        MissileWeapon(0, (_modelHeader *)resources[54].anim, (_texture *)resources[55].anim, from, vel, yaw - 0x4000, this, 0, 0,
                                      statA, statB / 2, 0, 0, statC, 4, 0);
                    if (m) {
                        m->fFA = 3000;
                        m->fFE = 2;
                    }
                }
            }
            if (animation.status & 8)
                turnToFace(0, target);
        }
        if (!(animation.status & 8)) {
            if (f3C0 == 0 && alternateEnemyInZone(0.0f, 80.0f, 0, 0x7FFF))
                setState(7);
            f100 = f100 - 1;
        }
        if (f100 <= 0)
            setState(3);
        break;
    case 8:
        if (!(animation.status & 0x10))
            setState(3);
        break;
    case 9:
        if (stunEnd < stunStart)
            setState(3);
        break;
    case 10:
        if (animation.status & 0x80)
            objectRemoveFromRunList(this);
        if ((adv & 0x10) && !(flags & 2)) {
            Point3 at = pos;
            floorAdd(at, eRand(), (int)(eRand() % 10 + 20), 0, 1);
        }
        break;
    }
}

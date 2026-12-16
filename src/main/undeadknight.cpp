// Unit main/UndeadKnight.
#include "creature.h"
#include "list.h"

// Links the knight to its horse (the list at 0x3C0, one way) and sets bit 0 of its flags.
void UndeadKnight::setHorse(Nightmare *horse)
{
    ListHead *list = (ListHead *)((char *)this + 0x3C0);
    listDestroy(list);
    listOnewayLink(list, (ListHead *)horse, horse);
    flags |= 1;
}

void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float scale);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws the knight, moved back by the offset of attachment 9 while it rides, then its weapon and its shield.
void UndeadKnight::msg_draw()
{
    _drawRecord *rec;
    if (horse.first) {
        Point3 held;
        Point3 offset;
        char dir[0x20];
        Point3 *off = &offset;
        Point3 *p = &pos;
        *p = held;
        heading = 0;
        Point3 origin(0.0f, 0.0f, 0.0f);
        modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, origin, 0, (AnimationState *)&animation, 9,
                                  off, (Point3 *)dir, speedScale);
        p->x -= off->x;
        p->y -= off->y;
        p->z -= off->z;
        rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    } else {
        rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    }
    if (hasWeapon)
        modelDrawAttachment((_modelHeader *)resources[22].anim, (_texture *)resources[23].anim, 0, (_modelHeader *)resources[1].anim,
                            rec, -1, -1, 0);
    if (hasShield)
        modelDrawAttachment((_modelHeader *)resources[24].anim, (_texture *)resources[25].anim, 0, (_modelHeader *)resources[1].anim,
                            rec, -1, -1, 0);
}

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);

extern "C" int sprintf(char *dst, const char *fmt, ...);
void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);

// The trigger puts the knight on the boss meter and starts the boss music, one of four tracks.
void UndeadKnight::msg_trigger(int id)
{
    char name[32];
    strcpy(bossMeterName, "UndeadKnight");
    bossMeterCurrent = (int)hitPoints;
    soundResetStream(0);
    sprintf(name, "mx_boss_generic%d_l.vag", (eRand() & 3) + 1);
    soundStartMusic(name, 0x103);
}

// The meter follows its hit points.
void UndeadKnight::msg_hurt(float damage, GameObject *from, int kind)
{
    Creature::msg_hurt(damage, from, kind);
    strcpy(bossMeterName, "UndeadKnight");
    bossMeterCurrent = (int)hitPoints;
}

#ifdef NONMATCHING
extern GameObject::resourceMap udkResourceMap[];
void objectAddToSlowRunList(GameObject *o);

// Draft (NONMATCHING, 156/191 aligned, 0x308 vs 0x304): retail zeroes 0x3C0 and 0x3C4 right after the vtable store, before the
// attribute reset loop of `attack`; ours stores 0x3C0 in the body (ListHead has no constructor to run there), and the flags and
// literal loads are scheduled differently. The `attack` member is declared under NONMATCHING only: it changes other functions.
// The knight starts without a horse, with a weapon and a shield, and rides in animation 10.
UndeadKnight::UndeadKnight(Point3 at, short h, char **tags) : Creature(at, h, udkResourceMap, 10.0f, tags), f3C4(0)
{
    horse.first = 0;
    c28 = 0x14;
    fAC = 1;
    turnSpeed = 1.2f;
    radius = 20.0f;
    createdFrame = frameNm;
    flags64 |= 0x2020020000LL;
    hasShield = 1;
    f58[0] = -0.2f;
    speedScale = 1.3f;
    hasWeapon = 1;
    f58[3] = 1.0f;
    f58[2] = 1.0f;
    f58[4] = 0.3f;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    setParameters(24.0f, 1.4f, 1.95f, 4.2f, 10.5f, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[10].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, 0.2f, 1, 0.6f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.2f, 1, 0.6f, 2, 1.0f, 2, 0.0f, 0);
    setAnimEventFlags(5, 0.3f, 4, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.3f, 1, 0.8f, 1, 1.6f, 4, 0.0f, 0);
    setAnimEventFlags(0xE, 0.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 2.0f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
#endif

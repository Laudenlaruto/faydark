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

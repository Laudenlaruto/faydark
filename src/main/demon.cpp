// Unit main/Demon.
#include "creature.h"
#include "gameobject.h"
#include "demon.h"
#include "soul.h"

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws the demon, and the attachment model of its attack variant (when it has one) on top.
void Demon::msg_draw()
{
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (attackVariant)
        modelDrawAttachment((_modelHeader *)resources[attackVariant].anim, (_texture *)resources[attackVariant + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}

// Writes the word at 0xD0 (the attack variant) after the creature's own state.
int Demon::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = (int)fD0;
    buf += 4;
    return buf - start;
}

// Reads the saved attack variant and sets up the attacks that go with it.
int Demon::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    fD0 = *(GameObject **)(buf - 4);
    initAttackVariant();
    return buf - start;
}

// Everything is its enemy as for any creature, and the souls that are still free as well.
int Demon::isEnemy(GameObject *other)
{
    int r = Creature::isEnemy(other);
    if (!r && other && typeid(*other) == typeid(Soul) && !(other->flags & 8))
        r = 3;
    return r;
}

void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float scale);
void *blockAlloc(int size);

// The demon lets go of its weapon: the attachment model of its attack variant falls from where it was held, as a physical
// prop (and the demon is then drawn without it).
void Demon::dropWeapon()
{
    if (attackVariant) {
        Point3 held = pos;
        Point3 dir;
        modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, heading - 0x4001, &animation, 0, &held, &dir, 1.0f);
        PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
        if (prop)
            new (prop) PhProp(held, (char *)resources[0].id, (char *)resources[attackVariant].id,
                              (char *)resources[attackVariant + 1].id, 1, 0x4001, 0, 1.0f);
    }
    attackVariant = 0;
}

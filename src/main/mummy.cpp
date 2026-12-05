// Unit main/Mummy.
#include "monsters.h"
#include "gameobject.h"

#ifdef NONMATCHING
// Matches (75/76 -> all) once Mummy (monsters.h) declares `char fxState[0x408 - 0x3C8]; item::description attack;
// void msg_draw();` after `weapon`, and this file includes "fx.h"; but that declaration changes the data the build emits
// (the image comes out 3880 bytes short before atanhi), so it is not listed.
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);
void modelSetRelightAttachment(Point3 at);

// Draws it (the weapon effect of its attacks first while it has a weapon), and the weapon on top, lit by its surroundings.
void Mummy::msg_draw()
{
    if (weapon)
        fxRunWeapon(&attack, (_modelHeader *)resources[weapon].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, 1.0f, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (weapon) {
        modelSetRelightAttachment(pos);
        lightSetAmbientOffset((short *)((char *)this + 0x420));
        modelDrawAttachment((_modelHeader *)resources[weapon].anim, (_texture *)resources[weapon + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
        lightResetOptionalParams();
        modelResetOptionalParams();
    }
}
#endif

// Saves its type, its weapon and the field at 0xD0 after the creature's part.
int Mummy::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = type;
    buf += 4;
    *(int *)buf = weapon;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and sets its type again; a mummy in state 10 comes back without a weapon.
int Mummy::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    type = *(int *)(buf - 4);
    buf += 4;
    weapon = *(int *)(buf - 4);
    buf += 4;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    if (state == 10)
        weapon = 0;
    return buf - start;
}

void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float scale);

// Drops its weapon as a physical prop at the hand and has none afterwards.
void Mummy::dropWeapon()
{
    Point3 held = pos;
    Point3 dir;
    modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, heading - 0x4000, &animation, 0, &held, &dir, 1.0f);
    PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
    if (prop)
        new (prop) PhProp(held, (char *)resources[0].id, (char *)resources[weapon].id, (char *)resources[weapon + 1].id, 1, 0x4101, 0,
                          1.0f);
    weapon = 0;
}

// Runs its spells at the position of the hand.
void Mummy::runSpells(Point3 p)
{
    Point3 held;
    modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, heading, &animation, 0, &held, 0, 1.0f);
    for (ListSafeIterator it(&spells, 0); it.back; it.next()) {
        Spell *s = (Spell *)it.back->object;
        if (s)
            s->run(held, heading);
    }
}

// Picks the weapon of its type (types 0 and 2: 0x2C, 1 and 3: 0x30, 4: 0x2E, 5: 0x32).
void Mummy::setWeapon()
{
    switch (type) {
    case 0:
    case 2:
        weapon = 0x2C;
        break;
    case 1:
    case 3:
        weapon = 0x30;
        break;
    case 4:
        weapon = 0x2E;
        break;
    case 5:
        weapon = 0x32;
        break;
    }
}

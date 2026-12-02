// Unit main/Froglock.
#include "monsters.h"
#include "fx.h"

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it (the weapon effect of its attacks first while f3C0 is set), and the attachment of f3C0 on top.
void Froglock::msg_draw()
{
    if (f3C0)
        fxRunWeapon(&attack, (_modelHeader *)resources[f3C0].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, 1.0f, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3C0)
        modelDrawAttachment((_modelHeader *)resources[f3C0].anim, (_texture *)resources[f3C0 + 2].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}

// Writes the words at 0x3C0 and 0xD0 after the creature's own state.
int Froglock::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3C0;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and picks the attack variant again; a froglock that was in state 10 comes back with f3C0 cleared.
int Froglock::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    int v = *(int *)(buf - 4);
    buf += 4;
    f3C0 = v;
    *(int *)&fD0 = *(int *)(buf - 4);
    initAttackVariant();
    if (state == 10)
        f3C0 = 0;
    return buf - start;
}

// 1 while it is in the water: not yet out of it (f450 clear) with the dust off (quiet set), or f452 set with f451 clear.
int Froglock::bCrossingWater()
{
    if (f450 == 0 && quiet != 0)
        return 1;
    if (f452 != 0 && f451 == 0)
        return 1;
    return 0;
}

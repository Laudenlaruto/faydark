// main/FemaleDarkElf
#include "monsters.h"
#include "fx.h"

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it (the weapon effect of its attacks first while f3C4 is set), then the weapon of f3C4 and the one of f450 on top.
void FemaleDarkElf::msg_draw()
{
    if (f3C4)
        fxRunWeapon(&attack, (_modelHeader *)resources[f3C4].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, 1.0f, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3C4)
        modelDrawAttachment((_modelHeader *)resources[f3C4].anim, (_texture *)resources[f3C4 + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f450)
        modelDrawAttachment((_modelHeader *)resources[f450].anim, (_texture *)resources[f450 + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}

// Reads the creature, then the elf's own words, and sets its type again.
int FemaleDarkElf::msg_load(char *buf)
{
    char *start = buf;
    int t, a;
    buf += Creature::msg_load(buf);
    buf += 4;
    a = *(int *)(buf - 4);
    buf += 4;
    f3C0 = a;
    f3C4 = *(int *)(buf - 4);
    buf += 4;
    t = *(int *)(buf - 4);
    buf += 4;
    f450 = t;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    return buf - start;
}

// Saves the creature, then the elf's own words.
int FemaleDarkElf::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3C0;
    buf += 4;
    *(int *)buf = f3C4;
    buf += 4;
    *(int *)buf = f450;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

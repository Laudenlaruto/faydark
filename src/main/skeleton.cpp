// Unit main/Skeleton.
#include "monsters.h"
#include "fx.h"

extern GameObject::resourceMap skeletonResMap[];    // the weapon, shield and helmet models of the skeletons

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it (the weapon effect of its attacks first while f3D0 is set), then its weapon (f3D0), shield (f460) and, when f464
// is set, the helmet (entry 81) on top; each model's texture is the entry after it.
void Skeleton::msg_draw()
{
    if (f3D0)
        fxRunWeapon(&attack, (_modelHeader *)skeletonResMap[f3D0].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, 1.0f, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3D0)
        modelDrawAttachment((_modelHeader *)skeletonResMap[f3D0].anim, (_texture *)skeletonResMap[f3D0 + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f460)
        modelDrawAttachment((_modelHeader *)skeletonResMap[f460].anim, (_texture *)skeletonResMap[f460 + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f464)
        modelDrawAttachment((_modelHeader *)skeletonResMap[81].anim, (_texture *)skeletonResMap[82].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}

// Saves what the skeleton keeps beyond the creature: f3C8, f3D0, f460 and fD0.
int Skeleton::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3C8;
    buf += 4;
    *(int *)buf = f3D0;
    buf += 4;
    *(int *)buf = f460;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and sets its type again; a skeleton in state 10 comes back with f464 cleared.
int Skeleton::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    f3C8 = *(int *)(buf - 4);
    buf += 4;
    f3D0 = *(int *)(buf - 4);
    buf += 4;
    f460 = *(int *)(buf - 4);
    buf += 4;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    if (state == 10)
        f464 = 0;
    return buf - start;
}

// Draws it (the weapon effect of its attacks first while it carries its sword), then the sword on top.
void Skelight::msg_draw()
{
    if (f3C0)
        fxRunWeapon(&attack, (_modelHeader *)lumpFindResource("equipmnt.lmp", "long_sword1.vif"), (fxWeaponState *)fxState, pos,
                    heading, (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, 1.0f, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3C0) {
        _modelHeader *sword = (_modelHeader *)lumpFindResource("equipmnt.lmp", "long_sword1.vif");
        modelDrawAttachment(sword, (_texture *)lumpFindResource("equipmnt.lmp", "long_sword1.tex"), 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    }
}

// Hurt by anything but another skeleton.
void Skeleton::msg_hurt(float damage, GameObject *from, int kind)
{
    if (from && typeid(*from) != typeid(Skeleton))
        Creature::msg_hurt(damage, from, kind);
}

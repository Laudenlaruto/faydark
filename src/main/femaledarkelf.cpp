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

int iatan2(float y, float x);

// With its weapon up (f450), an elf walking or running (state 3 or 5) turns to fight (state 14) at an alert of kind 2 from
// within about 55 degrees of the way it faces.
void FemaleDarkElf::msg_alert(int kind, float radius, Point3 where, GameObject *who)
{
    if (kind == 2) {
        if (f450 != 0) {
            if (state == 3 || state == 5) {
                if (who) {
                    int r = iatan2(who->pos.y - pos.y, who->pos.x - pos.x);
                    if ((unsigned)(r - heading + 0x270F) < 0x4E1F)
                        setState(14);
                }
            }
        }
    }
}

#ifdef NONMATCHING
#include "player.h"

static inline void elfAttack(FemaleDarkElf *o, item::description *d, int skill, int type, float scale)
{
    int base = ((SkillHead *)skills[skill])->getPower(0, (int)worldDifficulty);
    float range = (float)base * scale;
    int spread = base + (int)(range * ((float)(int)o->eRand() * 0.0000152587890625f));
    short *q = &d->attributes[0].v2;
    short *t = &d->attributes[0].type;
    int n = 0;
    do {
        short cur = *t;
        if (cur == -1 || cur == type) {
            *t = type;
            *q = 0;
            q[-2] = base;
            q[-1] = spread;
            break;
        }
        n++;
        q += 4;
        t += 4;
    } while (n < 4);
}

// NONMATCHING: draft of the type setup (155/214 aligned, size 0x364 vs 0x360: gcc hoists the shared 0.2 into $f21 and grows
// the frame to 0x40, retail loads one literal per case after the skill call): its parameters by f3C0 (1 is the archer), the attack list
// cleared, then the variant in fD0 (1..3) puts one attribute in the first free or matching slot, its power taken from a skill
// and spread randomly by 20%.
void FemaleDarkElf::initType(bool flag)
{
    glowType = 0;
    if (f3C0 == 1) {
        setParameters(1.0f, 1.2f, 1.0f, 1.0f, 1.0f, !flag);
        glowType = 6;
    } else {
        setParameters(1.4f, 1.2f, 1.0f, 1.0f, 1.0f, !flag);
    }
    item::description *d = &attack;
    for (int i = 3; i >= 0; i--)
        d->attributes[i].type = -1;
    switch (*(int *)&fD0) {
    case 1:
        elfAttack(this, d, 26, 0x17, 0.2f);
        glowType = 4;
        break;
    case 2:
        elfAttack(this, d, 14, 0x16, 0.2f);
        glowType = 3;
        break;
    case 3:
        elfAttack(this, d, 25, 0x26, 0.2f);
        glowType = 7;
        break;
    }
}
#endif

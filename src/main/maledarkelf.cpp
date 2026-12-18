// main/MaleDarkElf
#include "monsters.h"
#include "fx.h"

void MaleDarkElf::initMiniboss() { miniboss = (eRand() & 0xF) + 1; }

// Saves the creature, then the elf's own words.
int MaleDarkElf::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3C0;
    buf += 4;
    *(int *)buf = f3C4;
    buf += 4;
    *(int *)buf = f3C8;
    buf += 4;
    *(int *)buf = f458;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and sets its type again.
int MaleDarkElf::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    int t = *(int *)(buf - 4);
    buf += 4;
    f3C0 = t;
    f3C4 = *(int *)(buf - 4);
    buf += 4;
    f3C8 = *(int *)(buf - 4);
    buf += 4;
    f458 = *(int *)(buf - 4);
    buf += 4;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    return buf - start;
}

int iatan2(float y, float x);

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it (the weapon effect of its attacks first while f3C4 is set), then the weapons of f3C4, f3C8 and f458 on top.
void MaleDarkElf::msg_draw()
{
    if (f3C4)
        fxRunWeapon(&attack, (_modelHeader *)resources[f3C4].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f,
                    state == 6 || state == 13 || state == 14, 0, 1.0f, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3C4)
        modelDrawAttachment((_modelHeader *)resources[f3C4].anim, (_texture *)resources[f3C4 + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f3C8)
        modelDrawAttachment((_modelHeader *)resources[f3C8].anim, (_texture *)resources[f3C8 + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f458)
        modelDrawAttachment((_modelHeader *)resources[f458].anim, (_texture *)resources[f458 + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}

// With its weapon up (f458), an elf walking or running (state 3 or 5) turns to fight (state 16) at an alert of kind 2 from
// within about 55 degrees of the way it faces.
void MaleDarkElf::msg_alert(int kind, float radius, Point3 where, GameObject *who)
{
    if (kind == 2) {
        if (f458 != 0) {
            if (state == 3 || state == 5) {
                if (who) {
                    int r = iatan2(who->pos.y - pos.y, who->pos.x - pos.x);
                    if ((unsigned)(r - heading + 0x270F) < 0x4E1F)
                        setState(16);
                }
            }
        }
    }
}

#ifdef NONMATCHING
#include "player.h"

static inline void elfAttack(MaleDarkElf *o, item::description *d, int skill, int type)
{
    int base = ((SkillHead *)skills[skill])->getPower(0, (int)worldDifficulty);
    float range = (float)base * 0.2f;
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

// NONMATCHING: draft of the type setup (273/331 aligned, size 0x518 vs 0x538; the shared 0.2 is hoisted, retail has one
// literal per case): the kind in f3C0 and the variant in fD0 (1..5) pick one
// attack attribute (power from a skill, spread randomly by 20%) and a glow; chunkSet picks the armour flag in flags64.
void MaleDarkElf::initType(bool flag)
{
    setParameters(1.4f, 1.2f, 1.0f, 1.0f, 1.0f, !flag);
    glowType = 0;
    if (f3C0 == 5)
        *(float *)((char *)this + 0x60) = 0.2f;
    item::description *d = &attack;
    for (int i = 3; i >= 0; i--)
        d->attributes[i].type = -1;
    switch ((int)fD0) {
    case 1:
        if (f3C0 == 0) {
            glowType = 3;
        } else {
            elfAttack(this, d, 26, 0x17);
            glowType = 4;
        }
        break;
    case 2:
        glowType = f3C0 ? 8 : 2;
        break;
    case 3:
        if (f3C0 == 0) {
            glowType = 2;
        } else {
            fD4 = 1;
            glowType = 8;
        }
        break;
    case 4:
        if (f3C0 == 0) {
            glowType = 4;
        } else if (f3C0 == 1) {
            elfAttack(this, d, 14, 0x16);
            glowType = 3;
        } else if (f3C0 == 2) {
            elfAttack(this, d, 12, 0x18);
            glowType = 1;
        } else if (f3C0 == 3) {
            elfAttack(this, d, 13, 0x15);
            glowType = 2;
        }
        break;
    case 5:
        if (f3C0 == 0)
            glowType = 8;
        break;
    }
    flags64 &= ~(0x36LL << 32);
    if (chunkSet & 0x4112E6B)
        flags64 |= 0x8000LL << 21;
    else if (chunkSet & 0xD100)
        flags64 |= 0x8000LL << 22;
    else if (chunkSet & 0x1A00014)
        flags64 |= 0x8000LL << 19;
    else
        flags64 |= 0x8000LL << 18;
}
#endif

extern GameObject::resourceMap mDarkElfResourceMap[];
extern const char D_00477568[]; // "maledarkelfarcher"
extern const char D_00477580[]; // "maledarkelfspear"
extern const char D_00477598[]; // "maledarkelfsoldier"
extern const char D_004775B0[]; // "maledarkelfknight"
extern const char D_004775C8[]; // "maledarkelfstar"
extern const char D_004775D8[]; // "maledarkelfassassin"
int strticmp(const char *a, const char *b);
void objectAddToSlowRunList(GameObject *o);

#ifdef NONMATCHING
// NONMATCHING: 461/491 aligned, size 0x7a8 vs 0x7b8: the item::description loop order (see FemaleDarkElf::FemaleDarkElf) and
// the layout of the jump table cases (retail shares more of the tail). The six kinds (f3C0 0..5: archer, spear, soldier, knight, star, assassin) are named
// or random; each picks its chunk set, f3C4/f3C8/f458 and sometimes a variant in fD0.
MaleDarkElf::MaleDarkElf(Point3 pos, short heading, char **tags, char *kind)
    : Creature(pos, heading, mDarkElfResourceMap, 10.0f, tags)
{
    c28 = 0x14;
    turnSpeed = 1.2f;
    radius = 15.0f;
    createdFrame = frameNm;
    fAC = 9;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    f3C0 = eRand() % 6;
    if (!strticmp(kind, D_00477568))
        f3C0 = 0;
    else if (!strticmp(kind, D_00477580))
        f3C0 = 1;
    else if (!strticmp(kind, D_00477598))
        f3C0 = 2;
    else if (!strticmp(kind, D_004775B0))
        f3C0 = 3;
    else if (!strticmp(kind, D_004775C8))
        f3C0 = 4;
    else if (!strticmp(kind, D_004775D8))
        f3C0 = 5;
    chunkSet = 0;
    f3C4 = 0;
    f3C8 = 0;
    f458 = 0;
    fD0 = 0;
    switch (f3C0) {
    case 0:
        chunkSet = (1 << (eRand() & 3)) | 0x8000000;
        f3C4 = 0x40;
        if ((float)(int)eRand() * 0.0000152587890625f < 0.1f)
            *(int *)&fD0 = eRand() % 5 + 1;
        break;
    case 1:
        chunkSet = 1 << (eRand() % 6 + 4);
        f3C4 = 0x34;
        if ((float)(int)eRand() * 0.0000152587890625f < 0.1f)
            *(int *)&fD0 = eRand() % 3 + 1;
        break;
    case 2:
        chunkSet = 1 << (eRand() % 5 + 0x10);
        f3C4 = 0x3E;
        f458 = eRand() % 3 * 2 + 0x2E;
        if ((float)(int)eRand() * 0.0000152587890625f < 0.1f)
            *(int *)&fD0 = (eRand() & 3) + 1;
        break;
    case 3:
        chunkSet = 1 << (eRand() % 6 + 0xA);
        f3C4 = 0x3A;
        if ((float)(int)eRand() * 0.0000152587890625f < 0.1f)
            *(int *)&fD0 = eRand() % 3 + 1;
        break;
    case 4:
        f3C4 = 0x36;
        f3C8 = 0x38;
        chunkSet = 1 << (eRand() % 6 + 0x15);
        break;
    case 5:
        f3C4 = 0x3E;
        f3C8 = 0x3C;
        chunkSet = 1 << (eRand() % 6 + 0x15);
        if ((float)(int)eRand() * 0.0000152587890625f < 0.1f)
            *(int *)&fD0 = eRand() % 3 + 1;
        break;
    }
    initType(0);
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    animInitState(&animation);
    setState(0);
    objectAddToSlowRunList(this);
    setAnimEventFlags(0x13, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x14, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x15, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xD, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xE, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xF, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x1C, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x1D, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x22, 0.2f, 1, 1.1f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xB, 0.5f, 2, 0.6f, 4, 1.0f, 1, 0.0f, 0);
    setAnimEventFlags(0xC, 0.2f, 2, 0.6f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(3, 0.1f, 1, 0.2f, 1, 0.4f, 1, 0.0f, 0);
    setAnimEventFlags(4, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x26, 1.0f, 0x10, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x28, 1.0f, 0x10, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x2A, 1.0f, 0x10, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x2C, 1.0f, 0x10, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
#endif

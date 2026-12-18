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

extern GameObject::resourceMap femDarkElfResourceMap[];
extern const char D_004770D0[]; // "femaledarkelfsoldier"
extern const char D_004770E8[]; // "femaledarkelfnecro"
int strticmp(const char *a, const char *b);
void objectAddToSlowRunList(GameObject *o);
void animAdd(AnimationState *a, AnimationHeader *h, int mode);

#ifdef NONMATCHING
// NONMATCHING: 282/287 aligned, same size 0x488: only the item::description member constructor's loop differs (retail loads
// the counter 3 before the -1 and keeps them in v1/a0, we load -1 first; same in Mummy::Mummy). The soldier and necromancer
// kinds are named (the others are random): f3C0 1 is the necromancer, with one of 4 chunk sets; the others pick a chunk set
// from 14, f3C4 and f450 (saved fields) and sometimes a variant in fD0.
FemaleDarkElf::FemaleDarkElf(Point3 pos, short heading, char **tags, char *kind)
    : Creature(pos, heading, femDarkElfResourceMap, 10.0f, tags)
{
    c28 = 25;
    turnSpeed = 1.2f;
    radius = 15.0f;
    createdFrame = frameNm;
    fAC = 9;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    f3C0 = eRand() & 1;
    if (!strticmp(kind, D_004770D0))
        f3C0 = 0;
    else if (!strticmp(kind, D_004770E8))
        f3C0 = 1;
    fD0 = 0;
    f3C4 = 0;
    f450 = 0;
    chunkSet = 0;
    if (f3C0 == 1) {
        chunkSet = 1 << (eRand() & 3);
    } else {
        chunkSet = 1 << (eRand() % 14 + 4);
        f3C4 = (eRand() & 2) + 0x1D;
        f450 = eRand() % 3 * 2 + 0x21;
        if ((float)(int)eRand() * 0.0000152587890625f < 0.1f)
            *(int *)&fD0 = eRand() % 3 + 1;
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    flags64 |= 0x800000000LL;
    initType(0);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[26].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(0x12, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x13, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x14, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x15, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 1.0f, 0x10, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 1.0f, 0x10, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 1.0f, 0x10, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xA, 1.0f, 0x10, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xD, 0.2f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xE, 0.2f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
#endif

void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void animAddToEnd(AnimationState *a, AnimationHeader *h, int mode);
void animGlobalSync(AnimationState *a);
void objectAddToRunList(GameObject *o);
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float scale);
void *blockAlloc(int size);

#ifdef NONMATCHING
// NONMATCHING: 455/458 aligned, same size 0x728: in state 15 the scheduler stores the glow shorts in another order than
// retail (retail: r, a, g2, b2, pad, newState, g, b, r2; the source order does not change ours).
// The elf's states: 0 idle, 1 wander, 3 walk (the necromancer, f3C0 1, has its own), 5, 9, 7 and 14 transitions, 6 and 13
// attacks (a random one of 4 or 2), 8 hurt (an animation chosen by the kind of damage, waiting for the current move), 10
// dying (drops treasure and the weapons it holds), 15 the soul it becomes (its weapons chosen again). Other states are taken
// as they are.
void FemaleDarkElf::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    flags64 &= ~0x200LL;
    switch (newState) {
    case 15:
        flags &= ~9;
        if (!f3C0) {
            f3C4 = (eRand() & 2) + 0x1D;
            f450 = eRand() % 3 * 2 + 0x21;
        }
        flags64 |= 0x100000000LL;
        initType(0);
        objectAddToRunList(this);
        glow.r = 0;
        glow.a = 0x32;
        glow.g2 = 0x80;
        glow.b2 = 0xFF;
        glow.pad = 0x96;
        newState = 0;
        glow.g = 0x80;
        glow.b = 0xFF;
        glow.r2 = 0;
        break;
    case 0:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[26].anim, 0.1f, 3);
        f100 = (GameObject *)(stunStart + 0xB4);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[28].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 7:
        resetRouting();
        animAddTransitionTo(&animation, (AnimationHeader *)resources[17].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        f100 = (GameObject *)(stunStart + 0x78);
        break;
    case 3:
        resetRouting();
        if (f3C0 == 1)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[28].anim, 0.1f, 0x803);
        else
            animAddTransitionTo(&animation, (AnimationHeader *)resources[27].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 5:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[22].anim, 0.1f, 3);
        break;
    case 14:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[22].anim, 0.1f, 3);
        f100 = (GameObject *)(stunStart + 0x78);
        flags64 |= 0x200;
        break;
    case 6:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[22].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[18 + (eRand() & 3)].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 60);
        break;
    case 13:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[13 + (eRand() & 1)].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 60 + 120);
        break;
    case 8:
        if (state == 9) {
            newState = state;
        } else if (hurtFlags & 0x380000) {
            int k = (eRand() & 3) * 2 + 4;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[k].anim, 0.1f, 0x14);
            animAddToEnd(&animation, (AnimationHeader *)resources[k + 1].anim, 0x24);
            animAddToEnd(&animation, (AnimationHeader *)resources[26].anim, 2);
        } else if (flags64 & 0x200) {
            animAddOneShot(&animation, (AnimationHeader *)resources[23].anim, 0.1f, 0.1f, 0x10);
        } else if (f3C0 == 1) {
            animAddOneShot(&animation, (AnimationHeader *)resources[15].anim, 0.1f, 0.1f, 0x10);
        } else {
            animAddOneShot(&animation, (AnimationHeader *)resources[25].anim, 0.1f, 0.1f, 0x10);
        }
        break;
    case 9:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[26].anim, 0.1f, 3);
        break;
    case 10:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[4 + (eRand() & 3) * 2].anim, 0.1f, 6);
        if (!(flags64 & 0x100000000LL))
            dropTreasure(pos, heading, 36.0f, 2.0f, 1.8f, 0.6f, 2.0f, 0.25f, 0);
        if (!(flags & 2)) {
            if (f3C4) {
                Point3 held = pos;
                Point3 dir;
                modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, (short)(heading - 0x4000), &animation, 0, &held,
                                          &dir, 1.0f);
                PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
                if (prop)
                    new (prop) PhProp(held, (char *)resources[0].id, (char *)resources[f3C4].id, (char *)resources[f3C4 + 1].id, 1,
                                      0x4101, 0, speedScale);
                f3C4 = 0;
            }
            if (f450) {
                Point3 held = pos;
                Point3 dir;
                modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, (short)(heading - 0x4000), &animation, 1, &held,
                                          &dir, 1.0f);
                PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
                if (prop)
                    new (prop) PhProp(held, (char *)resources[0].id, (char *)resources[f450].id, (char *)resources[f450 + 1].id, 1,
                                      0x4101, 0, speedScale);
                f450 = 0;
            }
        }
        vfnC0();
        break;
    }
    state = newState;
}
#endif

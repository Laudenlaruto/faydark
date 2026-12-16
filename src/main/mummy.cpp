// Unit main/Mummy.
#include "monsters.h"
#include "gameobject.h"
#include "fx.h"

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

#ifdef NONMATCHING
#include "player.h"

static inline void mummyAttack(Mummy *o, item::description *d, int skill, int type)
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

// Draft, 259/296 aligned (0x494 vs 0x4ac): the parameters per type, the attribute reset and the variant switch agree. Left: the
// attribute walk (same shape as Orc::initType's) keeps &type in v1 and &v2 in a0 where retail has them the other way round, and
// retail's two `li` before the reset loop are swapped.
// Sets the parameters of its type (0-5), then the attack its variant (fD0) gives it.
void Mummy::initType(bool flag)
{
    glowType = 0;
    switch (type) {
    case 0:
        setParameters(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, !flag);
        f58[0] = -0.2f;
        f58[3] = 0.5f;
        f58[2] = 0.3f;
        break;
    case 2:
        setParameters(1.2f, 1.2f, 1.2f, 1.2f, 1.2f, !flag);
        f58[0] = -0.2f;
        f58[3] = 0.5f;
        f58[2] = 0.3f;
        break;
    case 1:
        setParameters(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, !flag);
        f58[0] = -0.2f;
        f58[3] = 0.5f;
        f58[2] = 0.3f;
        f58[4] = 0.2f;
        glowType = 6;
        break;
    case 3:
        setParameters(0.8f, 1.0f, 1.0f, 1.0f, 1.0f, !flag);
        f58[0] = -0.2f;
        f58[3] = 0.5f;
        f58[2] = 0.3f;
        f58[4] = 0.2f;
        glowType = 6;
        break;
    case 4:
        setParameters(1.5f, 1.3f, 1.4f, 1.2f, 1.3f, !flag);
        f58[0] = -0.2f;
        f58[3] = 0.5f;
        f58[2] = 0.3f;
        break;
    case 5:
        setParameters(1.3f, 1.0f, 1.0f, 1.2f, 1.2f, !flag);
        f58[0] = -0.2f;
        f58[3] = 0.5f;
        f58[2] = 0.3f;
        f58[4] = 0.2f;
        glowType = 6;
        break;
    }
    item::description *d = &attack;
    for (int i = 3; i >= 0; i--)
        d->attributes[i].type = -1;
    switch ((int)fD0) {
    case 1:
        mummyAttack(this, d, 25, 0x26);
        glowType = 7;
        break;
    case 2:
        if (type == 2) {
            mummyAttack(this, d, 14, 0x16);
            glowType = 3;
        } else {
            mummyAttack(this, d, 13, 0x15);
            glowType = 2;
        }
        break;
    case 3:
        glowType = 8;
        break;
    case 4:
        fD4 = 1;
        glowType = 8;
        break;
    }
}
#endif

#ifdef NONMATCHING
extern GameObject::resourceMap mummyResourceMap[];
extern const char D_00472C10[]; // "mummytemplesoldier"
extern const char D_00472C28[]; // "mummytso"
extern const char D_00472C38[]; // "mummydesertshaman"
extern const char D_00472C50[]; // "mummydsh"
extern const char D_00472C60[]; // "mummytempleshaman"
extern const char D_00472C78[]; // "mummytsh"
extern const char D_00472C88[]; // "mummyelitesoldier"
extern const char D_00472CA0[]; // "mummyeso"
extern const char D_00472CB0[]; // "mummyeliteshaman"
extern const char D_00472CC8[]; // "mummyesh"
int strticmp(const char *a, const char *b);
void objectAddToSlowRunList(GameObject *o);

// Draft, 376/397 aligned (0x638 vs 0x640): left are the li order of the attribute reset loop (item::description ctor), the
// 1.2f turnSpeed literal that retail has as its own pool entry (D_00481AFC) while ours shares one, and the order of the stores.
// The type is picked from the kind name (soldier 2, desert shaman 1, temple shaman 3, elite soldier 4, elite shaman 5,
// else 0), then the armour flags (fF4) and the variant (fD0) per type; then the weapon, the type, the animation and its events.
Mummy::Mummy(Point3 at, short h, char **tags, char *kind) : Creature(at, h, mummyResourceMap, 10.0f, tags)
{
    c28 = 0x1E;
    turnSpeed = 1.2f;
    radius = 15.0f;
    createdFrame = frameNm;
    active = 0x10;
    flags64 |= 0x400010000LL;
    *(int *)((char *)this + 0xB0) = 0;
    *(int *)((char *)this + 0xC0) = 0;
    *(int *)((char *)this + 0xEC) = 0;
    *(short *)((char *)this + 0x23C) = 0;
    *(int *)((char *)this + 0x450) = 0;
    *(int *)((char *)this + 0x454) = 0;
    *(int *)((char *)this + 0x458) = 0;
    if (!strticmp(kind, D_00472C10) || !strticmp(kind, D_00472C28))
        type = 2;
    else if (!strticmp(kind, D_00472C38) || !strticmp(kind, D_00472C50))
        type = 1;
    else if (!strticmp(kind, D_00472C60) || !strticmp(kind, D_00472C78))
        type = 3;
    else if (!strticmp(kind, D_00472C88) || !strticmp(kind, D_00472CA0))
        type = 4;
    else if (!strticmp(kind, D_00472CB0) || !strticmp(kind, D_00472CC8))
        type = 5;
    else
        type = 0;
    chunkSet = 0;
    switch (type) {
    case 0:
        chunkSet = 1 << (eRand() % 3);
        if ((float)(int)eRand() * (1.0f / 65536.0f) < 0.1f)
            *(int *)&fD0 = (eRand() & 1) + 1;
        break;
    case 1:
        chunkSet = 1 << ((eRand() & 3) + 4);
        if ((float)(int)eRand() * (1.0f / 65536.0f) < 0.1f)
            *(int *)&fD0 = (eRand() & 1) + 1;
        break;
    case 2:
        chunkSet = 8;
        break;
    case 3:
        chunkSet = 0x100;
        break;
    case 4:
        chunkSet = 1 << ((eRand() & 1) + 9);
        if ((float)(int)eRand() * (1.0f / 65536.0f) < 0.1f)
            *(int *)&fD0 = (eRand() & 3) + 1;
        break;
    case 5:
        chunkSet = 0x800;
        break;
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    setWeapon();
    initType(0);
    animInitState(&animation);
    setState(0);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.15f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x20, 0.2f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x21, 1.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x22, 0.2f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xE, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xF, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x10, 0.1f, 1, 0.5f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x11, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x12, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x13, 0.1f, 1, 0.5f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x2B, 0.2f, 1, 0.8f, 2, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
#endif

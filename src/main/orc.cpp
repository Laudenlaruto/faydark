// Unit main/Orc.
#include "monsters.h"
#include "list.h"
#include "fx.h"

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);
extern "C" int sprintf(char *dst, const char *fmt, ...);
void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

int iatan2(float y, float x);

// Another orc calling an alert (kind 0) sends an orc still idle or wandering (state 0 or 1) to where; with its shield up
// (f458), an orc walking or running (state 3 or 5) turns to fight (state 16) at an alert of kind 2 from within about 55
// degrees of the way it faces.
void Orc::msg_alert(int kind, float radius, Point3 where, GameObject *who)
{
    if (kind == 0) {
        if (who && typeid(*who) == typeid(Orc) && (unsigned short)state < 2) {
            setState(2);
            wanderTarget = where;
        }
    } else if (kind == 2) {
        if (f458 != 0) {
            if (who) {
                if (state == 3 || state == 5) {
                    int r = iatan2(who->pos.y - pos.y, who->pos.x - pos.x);
                    if ((unsigned)(r - heading + 0x270F) < 0x4E1F)
                        setState(16);
                }
            }
        }
    }
}

// Draws it (the weapon effect of its attacks first while f3CC is set), then its weapon (f3CC), shield (f458) and, in mode 4,
// the helmet and its plume (f464) of the gear table on top; each model's texture is 17 entries after it.
void Orc::msg_draw()
{
    if (f3CC)
        fxRunWeapon(&attack, (_modelHeader *)gear[f3CC].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, speedScale, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3CC)
        modelDrawAttachment((_modelHeader *)gear[f3CC].anim, (_texture *)gear[f3CC + 17].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f458)
        modelDrawAttachment((_modelHeader *)gear[f458].anim, (_texture *)gear[f458 + 17].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f45C == 4) {
        modelDrawAttachment((_modelHeader *)gear[6].anim, (_texture *)gear[23].anim, 0, (_modelHeader *)resources[1].anim,
                            rec, -1, -1, 0);
        if (f464)
            modelDrawAttachment((_modelHeader *)gear[17].anim, (_texture *)gear[34].anim, 0,
                                (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    }
}

// Orc::addCommander (0x22B7C8, takes the first free entry of the static ListHead _3Orc$m_commanderList[20]) is not matched:
// retail walks a pointer (addiu a0,v1,4 at the loop head, entered through `b` to the i < 20 test); the pointer, index and
// `for (; i < 20; i++, p = q + 1)` forms all give gcc's rotated loop (0x54-0x58 bytes against 0x50).

extern "C" int strcmp(const char *a, const char *b);
extern char engineCurrentLevelName[];
extern char D_00485798[];

// Except on one level, the meter follows its hit points.
void SuperOrc::msg_hurt(float damage, GameObject *from, int kind)
{
    Creature::msg_hurt(damage, from, kind);
    if (strcmp(engineCurrentLevelName, D_00485798) != 0) {
        strcpy(bossMeterName, "SuperOrc");
        bossMeterCurrent = (int)hitPoints;
    }
}

// The trigger puts the super orc on the boss meter and starts the boss music, one of four tracks.
void SuperOrc::msg_trigger(int id)
{
    char name[32];
    strcpy(bossMeterName, "SuperOrc");
    bossMeterCurrent = (int)hitPoints;
    soundResetStream(0);
    sprintf(name, "mx_boss_generic%d_l.vag", (eRand() & 3) + 1);
    soundStartMusic(name, 0x103);
}

void modelSetRelightAttachment(Point3 pos);

// Draws it with its weapon trail and, relit with its own ambient offset, its second model.
void SuperOrc::msg_draw()
{
    fxRunWeapon((item::description *)((char *)this + 0x410), (_modelHeader *)resources[15].anim,
                (fxWeaponState *)((char *)this + 0x3CC), pos, heading, (_modelHeader *)resources[1].anim,
                (AnimationState *)&animation, 0.5f, state == 6, 0, speedScale, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    modelSetRelightAttachment(pos);
    lightSetAmbientOffset((short *)((char *)this + 0x428));
    modelDrawAttachment((_modelHeader *)resources[15].anim, (_texture *)resources[16].anim, 0,
                        (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    lightResetOptionalParams();
    modelResetOptionalParams();
}

// The nearest commander (within 600 units) that is not flagged 8; leaves its own commander first.
Orc *Orc::findCommander()
{
    float best = 360000.0f;
    Orc *found = 0;
    if (*(ListNode **)((char *)this + 0x468))
        leaveCommander();
    ListHead *l = m_commanderList;
    for (int i = 19; i >= 0; i--, l++) {
        if (!l->first)
            continue;
        Orc *o = (Orc *)l->first->object;
        if (o->flags & 8)
            continue;
        Point3 *a = &pos;
        Point3 *b = &o->pos;
        float dx = a->x - b->x;
        float dy = a->y - b->y;
        float dz = a->z - b->z;
        float d = dx * dx + dy * dy + dz * dz;
        if (d < best) {
            found = o;
            best = d;
        }
    }
    return found;
}

// Picks its weapon (f3CC) from its kind (f45C) and a random number; kind 4 also gets the plume (f464).
void Orc::setWeapon()
{
    unsigned int r = eRand();
    if (f45C == 0 || f45C == 4) {
        if (f45C == 4) {
            f3CC = 2;
            f464 = 1;
        } else if (r & 8) {
            f3CC = 1;
        } else if (r & 0x16) {
            f3CC = 4;
        } else {
            f3CC = 3;
        }
    } else if (f45C == 1) {
        if (r & 0x16)
            f3CC = 5;
        else if (r & 0x32)
            f3CC = 7;
        else
            f3CC = 0xE;
    } else if ((unsigned)(f45C - 2) < 2) {
        f3CC = eRand() % 3 + 0xE;
    }
}

// Takes itself out of the commander list: destroys the entry whose commander is this orc.
void Orc::deleteCommander()
{
    for (int i = 0; i < 20; i++) {
        ListHead *e = &m_commanderList[i];
        if (e->first && e->first->object == this)
            listDestroy(e);
    }
}

// Links itself to the commander found for it (the list at 0x468) and counts itself in the commander's byte at 0x46C; 1 when
// there is one, else 0.
int Orc::joinCommander()
{
    Orc *c = findCommander();
    ListHead *mine = (ListHead *)((char *)this + 0x468);
    if (c) {
        listOnewayLink(mine, (ListHead *)c, c);
        ((unsigned char *)mine->first->object)[0x46C]++;
        return 1;
    }
    return 0;
}

// Leaves the commander of the list at 0x468: takes itself off the commander's count (byte at 0x46C) and clears the list.
void Orc::leaveCommander()
{
    ListNode *n = *(ListNode **)((char *)this + 0x468);
    ListHead *mine = (ListHead *)((char *)this + 0x468);
    if (n) {
        signed char *c = (signed char *)n->object;
        if (c[0x46C] > 0)
            c[0x46C]--;
        listDestroy(mine);
        mine->first = 0;
    }
}

// Saves what the orc keeps beyond the creature: f45C, f3CC, f458 and fD0.
int Orc::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f45C;
    buf += 4;
    *(int *)buf = f3CC;
    buf += 4;
    *(int *)buf = f458;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and sets its type again; an orc in state 10 comes back with f464 cleared.
int Orc::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    f45C = *(int *)(buf - 4);
    buf += 4;
    f3CC = *(int *)(buf - 4);
    buf += 4;
    int t = *(int *)(buf - 4);
    buf += 4;
    f458 = t;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    if (state == 10)
        f464 = 0;
    return buf - start;
}

#ifdef NONMATCHING
// Draft, same size (0x298), 146/163 aligned: the scheduler hoists the flags64 load above the c28 store in retail and
// keeps the loads of the setParameters floats later; the source order made no difference.
extern GameObject::resourceMap superorcResourceMap[];
void objectAddToSlowRunList(GameObject *o);

SuperOrc::SuperOrc(Point3 pos, short h, char **tags)
    : Creature(pos, h, superorcResourceMap, 10.0f, tags)
{
    flags64 |= 0x8080LL << 22;
    c28 = 0x50;
    radius = 20.0f;
    fAC = 9;
    turnSpeed = 1.2f;
    createdFrame = frameNm;
    fD8 = 1;
    speedScale = 1.3f;
    moveSpeed = 0;
    damageTaken = 0;
    active = 0;
    state = 0;
    f3C4 = 0;
    f3C8 = 0;
    setParameters(24.0f, 1.4f, 1.95f, 4.2f, 10.5f, 1);
    chunkSet = 0;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 0);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[8].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, 0.1f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.3f, 1, 0.8f, 2, 1.3f, 4, 0.0f, 0);
    setAnimEventFlags(5, 1.05f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.3f, 1, 0.7f, 2, 0.0f, 0, 0.0f, 0);
    f58[0] = f58[1] = f58[2] = f58[3] = f58[4] = 0.5f;
    finishConstruction();
}
#endif

void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void animGlobalSync(AnimationState *a);
void soundFadeStream(int stream);

#define RES(n) ((AnimationHeader *)resources[n].anim)
void SuperOrc::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        animAddTransitionTo(&animation, RES(11), 0.3f, 0x803);
        animGlobalSync(&animation);
        break;
    case 3:
        resetRouting();
        animAddTransitionTo(&animation, RES(11), 0.3f, 0x803);
        animGlobalSync(&animation);
        break;
    case 5:
        animAddTransitionTo(&animation, RES(7), 0.1f, 3);
        break;
    case 6:
        animAddTransitionTo(&animation, RES(7), 0.1f, 3);
        animAddOneShot(&animation, RES(3), 0.1f, 0.1f, 0x808);
        break;
    case 14:
        animAddTransitionTo(&animation, RES(7), 0.1f, 3);
        animAddOneShot(&animation, RES(4), 0.1f, 0.1f, 0x808);
        break;
    case 13:
        if (enemies.first) {
            GameObject *e = (GameObject *)enemies.first->object;
            if (dist2D(&pos, &e->pos) > 120.0f)
                f3C4 = 1;
            else
                f3C4 = 0;
        }
        f3C0 = 0;
        animAddTransitionTo(&animation, RES(7), 0.1f, 3);
        animAddOneShot(&animation, RES(5), 0.1f, 0.1f, 0x808);
        break;
    case 15:
        animAddTransitionTo(&animation, RES(7), 0.1f, 3);
        animAddOneShot(&animation, RES(10), 0.1f, 0.1f, 0x808);
        break;
    case 16:
        animAddTransitionTo(&animation, RES(7), 0.1f, 3);
        animAddOneShot(&animation, RES(6), 0.1f, 0.1f, 0x808);
        break;
    case 0:
    case 9:
        animAddTransitionTo(&animation, RES(8), 0.3f, 3);
        break;
    case 8:
        if (state == 15) {
            setState(16);
            newState = 16;
        } else
            newState = state;
        break;
    case 10:
        animAddTransitionTo(&animation, RES(12), 0.1f, 0xC);
        dropTreasure(pos, heading, 36.0f, 2.0f, 3.0f, 1.0f, 3.0f, 1.0f, 0);
        vfnC0();
        soundFadeStream(0);
        break;
    }
    state = newState;
}
#undef RES

void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float scale);

// The chunk of the model that the lost part (drawFlags) leaves behind.
static inline GutChunk *makeChunk(Creature *s, long drawFlags)
{
    GutChunk *chunk = (GutChunk *)blockAlloc(0x268);
    if (chunk)
        new (chunk) GutChunk(s->pos, s->heading, (_modelHeader *)s->resources[1].anim, &s->animation, (char *)s->resources[0].id,
                             (char *)s->resources[1].id, (char *)s->resources[2].id, drawFlags, 7, 0, 1.0f);
    return chunk;
}

// Item 1 to 5 (the body parts, marked lost in chunkSet) fall off as a gut chunk; 6 (its weapon) and 7 (its shield) as a physical prop.
void Orc::dropItem(int item)
{
    long drawFlags = 0;
    int which = 0;
    int flags = 0;
    int hand = -1;
    int old = chunkSet;
    int set = old;
    if (item == 1) {
        set |= 0x10000000;
        drawFlags = 0x20406;
        if (old & 1)
            drawFlags = 0x60406;
        if (old & 2) {
            drawFlags ^= 2;
            drawFlags |= 0x80000;
        }
        if (old & 4) {
            drawFlags ^= 6;
            drawFlags |= 0x300000;
        }
        if (old & 8) {
            drawFlags ^= 6;
            drawFlags |= 0xC00000;
        }
        if (old & 0x10) {
            drawFlags ^= 6;
            drawFlags |= 0x3000000;
        }
        if (old & 0x20) {
            drawFlags ^= 6;
            drawFlags |= 0xC000000;
        }
        if (old & 0x40) {
            drawFlags ^= 6;
            drawFlags |= 0x30000000;
        }
        if (old & 0x100)
            drawFlags |= 0x8000L << 16;
        if (old & 0x200)
            drawFlags |= 0x8000L << 17;
        if (old & 0x400)
            drawFlags |= 0x8000L << 18;
        hand = 8;
        if (old & 0x800)
            drawFlags |= 0x8000L << 19;
    } else if (item == 2) {
        drawFlags = 0x800;
        set |= 0x8000000;
        hand = 6;
    } else if (item == 3) {
        drawFlags = 0x10;
        set |= 0x4000000;
        hand = 7;
    } else if (item == 4) {
        drawFlags = 0x1000;
        set |= 0x2000000;
        hand = 4;
    } else if (item == 5) {
        drawFlags = 0x200;
        set |= 0x1000000;
        hand = 5;
    } else if (item == 6) {
        which = f3CC;
        hand = 0;
        f3CC = 0;
        if (which == 2) {
            flags = 0x2000;
            hand = 1;
        } else
            flags = 0x4000;
        flags |= 0x100;
    } else if (item == 7) {
        which = f458;
        flags = 0x4000;
        f458 = 0;
        hand = 3;
    }
    Point3 held = pos;
    if (hand != -1) {
        Point3 dir;
        modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, heading - 0x4001, &animation, hand, &held, &dir, 1.0f);
    }
    if ((unsigned)(item - 1) < 5) {
        GutChunk *chunk = makeChunk(this, drawFlags);
        if (chunk)
            chunk->body.vel.z += 2.0f;
    } else if (which) {
        flags |= 1;
        PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
        if (prop)
            new (prop) PhProp(held, (char *)gear[0].id, (char *)gear[which].id, (char *)gear[which + 17].id, 1, flags, 0, 1.0f);
    }
    chunkSet = set;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, set);
}

extern ParticleDef superorcSlamParticle asm("slamParticle_007D7AF0");    // static in the unit; its initialiser is not decompiled yet
extern const float D_0048188C;

#ifdef NONMATCHING
// 141/222 aligned, 0x380 vs 0x378: the same shape as Creature::creatureSlamEffect and the same gap. Retail spills the
// loop counter (sp+0xA0), holds &this->pos in s6 and &from in s7 (ours the other way round) and keeps `off` ({0,0,44})
// in memory for the at.x/at.z adds. The glow stores and the LightEffect arguments agree.
// The ground slam of a super orc: sparks fly from points on its model towards points on the victim's, then it flashes.
void SuperOrc::superorcSlamEffect(Creature *other, int anim)
{
    int nSrc = modelGetNmShadowPoints((_modelHeader *)resources[anim].anim);
    int nDst = modelGetNmShadowPoints(other->getModel());
    int i = 99;
    do {
        Point3 dir, from, to;
        float f0, f1;
        i--;
        modelGetShadowPos((_modelHeader *)resources[anim].anim, &animation, pos, heading, (int)eRand() % nSrc, &from, &f0, 0, 1.0f);
        modelGetShadowPos(other->getModel(), &other->animation, other->pos, other->heading, (int)eRand() % nDst, &to, &f1, 0, 1.0f);
        Point3 *pto = &to, *pdir = &dir;
        pdir->x = pto->x - from.x;
        dir.y = to.y - from.y;
        dir.z = to.z - from.z;
        float inv = 1.0f / sqrtf(pdir->x * pdir->x + dir.y * dir.y + dir.z * dir.z);
        pdir->x *= inv;
        dir.y *= inv;
        dir.z *= inv;
        pdir->x *= 30.0f;
        dir.y *= 30.0f;
        dir.z *= 30.0f;
        P_AddParticle(&superorcSlamParticle, pto, pdir, 0.0f);
    } while (i >= 0);
    glow.a = 0x64;
    glow.r = 0x6E;
    glow.g = 0xB7;
    glow.b = 0xFF;
    glow.r2 = 0x6E;
    glow.g2 = 0xB7;
    glow.b2 = 0xFF;
    glow.pad = 0x64;
    void *mem = blockAlloc(sizeof(LightEffect));
    if (mem) {
        Point3 off;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 44.0f;
        Point3 at = pos;
        at.x += off.x;
        at.z += off.z;
        new (mem) LightEffect(at, 110.0f, 183.0f, 255.0f, 100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 120.0f, 60.0f, 0.5f, D_0048188C);
    }
}
#endif

#ifdef NONMATCHING
// Puts itself in the first free entry of the commander list.
// Draft (12/20 aligned, size 0x58 vs retail 0x50): retail enters the loop through a `b` to the i < 20 test with the
// pointer step at the loop head; every for/while/do form gcc rotates into a top-tested loop.
void Orc::addCommander()
{
    ListHead *p = m_commanderList;
    int i = 0;
    while (i < 20) {
        i++;
        ListHead *q = p;
        if (!q->first) {
            listOnewayLink(q, (ListHead *)this, this);
            break;
        }
        p = q + 1;
    }
}
#endif

#ifdef NONMATCHING
#include "player.h"

static inline void orcAttack(Orc *o, item::description *d, int skill, int type)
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

// Draft (250/349 aligned, size 0x560 vs retail 0x580): retail keeps `this` in s1 and the power in s0 (ours swap them), holds
// the zero for v2 in t0, and its attribute walk starts the &v2 pointer before the &type pointer.
// Draft: the attack list is cleared, then the attack variant in fD0 (1..4) puts one attribute (type 0x18, 0x16, 0x15, 0x17) in
// the first free or matching slot, its power taken from a skill and spread randomly by 20%.
void Orc::initType(bool flag)
{
    glowType = 0;
    flags64 &= ~(0xELL << 32);
    int state = f45C;
    if (state == 0 || state == 4) {
        setParameters(1.1f, 0.8f, 1.1f, 0.8f, 0.8f, !flag);
        flags64 |= 0x8000LL << 18;
    } else if (state == 1) {
        setParameters(2.0f, 2.0f, 1.3f, 2.0f, 2.0f, !flag);
        flags64 |= 0x8000LL << 20;
    } else if ((unsigned)(state - 2) < 2) {
        if (state == 3) {
            radius = 22.0f;
            speedScale = 1.3f;
            setParameters(2.6f, 1.2f, 1.3f, 1.2f, 1.4f, !flag);
        } else {
            setParameters(1.8f, 1.2f, 1.3f, 1.2f, 1.2f, !flag);
        }
        flags64 |= 0x8000LL << 20;
    } else if (state == 5) {
        setParameters(1.3f, 1.0f, 1.3f, 1.0f, 1.0f, !flag);
        flags64 |= 0x8000LL << 19;
        glowType = 6;
    }
    item::description *d = &attack;
    for (int i = 3; i >= 0; i--)
        d->attributes[i].type = -1;
    switch ((int)fD0) {
    case 1:
        if (f45C != 4) {
            orcAttack(this, d, 12, 0x18);
            glowType = 1;
        } else {
            glowType = 3;
        }
        return;
    case 2:
        if (f45C != 4) {
            orcAttack(this, d, 14, 0x16);
            glowType = 3;
        } else {
            glowType = 2;
        }
        return;
    case 3:
        if (f45C != 4) {
            orcAttack(this, d, 13, 0x15);
            glowType = 2;
        } else {
            glowType = 2;
        }
        return;
    case 4:
        orcAttack(this, d, 26, 0x17);
        glowType = 4;
        return;
    }
}
#endif

#ifdef NONMATCHING
extern GameObject::resourceMap orc1ResourceMap[], orc2ResourceMap[], orc1WeaponResourceMap[], orc2WeaponResourceMap[];
extern char D_004718E8[], D_004718F8[], D_00471908[], D_00471918[], D_00471928[], D_00471938[];
extern char D_00471948[], D_00471958[], D_00471968[], D_00471978[], D_00471988[], D_00471998[];
int strticmp(const char *a, const char *b);
void objectAddToSlowRunList(GameObject *o);

// Draft (NONMATCHING): the orc's kind (f45C) is random or named, and each kind gets its armour flags (fF4 is chunkSet),
// an optional variant in fD0 and a stance in f458; then its weapon, its type, its animation and its event flags.
Orc::Orc(Point3 at, short h, char **tags, char *kind, char variant)
    : Creature(at, h, variant == 0 ? orc1ResourceMap : orc2ResourceMap, (float)(int)(eRand() % 14 + 4), tags)
{
    *(int *)((char *)this + 0x468) = 0;
    if (variant == 0) {
        GameObject::resourceMap *map = orc1WeaponResourceMap;
        if ((int)map[0].anim != resourceFrame) {
            int i = 1;
            if (map[1].id) {
                do {
                    map[i].anim = (AnimData *)lumpFindResource((char *)map[0].id, (char *)map[i].id);
                    i++;
                } while (map[i].id);
            }
            map[0].anim = (AnimData *)resourceFrame;
        }
        gear = map;
    }
    if (variant == 1) {
        GameObject::resourceMap *map = orc2WeaponResourceMap;
        if ((int)map[0].anim != resourceFrame) {
            int i = 1;
            if (map[1].id) {
                do {
                    map[i].anim = (AnimData *)lumpFindResource((char *)map[0].id, (char *)map[i].id);
                    i++;
                } while (map[i].id);
            }
            map[0].anim = (AnimData *)resourceFrame;
        }
        gear = map;
    }
    c28 = 0x28;
    flags64 |= 0x40400LL;
    moveSpeed = 80.0f;
    turnSpeed = 1.2f;
    radius = 18.0f;
    createdFrame = frameNm;
    active = 0;
    state = 0;
    *(int *)((char *)this + 0x460) = 0;
    f45C = (unsigned short)(eRand() % 6);
    if (f45C == 3)
        f45C = 0;
    if (!strticmp(kind, D_004718E8))
        f45C = 0;
    else if (!strticmp(kind, D_004718F8))
        f45C = 1;
    else if (!strticmp(kind, D_00471908))
        f45C = 3;
    else if (!strticmp(kind, D_00471918))
        f45C = 2;
    else if (!strticmp(kind, D_00471928))
        f45C = 4;
    else if (!strticmp(kind, D_00471938))
        f45C = 5;
    else if (!strticmp(kind, D_00471948))
        f45C = 0;
    else if (!strticmp(kind, D_00471958))
        f45C = 1;
    else if (!strticmp(kind, D_00471968))
        f45C = 3;
    else if (!strticmp(kind, D_00471978))
        f45C = 2;
    else if (!strticmp(kind, D_00471988))
        f45C = 4;
    else if (!strticmp(kind, D_00471998))
        f45C = 5;
    chunkSet = 0;
    f3CC = 0;
    int type = f45C;
    unsigned r = eRand();
    if (type == 0 || type == 4) {
        if (r & 1) {
            if (r & 2)
                chunkSet |= 1;
            else
                chunkSet |= 2;
        } else if (!(r & 2)) {
            if (r & 4)
                chunkSet |= 0x200;
            else
                chunkSet |= 0x400;
        } else {
            chunkSet |= 0x100;
        }
        if (type != 4) {
            if (r & 0x32) {
                if (!(eRand() & 1))
                    f458 = 8;
            }
        } else {
            if ((float)(int)eRand() * (1.0f / 65536.0f) < 0.1f)
                *(int *)&fD0 = eRand() % 3 + 1;
            f464 = 1;
        }
    } else if (type == 1) {
        if ((float)(int)eRand() * (1.0f / 65536.0f) < 0.1f)
            *(int *)&fD0 = (eRand() & 1) + 1;
        chunkSet |= 0x400000;
        if (r & 1)
            chunkSet |= 0x800000;
        if (r & 2)
            chunkSet |= 0x200000;
        chunkSet |= 0x2000;
        if (r & 4)
            chunkSet |= 0x10;
        else if (r & 8)
            chunkSet |= 8;
        else
            chunkSet |= 4;
        chunkSet |= 0x2000;
        chunkSet |= 1 << ((eRand() & 3) + 0xF);
        if (r & 0x16C)
            f458 = (eRand() & 1) + 9;
    } else if (type == 2 || type == 3) {
        chunkSet |= 1 << ((eRand() & 1) + 5);
        if ((chunkSet & 0x20) && (r & 1))
            chunkSet |= 0x1000;
        chunkSet |= 0xE04000;
        chunkSet |= 1 << ((eRand() & 1) + 0x13);
        f458 = (eRand() & 1) + 0xB;
        if ((float)(int)eRand() * (1.0f / 65536.0f) < 0.1f)
            *(int *)&fD0 = (eRand() & 3) + 1;
    } else if (type == 5) {
        chunkSet |= 0x20000000;
    }
    setWeapon();
    initType(0);
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[eRand() % 3 * 2].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(0x13, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x14, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x15, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x16, 1.0f, 1, 2.0f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x17, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x18, 0.3f, 2, 0.6f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x19, 0.2f, 2, 0.5f, 2, 1.0f, 1, 0.0f, 0);
    setAnimEventFlags(0x1A, 0.2f, 2, 0.5f, 2, 1.0f, 1, 0.0f, 0);
    setAnimEventFlags(3, 3.0f, 1, 1.5f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 1.0f, 1, 1.5f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(5, 1.0f, 1, 1.5f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.4f, 1, 1.5f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(7, 1.0f, 1, 1.5f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 1.0f, 1, 1.5f, 2, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
#endif

// Draft (NONMATCHING): SuperOrc::msg_run. State 13 (slam) advances its animation through creatureAdvanceAnimation instead of the
// inline copy, and the melee states share one pattern.
#ifdef NONMATCHING
void SuperOrc::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    objectActivationCheck(600);
    Point3 none, none13, none13b;
    int ev = 0;
    if (state != 13) {
        ev = creatureAdvanceAnimation(1.0f);
        slideBack(0.4f);
        none.x = 0.0f;
        none.z = 0.0f;
        none.y = 0.0f;
        move2(none);
    }
    vfn19b();
    switch (state) {
    case 0:
        if (enemyInZone(400.0f, 0x7FFF))
            setState(3);
        else if (enemyInZone(500.0f, 0x3E80))
            setState(3);
        break;
    case 1:
        if (enemyInZone(400.0f, 0x7FFF))
            setState(0);
        else if (enemyInZone(500.0f, 0x3E80))
            setState(0);
        else
            smartWander();
        break;
    case 3:
        if (!enemies.first) {
            setState(0);
        } else if (enemyInZone(radius + 50.0f, 0x2AF8)) {
            setState(eRand() % 100 < 0x41 ? 6 : 14);
        } else if (enemyInZone(radius + 90.0f, 0x157C)) {
            setState(eRand() % 100 < 0x41 ? 16 : 6);
        } else if (enemyInZone(radius + 70.0f, 0x55F0)) {
            setState(eRand() % 100 < 0x41 ? 14 : 6);
        } else if (enemyInZone(radius + 220.0f, 0xBB8) && frameNm >= f3C8) {
            setState(13);
        } else {
            steerAndRouteToEnemy();
        }
        break;
    case 5:
        if (enemies.first && enemyInZone(radius + 50.0f, 0x2AF8))
            setState(6);
        else if (enemies.first && enemyInZone(radius + 70.0f, 0x55F0))
            setState(14);
        else if (bExitStatePersueIdle())
            setState(3);
        break;
    case 6:
        if (enemies.first) {
            if (ev & 1) {
                attack.pad10[0] = 0x6E; attack.pad10[1] = 0xB7; attack.pad10[2] = 0xFF; attack.pad10[3] = 0x64;
                attack.pad18[0] = 0x6E; attack.pad18[1] = 0xB7; attack.pad18[2] = 0xFF; attack.pad18[3] = 0x64;
                if (eRand() % 100 < 0x32)
                    produceMeleeDamage(50.0f, statA, statB, statC, 0x40008, 0);
                else
                    produceMeleeDamage(50.0f, statA, statB, statC, 8, 0);
            }
            if (animation.status & 8)
                turnToFaceEnemy();
        }
        if (!(animation.status & 8))
            setState(3);
        break;
    case 8:
        if (!(animation.status & 0x10))
            setState(3);
        break;
    case 9:
        if (stunEnd < stunStart)
            setState(0);
        break;
    case 10:
        if (animation.status & 0x80)
            objectRemoveFromRunList(this);
        break;
    case 13:
        if (enemies.first) {
            Point3 *ep = &((Creature *)enemies.first->object)->pos;
            float dx = pos.x - ep->x;
            float dy = pos.y - ep->y;
            float d2 = dx * dx + dy * dy;
            f3C8 = frameNm + 180;
            float dt;
            Point2 *v = &vel;
            if (d2 < 36.0f && *(float *)&f3C0 < 55.0f) {
                dt = 55.0f - *(float *)&f3C0;
                ev = animAdvanceAnimationTime(&animation, dt, &pos, v, &turnRate);
                v->x = 0.0f;
                v->y = 0.0f;
                turnRate = 0;
                *(float *)&f3C0 += dt;
            } else {
                dt = 1.0f;
                if ((unsigned char)(slowPct - 1) < 60) {
                    dt = (float)(60 - slowPct) * 0.016666666f;
                    ev = animAdvanceAnimationTime(&animation, dt, &pos, v, &turnRate);
                } else
                    ev = animAdvanceAnimationTime(&animation, dt, &pos, v, &turnRate);
                *(float *)&f3C0 += dt;
                v->x *= speedScale;
                v->y *= speedScale;
                float c = icos(heading - 0x4000);
                float s = isin(heading - 0x4000);
                float x = v->x;
                float y = vel.y;
                v->x = -x * c + y * s;
                vel.y = -x * s - y * c;
                if ((unsigned char)(slowPct - 1) < 60) {
                    float k = (float)(60 - slowPct) * 0.016666666f;
                    v->y *= k;
                    v->x *= k;
                    turnRate = (short)(turnRate * ((float)(60 - slowPct) * 0.016666666f));
                }
            }
            slideBack(0.4f);
            none13.x = 0.0f;
            none13.z = 0.0f;
            none13.y = 0.0f;
            move2(none13);
            if ((ev & 1) && d2 > 50.0f) {
                short a = statA;
                short b = statB;
                superorcSlamEffect((Creature *)enemies.first->object, 1);
                attack.pad18[0] = 0x6E; attack.pad18[1] = 0xB7; attack.pad18[2] = 0xFF; attack.pad18[3] = 0x64;
                attack.pad10[0] = 0x6E; attack.pad10[1] = 0xB7; attack.pad10[2] = 0xFF; attack.pad10[3] = 0x64;
                produceMeleeDamage(50.0f, a * 2, b * 2, statC, f3C4 ? 0x100048 : 0x80008, 0);
            }
            if (animation.status & 8)
                turnToFaceEnemy();
        } else {
            creatureAdvanceAnimation(1.0f);
            slideBack(0.4f);
            none13b.x = 0.0f;
            none13b.z = 0.0f;
            none13b.y = 0.0f;
            move2(none13b);
        }
        if (!(animation.status & 8) && f3C4 && eRand() % 100 < 0x1E)
            setState(15);
        break;
    case 14:
        if (enemies.first) {
            if (ev & 1) {
                attack.pad10[0] = 0x6E; attack.pad10[1] = 0xB7; attack.pad10[2] = 0xFF; attack.pad10[3] = 0x64;
                attack.pad18[0] = 0x6E; attack.pad18[1] = 0xB7; attack.pad18[2] = 0xFF; attack.pad18[3] = 0x64;
                if (eRand() % 100 < 0x28)
                    produceMeleeDamage(70.0f, statA, statB, statC, 0x40008, 0);
                else
                    produceMeleeDamage(70.0f, statA, statB, statC, 8, 0);
            }
            if (ev & 2) {
                attack.pad10[0] = 0x6E; attack.pad10[1] = 0xB7; attack.pad10[2] = 0xFF; attack.pad10[3] = 0x64;
                attack.pad18[0] = 0x6E; attack.pad18[1] = 0xB7; attack.pad18[2] = 0xFF; attack.pad18[3] = 0x64;
                if (eRand() % 100 < 0x28)
                    produceMeleeDamage(70.0f, statA, statB, statC, 0x40008, 0);
                else
                    produceMeleeDamage(70.0f, statA, statB, statC, 8, 0);
            }
            if (ev & 4) {
                attack.pad10[0] = 0x6E; attack.pad10[1] = 0xB7; attack.pad10[2] = 0xFF; attack.pad10[3] = 0x64;
                attack.pad18[0] = 0x6E; attack.pad18[1] = 0xB7; attack.pad18[2] = 0xFF; attack.pad18[3] = 0x64;
                if (eRand() % 100 < 0x28)
                    produceMeleeDamage(70.0f, statA, statB, statC, 0x40008, 0);
                else
                    produceMeleeDamage(70.0f, statA, statB, statC, 8, 0);
            }
            if (animation.status & 8)
                turnToFaceEnemy();
        }
        if (!(animation.status & 8))
            setState(3);
        break;
    case 15:
        if (enemies.first && (animation.status & 8))
            turnToFaceEnemy();
        if (!(animation.status & 8))
            setState(3);
        break;
    case 16:
        if (enemies.first) {
            if (ev & 1) {
                attack.pad10[0] = 0x6E; attack.pad10[1] = 0xB7; attack.pad10[2] = 0xFF; attack.pad10[3] = 0x64;
                attack.pad18[0] = 0x6E; attack.pad18[1] = 0xB7; attack.pad18[2] = 0xFF; attack.pad18[3] = 0x64;
                if (eRand() % 100 < 0x28)
                    produceMeleeDamage(90.0f, statA, statB, statC, 0x40008, 0);
                else
                    produceMeleeDamage(90.0f, statA, statB, statC, 8, 0);
            }
            if (ev & 2) {
                attack.pad10[0] = 0x6E; attack.pad10[1] = 0xB7; attack.pad10[2] = 0xFF; attack.pad10[3] = 0x64;
                attack.pad18[0] = 0x6E; attack.pad18[1] = 0xB7; attack.pad18[2] = 0xFF; attack.pad18[3] = 0x64;
                if (eRand() % 100 < 0x28)
                    produceMeleeDamage(90.0f, statA, statB, statC, 0x40008, 0);
                else
                    produceMeleeDamage(90.0f, statA, statB, statC, 8, 0);
            }
            if (animation.status & 8)
                turnToFaceEnemy();
        }
        if (!(animation.status & 8))
            setState(3);
        break;
    }
}
#endif

// Draft (NONMATCHING): Orc::setState, hand written from the jump table (0 and 9 idle, 1..4 walk and run, 5 and 13 transitions,
// 6 attack, 8 hurt, 10 dying, 16 stunned, 17 spawning).
#ifdef NONMATCHING
extern int g_BloodLevel;
extern char netNetworkMode;
extern char D_00485788[];   // "arrows"
void objectAddToRunList(GameObject *o);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void Orc::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    flags64 &= ~0x200LL;
    switch (newState) {
    case 17:
        flags &= ~9;
        setWeapon();
        initType(0);
        objectAddToRunList(this);
        flags64 |= 0x100000000LL;
        glow.a = 0x32;
        glow.g2 = 0x80;
        glow.b2 = 0xFF;
        glow.pad = 0x96;
        newState = 0;
        glow.r = 0;
        glow.g = 0x80;
        glow.b = 0xFF;
        glow.r2 = 0;
        // fall through
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 0x3C + 0x78);
        // fall through
    case 9:
        if (f45C == 4)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[39].anim, 0.3f, 3);
        else
            animAddTransitionTo(&animation, (AnimationHeader *)resources[eRand() % 3 * 2 + 31].anim, 0.3f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(300);
        if (f45C == 2 || f45C == 3 || f45C == 5) {
            moveSpeed = 90.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 41].anim, 0.3f, 3);
        } else {
            moveSpeed = 80.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 43].anim, 0.3f, 3);
        }
        animGlobalSync(&animation);
        break;
    case 2:
        resetRouting();
        if (f45C == 2 || f45C == 3 || f45C == 5) {
            moveSpeed = 90.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 41].anim, 0.3f, 3);
        } else {
            moveSpeed = 170.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 17].anim, 0.3f, 3);
        }
        animGlobalSync(&animation);
        break;
    case 14:
        resetRouting();
        if (enemies.first) {
            Orc *c = findCommander();
            if (c) {
                wanderTarget = c->pos;
                Point3 *cp = &c->pos;
                Point3 *ep = &((Creature *)enemies.first->object)->pos;
                float dx = ep->x - cp->x;
                float dy = ep->y - cp->y;
                float dz = ep->z - cp->z;
                float inv = 1.0f / __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
                dx *= inv;
                dy *= inv;
                dz *= inv;
                wanderTarget.x -= dx * 150.0f;
                wanderTarget.y -= dy * 150.0f;
                wanderTarget.z -= dz * 150.0f;
            } else {
                wanderTarget.x = 0.0f;
                wanderTarget.y = 0.0f;
            }
        }
        if (f45C == 5) {
            moveSpeed = 130.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 15].anim, 0.1f, 3);
        } else {
            moveSpeed = 170.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 17].anim, 0.1f, 3);
        }
        f100 = (GameObject *)(stunStart + 0x3C);
        animGlobalSync(&animation);
        break;
    case 3:
        resetRouting();
        if (f45C == 2 || f45C == 3 || f45C == 5) {
            moveSpeed = 90.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 41].anim, 0.3f, 3);
        } else if (f45C == 0) {
            moveSpeed = 170.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 17].anim, 0.3f, 3);
        } else {
            moveSpeed = 80.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 43].anim, 0.3f, 3);
        }
        animGlobalSync(&animation);
        break;
    case 4:
        if (f45C == 2 || f45C == 3 || f45C == 5) {
            moveSpeed = 130.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 15].anim, 0.3f, 3);
        } else {
            moveSpeed = 170.0f;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[(eRand() & 1) + 17].anim, 0.3f, 3);
        }
        if (state == 3)
            f100 = (GameObject *)(stunStart + eRand() % 0x78 + 0x28);
        animGlobalSync(&animation);
        break;
    case 5:
        if (f45C == 4)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[38].anim, 0.1f, 3);
        else if (f45C == 5)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[40].anim, 0.1f, 3);
        else if (f458)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[28].anim, 0.1f, 3);
        else
            animAddTransitionTo(&animation, (AnimationHeader *)resources[eRand() % 3 * 2 + 30].anim, 0.1f, 3);
        break;
    case 13:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[eRand() % 3 * 2 + 31].anim, 0.1f, 3);
        f100 = (GameObject *)(stunStart + eRand() % 0xF0 + 0xF0);
        break;
    case 16:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[28].anim, 0.1f, 3);
        f100 = (GameObject *)(stunStart + 0x78);
        flags64 |= 0x200;
        break;
    case 6:
        if (f45C == 4) {
            animAddTransitionTo(&animation, (AnimationHeader *)resources[38].anim, 0.1f, 3);
            animAddOneShot(&animation, (AnimationHeader *)resources[22].anim, 0.1f, 0.1f, 8);
        } else if (f45C == 5) {
            animAddTransitionTo(&animation, (AnimationHeader *)resources[40].anim, 0.1f, 3);
            animAddOneShot(&animation, (AnimationHeader *)resources[23].anim, 0.1f, 0.1f, 8);
        } else {
            if (f458)
                animAddTransitionTo(&animation, (AnimationHeader *)resources[28].anim, 0.1f, 3);
            else
                animAddTransitionTo(&animation, (AnimationHeader *)resources[eRand() % 3 * 2 + 30].anim, 0.1f, 3);
            if (f3CC == 1 || f3CC == 3 || f3CC == 5)
                animAddOneShot(&animation, (AnimationHeader *)resources[(eRand() & 1) + 19].anim, 0.1f, 0.1f, 8);
            else if ((f45C == 1 && eRand() % 3 == 0) || ((unsigned)(f45C - 2) < 2 && (unsigned short)(eRand() & 1) == 0))
                animAddOneShot(&animation, (AnimationHeader *)resources[eRand() % 3 + 24].anim, 0.1f, 0.1f, 8);
            else
                animAddOneShot(&animation, (AnimationHeader *)resources[eRand() % 3 + 19].anim, 0.1f, 0.1f, 8);
        }
        f100 = (GameObject *)(eRand() % 10 + 10);
        break;
    case 8:
        if (state == 9 || (state == 6 && (animation.status & 8))) {
            newState = state;
        } else
            animAddOneShot(&animation, (AnimationHeader *)resources[(eRand() & 3) + 11].anim, 0.1f, 0.1f, 0x10);
        break;
    case 10: {
        if ((unsigned)(f45C - 2) < 2)
            deleteCommander();
        else
            leaveCommander();
        c28 = 0x46;
        dropItem(6);
        int drop = 0;
        dropItem(7);
        if ((g_BloodLevel >= 2 || netNetworkMode) && hurtFlags == 8 && eRand() % 100 < 25) {
            unsigned short r = eRand() % 5;
            drop = r + 1;
            if ((chunkSet & 0x400000) && (unsigned short)(r - 3) < 2)
                drop = 0;
            else if ((chunkSet & 0x800000) && (unsigned short)(r - 1) < 2)
                drop = 0;
            else
                dropItem(drop);
        }
        int a;
        if ((unsigned)(f45C - 2) < 2) a = 3;
        else if (drop == 1) a = 6;
        else if (drop == 2) a = 4;
        else if (drop == 3) a = 5;
        else if (drop == 4) a = 7;
        else if (drop == 5) a = 8;
        else a = eRand() % 5 + 4;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[a].anim, 0.3f, 6);
        if (!(flags64 & 0x100000000LL)) {
            dropTreasure(pos, heading, 36.0f, 2.0f, 2.8f, 0.6f, 2.4f, 0.25f, 0);
            if (f45C == 4 && eRand() < 0x1F40)
                item::dropItem(pos, D_00485788);
        }
        flags &= ~2;
        vfnC0();
        break;
    }
    }
    state = newState;
}
#endif

// Draft (NONMATCHING): Orc::msg_run, states 0-2 only (the idle/alert/hurt cases); the rest of the jump table is not written yet.
#ifdef NONMATCHING
void Orc::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    if (!objectActivationCheck(600))
        return;
    creatureAdvanceAnimation(1.0f);
    slideBack(0.4f);
    vfn19b();
    switch (state) {
    case 0:
    case 1:
        if (f45C < 2 && !commanderValid())
            joinCommander();
        if (f45C == 4) {
            int t = f45C;
            if (enemyInZone2(0.0f, 400.0f, heading, 0x7FFF, 0.0f, 1)) {
                setState(2);
                return;
            }
            if (f45C == t && enemyInZone2(0.0f, 500.0f, heading, 0x3E80, 0.0f, 1)) {
                setState(2);
                return;
            }
        }
        if (enemyInZone(400.0f, 0x7FFF) || enemyInZone(500.0f, 0x3E80)) {
            setState(2);
            return;
        }
        if ((int)f100 < stunStart)
            setState(1);
        break;
    }
}
#endif

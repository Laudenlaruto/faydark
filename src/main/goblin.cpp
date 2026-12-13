// Unit main/Goblin.
#include "monsters.h"
#include "gameobject.h"    // Container
#include "animationstate.h"
#include "fx.h"

extern GameObject::resourceMap goblinWeaponResourceMap[];    // the weapon and shield models of the goblins

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Goblin::msg_draw is in goblindraw.cpp: here its code changed with new names in creature.h.

// Picks its weapon (f3DC) from its kind (f3CC): a random one of 5 to 7 for most kinds, 3 for kind 4, 2 for kind 5.
void Goblin::setWeapons()
{
    int kind = f3CC;
    if (kind == 0) {
        f3DC = eRand() % 3 + 5;
    } else if (kind == 1) {
        f3DC = eRand() % 3 + 5;
    } else if (kind == 3) {
        f3DC = (unsigned short)(eRand() % kind) + 5;
    } else if (kind == 2) {
        f3DC = eRand() % 3 + 5;
    } else if (kind == 4) {
        f3DC = 3;
    } else if (kind == 5) {
        f3DC = 2;
    }
}

void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);

// Touching the world in state 8 plays the animation of resource 0x15 once, unless one has just finished (status bit 0x20).
void Goblin::msg_collisionWorld(Point3 where)
{
    if (state == 8 && !(((AnimationState *)&animation)->status & 0x20))
        animAddOneShot((AnimationState *)&animation, (AnimationHeader *)resources[0x15].anim, 0.1f, 0.1f, 0x20);
}

// In its state 8, without the 0x20 one-shot playing: plays that one-shot and hurts every Container it touches.
void Goblin::msg_moveCollision(GameObject **others)
{
    if (state == 8 && !(((AnimationState *)&animation)->status & 0x20)) {
        animAddOneShot((AnimationState *)&animation, (AnimationHeader *)resources[0x15].anim, 0.1f, 0.1f, 0x20);
        for (int i = 0; others[i]; i++)
            if (typeid(*others[i]) == typeid(Container))
                others[i]->msg_hurt(1.0f, this, 1);
    }
}

// Saves what the goblin keeps beyond the creature: f3CC, f3DC, f3E0 and fD0.
int Goblin::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3CC;
    buf += 4;
    *(int *)buf = f3DC;
    buf += 4;
    *(int *)buf = f3E0;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and sets its type again; a goblin in state 10 comes back with f3E4 cleared.
int Goblin::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    f3CC = *(int *)(buf - 4);
    buf += 4;
    f3DC = *(int *)(buf - 4);
    buf += 4;
    int t = *(int *)(buf - 4);
    buf += 4;
    f3E0 = t;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    if (state == 10)
        f3E4 = 0;
    return buf - start;
}

int iatan2(float y, float x);

// Unless it is busy with a state change: another goblin calling an alert (kind 0) sends a goblin still idle or wandering
// (state 0 or 1) to where; with its shield up (f3E0), a goblin walking or running (state 3 or 5) turns to fight (state 15)
// at an alert of kind 2 from within about 55 degrees of the way it faces.
void Goblin::msg_alert(int kind, float radius, Point3 where, GameObject *who)
{
    if (processing)
        return;
    if (kind == 0) {
        if (who && typeid(*who) == typeid(Goblin) && (unsigned short)state < 2) {
            setState(2);
            wanderTarget = where;
        }
    } else if (kind == 2) {
        if (f3E0 != 0) {
            if (who) {
                if (state == 3 || state == 5) {
                    int r = iatan2(who->pos.y - pos.y, who->pos.x - pos.x);
                    if ((unsigned)(r - heading + 0x270F) < 0x4E1F)
                        setState(15);
                }
            }
        }
    }
}

void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);
void matRot(Matrix34 *m, int axis, short angle);
extern char D_004857B8[];       // "fx.lmp"
extern char D_00471FE8[];       // "boulder.vif"
extern char D_00471FF8[];       // "boulder.tex"

// Draws the spinning boulder.
void SnowballSpell::msg_draw()
{
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading);
    matRot(&mat, 0, roll);
    _modelHeader *model = (_modelHeader *)lumpFindResource(D_004857B8, D_00471FE8);
    _texture *tex = (_texture *)lumpFindResource(D_004857B8, D_00471FF8);
    modelDraw(model, tex, 3, pos, &mat, 0, -1, 0, 0);
}

void *blockAlloc(int size);
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float scale);

// Item 1 (its weapon) or 2 (its shield) falls off the hand as a physical prop.
void Goblin::dropItem(int item)
{
    int which = 0;
    int flags = 1;
    int hand = 0;
    if (item == 1) {
        which = f3DC;
        f3DC = 0;
        flags = 0x101;
    } else if (item == 2) {
        which = f3E0;
        f3E0 = 0;
        hand = 1;
    }
    flags |= which == 3 ? 0x2000 : 0x4000;
    if (which) {
        Point3 held = pos;
        Point3 dir;
        modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, heading - 0x4001, &animation, hand, &held, &dir, 1.0f);
        PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
        if (prop)
            new (prop) PhProp(held, (char *)goblinWeaponResourceMap[0].id, (char *)goblinWeaponResourceMap[which].id,
                              (char *)goblinWeaponResourceMap[which + 7].id, 1, flags, 0, 1.0f);
    }
}

void objectAddToRunList(GameObject *o);

#ifdef NONMATCHING
// Hits the first creature it touches that its owner may attack, once, for its life as the damage.
void SnowballSpell::msg_collision(GameObject *other)
{
    if (f6C == 0) {
        if (f4C.first && other && (other->flags & 0x20)) {
            GameObject *ow = (GameObject *)f4C.first->object;
            if (ow->flags & 0x40) {
                if (other->flags & 0x40)
                    return;
                if (((Creature *)other)->charmTimer)
                    return;
            } else if (!(other->flags & 0x40)) {
                return;
            }
            if (((Creature *)ow)->charmTimer) {
                if (other->flags & 0x40)
                    return;
                if (((Creature *)other)->charmTimer)
                    return;
            }
        } else if (other && !(other->flags & 0x20)) {
            f6C = 1;
        }
        if (other) {
            if (other->flags & 0x40) {
                if (eRand() < 0)
                    return;
            } else if (other->flags & 0x20) {
                if (((Creature *)other)->flags64 & 0x200)
                    return;
            }
        }
        item::description desc;
        gameAttackResolver(other, this, (float)life, (float)life, 100000, 0, 0, 0, &desc, false);
        f6C = 1;
    }
}
#endif

SnowballSpell::SnowballSpell(Point3 at, Point3 d, int l, GameObject *owner)
    : Projectile(at, owner, 0)
{
    dir = d;
    expireFrame = frameNm + 300;
    life = l;
    f6C = 0;
    objectAddToRunList(this);
}

#ifdef NONMATCHING
#include "player.h"

static inline void goblinAttack(Goblin *o, item::description *d, int skill, int type)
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

// Draft (306/363 aligned, size 0x5a0 vs 0x5b8): the same shape as Orc::initType (parameters by type in f3CC, then one
// attribute by the variant in fD0). Left: branch layout of the state tests and the s0/s1 order differ from retail.
void Goblin::initType(bool flag)
{
    glowType = 0;
    flags64 &= ~(0x26LL << 32);
    int state = f3CC;
    if (state == 0) {
        setParameters(0.7f, 0.7f, 0.7f, 0.7f, 0.8f, !flag);
        flags64 |= 0x8000LL << 18;
    } else if (state == 1) {
        setParameters(1.5f, 1.5f, 0.7f, 1.5f, 1.5f, !flag);
        flags64 |= 0x8000LL << 18;
    } else if (state == 3) {
        radius = 25.0f;
        speedScale = 1.4f;
        setParameters(1.6f, 1.4f, 1.5f, 1.4f, 1.5f, !flag);
        flags64 |= 0x8000LL << 22;
        f58[3] = 0.2f;
    } else if (state == 2) {
        setParameters(2.0f, 1.6f, 0.7f, 1.4f, 1.6f, !flag);
        flags64 |= 0x8000LL << 22;
        f58[3] = 0.2f;
    } else if (state == 4) {
        setParameters(0.8f, 0.8f, 0.7f, 0.8f, 0.8f, !flag);
        flags64 |= 0x8000LL << 18;
        int v = (int)fD0;
        if (v != 1) {
            if (v > 0) {
                if (v < 4)
                    glowType = 2;
            }
        } else {
            glowType = 3;
        }
    } else if (state == 5) {
        setParameters(0.8f, 1.0f, 0.7f, 1.0f, 1.6f, !flag);
        f58[4] = 0.2f;
        glowType = 6;
        flags64 |= 0x8000LL << 19;
    }
    item::description *d = &attack;
    for (int i = 3; i >= 0; i--)
        d->attributes[i].type = -1;
    if (f3CC != 4) {
        switch ((int)fD0) {
        case 3:
            goblinAttack(this, d, 13, 0x15);
            glowType = 2;
            break;
        case 1:
            goblinAttack(this, d, 12, 0x18);
            glowType = 1;
            break;
        case 2:
            goblinAttack(this, d, 14, 0x16);
            glowType = 3;
            break;
        case 4:
            goblinAttack(this, d, 26, 0x17);
            glowType = 4;
            break;
        }
    }
}
#endif

#ifdef NONMATCHING
extern ParticleDef iceballParticle1;
extern char D_00472008[];       // "boulder%d.wav"-style format of the break sound
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);

static inline void snowSphere(GameObject *o, Point3 *p)
{
    do {
        p->x = 2.0f * ((float)(int)o->eRand() * (1.0f / 65536.0f)) - 1.0f;
        p->y = 2.0f * ((float)(int)o->eRand() * (1.0f / 65536.0f)) - 1.0f;
        p->z = 2.0f * ((float)(int)o->eRand() * (1.0f / 65536.0f)) - 1.0f;
    } while (p->x * p->x + p->y * p->y + p->z * p->z > 1.0f);
}

// Draft (167/284 aligned, size 0x444 vs 0x470; retail keeps more values live across the calls, e.g. &pos in a saved
// register): spins and throws ice particles, flies on along dir; when its time is up or it hits the floor it plays a sound,
// bursts into 7 boulder props and deletes itself.
void SnowballSpell::msg_run()
{
    Point3 p;
    Point3 v;
    int n = 0;
    do {
        snowSphere(this, &p);
        p.x *= 6.0f;
        p.y *= 6.0f;
        p.z *= 6.0f;
        p.x += pos.x;
        p.y += pos.y;
        p.z += pos.z;
        snowSphere(this, &v);
        v.x *= 5.0f;
        v.y *= 5.0f;
        v.z *= 5.0f;
        n++;
        P_AddParticle(&iceballParticle1, &p, &v, 0.0f);
    } while (n <= 0);
    roll -= 2000;
    int r = move(dir);
    if (r & 2) {
        if (f6C)
            expireFrame = 0;
    }
    if (r & 1)
        expireFrame = 0;
    if (frameNm >= expireFrame) {
        float k = 0.3f;
        float k2 = 0.6f;
        char name[0x50];
        sprintf(name, D_00472008, eRand() % 3 + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_004857B8, name), pos, 1.0f);
        addEffect(10, pos);
        for (int i = 0; i < 7; i++) {
            PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
            if (prop) {
                new (prop) PhProp(pos, D_004857B8, D_00471FE8, D_00471FF8, 1 << i, 0x112, 0, 1.0f);
                prop->fFC.x = prop->fFC.x * k + dir.x * k;
                prop->f30 = prop->f30 * k2;
                prop->fFC.y = prop->fFC.y * k + dir.z * k;
                prop->initStuff(0x112);
            }
        }
        delete this;
    }
}
#endif

#ifdef NONMATCHING
extern GameObject::resourceMap goblinResourceMap[];
extern char D_00471ED0[], D_00471EE0[], D_00471EF0[], D_00471F00[], D_00471F10[], D_00471F20[];
int strticmp(const char *a, const char *b);
void objectAddToSlowRunList(GameObject *o);
void *memset(void *p, int c, unsigned n);

// Near miss (399/408 identical, same size 0x66c; left: the weapon map loop walks a pointer in retail, the delay slot of the
// first eRand call and two likely branches; `type = 3` in the kind test makes GCC test 3 then 2 as retail does):
// the kind is picked at random (0 to 4, not 3) and then by name; each kind gets its armour flags (fF4 is chunkSet),
// its shield (f3E0), and an optional variant in fD0. Then its weapon, its type, its animation and its event flags.
Goblin::Goblin(Point3 at, short h, char **tags, char *kind)
    : Creature(at, h, goblinResourceMap, (float)(int)(eRand() % 14 + 4), tags), f3D8(0)
{
    if ((int)goblinWeaponResourceMap[0].anim != resourceFrame) {
        int i = 1;
        if (goblinWeaponResourceMap[1].id) {
            do {
                goblinWeaponResourceMap[i].anim = (AnimData *)lumpFindResource((char *)goblinWeaponResourceMap[0].id,
                                                                                (char *)goblinWeaponResourceMap[i].id);
                i++;
            } while (goblinWeaponResourceMap[i].id);
        }
        goblinWeaponResourceMap[0].anim = (AnimData *)resourceFrame;
    }
    c28 = 0x28;
    moveSpeed = 60.0f;
    turnSpeed = 1.2f;
    radius = 18.0f;
    createdFrame = frameNm;
    flags64 |= 0x40000LL;
    active = 0;
    state = 0;
    *(int *)((char *)this + 0x3D0) = 0;
    *(int *)((char *)this + 0x470) = 0;
    *(int *)((char *)this + 0x474) = 0;
    f3CC = (unsigned short)(eRand() % 5);
    if (f3CC == 3)
        f3CC = 0;
    if (!strticmp(kind, D_00471ED0))
        f3CC = 0;
    else if (!strticmp(kind, D_00471EE0))
        f3CC = 1;
    else if (!strticmp(kind, D_00471EF0))
        f3CC = 3;
    else if (!strticmp(kind, D_00471F00))
        f3CC = 2;
    else if (!strticmp(kind, D_00471F10))
        f3CC = 4;
    else if (!strticmp(kind, D_00471F20))
        f3CC = 5;
    f3E0 = 0;
    f3DC = 0;
    *(int *)&fD0 = 0;
    chunkSet = 0;
    int type = f3CC;
    unsigned r = eRand();
    if (type == 0) {
        if (r & 1)
            chunkSet |= 1 << (eRand() % 3 + 5);
        if (r & 2)
            chunkSet |= 2;
    } else if (type == 1) {
        if (r & 1)
            f3E0 = 4;
        chunkSet |= type << (eRand() % 3 + 5);
        chunkSet |= 2;
        if (r & 2)
            chunkSet |= 4;
        if (r & 4)
            chunkSet |= 8;
        if ((float)(int)eRand() * (1.0f / 65536.0f) < 0.1f)
            *(int *)&fD0 = (eRand() & 1) + 1;
    } else if (type == 3 || (type == 2 && (type = 3))) {
        f3E0 = 4;
        chunkSet |= (1 << ((eRand() & 1) + 8)) | 0x1F;
        if ((float)(int)eRand() * (1.0f / 65536.0f) < 0.1f)
            *(int *)&fD0 = (eRand() & 3) + 1;
    } else if (type == 4) {
        chunkSet |= 0x4000;
        if ((float)(int)eRand() * (1.0f / 65536.0f) < 0.1f)
            *(int *)&fD0 = eRand() % 3 + 1;
    } else if (type == 5) {
        chunkSet |= 0x10002;
    }
    setWeapons();
    initType(0);
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[13].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.3f, 2, 0.6f, 2, 1.0f, 1, 0.0f, 0);
    setAnimEventFlags(6, 0.6f, 1, 1.1f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x10, 1.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 1.0f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 1.0f, 1, 1.0f, 2, 0.0f, 0, 0.0f, 0);
    memset(fxState, 0, 0x40);
    finishConstruction();
}
#endif

#ifdef NONMATCHING
extern const float D_00481900, D_00481904, D_00481908, D_0048190C, D_00481910, D_00481914, D_00481918, D_0048191C;
extern const float D_00481920, D_00481924, D_00481928, D_0048192C, D_00481930, D_00481934, D_00481938, D_0048193C;
extern const float D_00481940, D_00481944, D_00481948, D_0048194C, D_00481950, D_00481954, D_00481958, D_0048195C;
void objectAddToRunList(GameObject *o);
extern char D_004857C8[], D_004857D0[];

// The goblin's states: 0 and 9 idle, 1 wander, 2 and 14 walk, 3 and 4 run, 5 and 13 transitions, 6 attack, 8 hurt,
// 10 dying (drops its weapons, treasure and perhaps arrows), 15 stunned, 16 spawning.
// Draft (NONMATCHING): hand written from the jump table; the shared tails and the delay slot loads are not reproduced.
void Goblin::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    flags64 &= ~0x200LL;
    switch (newState) {
    case 16:
        flags &= ~9;
        setWeapons();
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
        if (f3CC == 4)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, D_0048193C, 3);
        else
            animAddTransitionTo(&animation, (AnimationHeader *)resources[13].anim, D_00481940, 3);
        break;
    case 1: {
        resetRouting();
        Point3 d = getSmartRandomDestination(300);
        wanderTarget = d;
        moveSpeed = 60.0f;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[17].anim, D_00481900, 3);
        animGlobalSync(&animation);
        break;
    }
    case 2:
        resetRouting();
        moveSpeed = 150.0f;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[14].anim, D_00481904, 3);
        animGlobalSync(&animation);
        break;
    case 3:
        resetRouting();
        moveSpeed = 60.0f;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[17].anim, D_00481904, 3);
        animGlobalSync(&animation);
        break;
    case 14:
        resetRouting();
        animAddTransitionTo(&animation, (AnimationHeader *)resources[14].anim, D_00481908, 3);
        moveSpeed = 150.0f;
        f100 = (GameObject *)(stunStart + 0x3C);
        animGlobalSync(&animation);
        break;
    case 4:
        moveSpeed = 150.0f;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[14].anim, D_0048190C, 3);
        if (state == 3)
            f100 = (GameObject *)(stunStart + eRand() % 0x78 + 0x28);
        animGlobalSync(&animation);
        break;
    case 13:
        if (f3CC == 5)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[15].anim, D_00481910, 3);
        else
            animAddTransitionTo(&animation, (AnimationHeader *)resources[12].anim, D_00481914, 3);
        f100 = (GameObject *)(stunStart + eRand() % 0xF0 + 0xF0);
        break;
    case 5:
        if (f3CC == 5)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[15].anim, D_00481918, 3);
        else
            animAddTransitionTo(&animation, (AnimationHeader *)resources[12].anim, D_0048191C, 3);
        break;
    case 15:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[18].anim, D_00481920, 3);
        f100 = (GameObject *)(stunStart + 0x78);
        flags64 |= 0x200LL;
        break;
    case 6:
        if (f3CC == 4) {
            float t = D_00481924;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, t, 3);
            animAddOneShot(&animation, (AnimationHeader *)resources[6].anim, t, t, 8);
        } else if (f3CC == 5) {
            float t = D_00481928;
            animAddTransitionTo(&animation, (AnimationHeader *)resources[15].anim, t, 3);
            animAddOneShot(&animation, (AnimationHeader *)resources[16].anim, t, t, 8);
        } else {
            if (f3E0)
                *((char *)this + 0x3D4) = 1;
            if ((eRand() & 3) == 0)
                *((char *)this + 0x3D4) = 0;
            if (*((char *)this + 0x3D4))
                animAddTransitionTo(&animation, (AnimationHeader *)resources[18].anim, D_0048192C, 3);
            else
                animAddTransitionTo(&animation, (AnimationHeader *)resources[12].anim, D_00481930, 3);
            if (f3CC == 0) {
                float t = D_00481934;
                animAddOneShot(&animation, (AnimationHeader *)resources[3].anim, t, t, 8);
            } else if ((unsigned)(f3CC - 1) < 3) {
                float t = D_00481938;
                animAddOneShot(&animation, (AnimationHeader *)resources[3 + (eRand() & 1)].anim, t, t, 8);
            }
        }
        if (f3E0)
            f100 = (GameObject *)(eRand() % 0x3C + 0x14);
        else
            f100 = (GameObject *)(eRand() % 0x14);
        break;
    case 8:
        if (state == 9 || (state == 6 && (*(unsigned short *)((char *)this + 0x126) & 8))) {
            newState = state;
        } else if (hurtFlags & 0x3C0000) {
            short d = hurtDir - heading;
            if (d < -0x688F || d >= 0x6890) {
                float t = D_00481944;
                animAddOneShot(&animation, (AnimationHeader *)resources[20].anim, t, t, 0x810);
            }
        } else if (flags64 & 0x200) {
            float t = D_00481948;
            animAddOneShot(&animation, (AnimationHeader *)resources[19].anim, t, t, 0x10);
        } else {
            float t = D_0048194C;
            animAddOneShot(&animation, (AnimationHeader *)resources[9 + eRand() % 3].anim, t, t, 0x10);
        }
        break;
    case 10: {
        if (!findTagInt(D_004857C8, 0)) {
            Point3 p = pos;
            Point3 lo(p.x - 96.0f, p.y - 96.0f, p.z - 96.0f);
            Point3 hi(p.x + 96.0f, p.y + 96.0f, p.z + 96.0f);
            GameObject *found[0x80];
            int n = 0;
            objectFindInBox(lo, hi, found, 0x80);
            for (int i = 0; found[i]; i++)
                if ((found[i]->flags & 0x68) == 0x28)
                    n++;
            if (n >= 3)
                *(int *)((char *)this + 0x470) = 1;
        }
        if (!(flags & 2)) {
            flags &= ~2;
            dropItem(1);
            dropItem(2);
        }
        if (findTagInt(D_004857C8, 0))
            flags |= 1;
        if (hurtFlags & 0x3C0000)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[8].anim, D_00481950, 6);
        else
            animAddTransitionTo(&animation, (AnimationHeader *)resources[8].anim, D_00481954, 6);
        if (!(flags64 & 0x100000000LL)) {
            dropTreasure(pos, heading, 36.0f, 2.0f, D_00481958, D_0048195C, 2.0f, 0.25f, 0);
            if (f3CC == 4 && eRand() < 0x1770)
                item::dropItem(pos, D_004857D0);
        }
        vfnC0();
        break;
    }
    }
    state = newState;
}
#endif

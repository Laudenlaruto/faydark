// Unit main/MummyKing.
#include "creature.h"
#include "monsters.h"
#include "list.h"

extern int frameNm;
int P_CreateParticleSystem();
void P_DeleteParticleSystem(int id);
void objectAddToRunList(GameObject *o);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void animGlobalSync(AnimationState *a);

// The timers the king's states set (kept out of creature.h, see above).
struct MummyKingTimers {
    char padCreature[0x450];
    int f450;                   // 0x450
    char pad454[0x468 - 0x454];
    int f468;                   // 0x468
    int f46C;                   // 0x46C
    char pad470[0x480 - 0x470];
    int f480;                   // 0x480
    int f484;                   // 0x484
    char f488;                  // 0x488
};

#define KING_RES(n) ((AnimationHeader *)resources[n].anim)

#ifdef NONMATCHING
// Matches retail on its own (tools/match.py: OK), but declaring it in creature.h moves playerNewQuickSpellToggle and
// hudAssignSpellBookSpell (62 bytes), so it stays out of the build until those two live in isolated.cpp.
// Placed above the DustDevil constructor on purpose: retail calls it out of line from state 17, so it was not yet defined inline here.
void MummyKing::setState(int newState)
{
    MummyKingTimers *t = (MummyKingTimers *)this;
    if (setStateProcessing(&newState))
        return;
    flags64 &= ~0x200LL;
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 0x78);
        animAddTransitionTo(&animation, KING_RES(8), 0.1f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        f100 = (GameObject *)(stunStart + eRand() % 0x78 + 0x12C);
        animAddTransitionTo(&animation, KING_RES(13), 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 3:
        resetRouting();
        if (state != 3 && state != 6 && state != 0xD && state != 0xF && state != 8) {
            animAddTransitionTo(&animation, KING_RES(13), 0.1f, 0x803);
            animGlobalSync(&animation);
        }
        break;
    case 6:
        animAddOneShot(&animation, KING_RES(3), 0.1f, 0.1f, 0x808);
        break;
    case 13:
        t->f488 = eRand() & 1;
        animAddOneShot(&animation, KING_RES(4), 0.1f, 0.1f, 0x808);
        break;
    case 14:
        animAddTransitionTo(&animation, KING_RES(11), 0.1f, 3);
        f100 = (GameObject *)(stunStart + 0x78);
        flags64 |= 0x200;
        break;
    case 15:
        t->f46C = stunStart + 0x12C;
        animAddOneShot(&animation, KING_RES(10), 0.1f, 0.1f, 0x808);
        break;
    case 16:
        t->f450 = stunStart + 0x258;
        f100 = (GameObject *)stunStart;
        flags64 |= 0x200;
        t->f468 = 0;
        animAddTransitionTo(&animation, KING_RES(12), 0.1f, 3);
        break;
    case 17:
        t->f480 = stunStart + 0x258;
        animAddTransitionTo(&animation, KING_RES(11), 0.1f, 3);
        new (blockAlloc(0x58)) DustDevil(pos);
        t->f484 = 0;
        f100 = (GameObject *)stunStart;
        flags64 |= 0x200;
        break;
    case 8:
        if ((state == 6 && (animation.status & 8)) || state == 9 || state == 0x11)
            newState = state;
        else
            animAddOneShot(&animation, KING_RES(7), 0.1f, 0.1f, 0x10);
        break;
    case 9:
        if (state == 0x11)
            newState = state;
        else
            animAddTransitionTo(&animation, KING_RES(8), 0.1f, 3);
        break;
    case 5:
        animAddTransitionTo(&animation, KING_RES(8), 0.1f, 3);
        break;
    case 10:
        dropTreasure(pos, heading, 36.0f, 2.0f, 1.6f, 0.6f, 1.4f, 0.25f, "mummytongue");
        animAddTransitionTo(&animation, KING_RES(5), 0.1f, 6);
        vfnC0();
        break;
    }
    state = newState;
}
#endif


// Starts its particle system and waits 60 frames.
inline DustDevil::DustDevil(Point3 pos) : GameObject(pos, 0, 0)
{
    flags |= 9;
    particles = P_CreateParticleSystem();
    startFrame = frameNm + 0x3C;
    f4C = 0;
    objectAddToRunList(this);
}

DustDevil::~DustDevil()
{
    P_DeleteParticleSystem(particles);
}

__listNode *listOnewayLink(ListHead *a, ListHead *b, void *obj);

#ifdef NONMATCHING
// 34/54 aligned: retail keeps this+0x50 (the second list head) in a fifth saved register from before the GameObject constructor.
// Follows a, and b when given, for 360 frames.
MummySnake::MummySnake(Point3 pos, short heading, GameObject *a, GameObject *b, AnimationHeader *anim_)
    : GameObject(pos, 0, 0)
{
    flags |= 9;
    targets[0].first = 0;
    targets[1].first = 0;
    anim = anim_;
    listOnewayLink(&targets[0], (ListHead *)a, a);
    if (b)
        listOnewayLink(&targets[1], (ListHead *)b, b);
    endFrame = frameNm + 0x168;
    objectAddToRunList(this);
}
#endif

#ifdef NONMATCHING
// 48/57 aligned (DustDevil::DustDevil inlines as in retail): retail keeps `who` in s1 and `tag` in s2 (ours swapped) and takes
// &owner before the vtable store.
// Spawns a mummy once its DustDevil's wait is over, and ends when the mummy dies or `who` does.
SpawnMummy::SpawnMummy(Point3 pos, char *tag, GameObject *who) : DustDevil(pos)
{
    children.first = 0;
    f58 = tag;
    owner.first = 0;
    listOnewayLink(&owner, (ListHead *)who, who);
    spawned = 0;
}
#endif

extern GameObject::resourceMap mummykingResourceMap[];
void objectAddToSlowRunList(GameObject *o);
extern const float D_00481BDC, D_00481BE0, D_00481BE4, D_00481BE8, D_00481BEC;
extern const float D_00481BF0, D_00481BF4, D_00481BF8, D_00481BFC, D_00481C00;

// The king's state after the Creature part (members in creature.h would shift playerNewQuickSpellToggle and
// hudAssignSpellBookSpell, so the constructor overlays them).
struct MummyKingData {
    char padCreature[0x3C0];
    int weapon;                 // 0x3C0
    char pad3C4[0x408 - 0x3C4];
    struct Small {
        char pad[0x10];
        short s[8];             // 0x418
        char b0, b1;            // 0x428
    } small;                    // 0x408
    char pad42A[0x42C - 0x42A];
    struct Slot { short v; char pad[6]; } slots[4];   // 0x42C
    char pad44C[0x454 - 0x44C];
    int cA[4];                  // 0x454
    int f464;
    char pad468[0x470 - 0x468];
    int cB[4];                  // 0x470
};

#ifdef NONMATCHING
// 136/174 aligned. Retail indexes the two short stores by a byte offset register (a2+a0, a3+a0) instead of a stepping pointer.
// Placed from the level; the per-player counters and the slots after 0x408 start cleared.
MummyKing::MummyKing(Point3 pos, short heading, char **tags) : Creature(pos, heading, mummykingResourceMap, 10.0f, tags)
{
    char *p = (char *)this;
    MummyKingData *d = (MummyKingData *)this;
    MummyKingData::Small *sm = &d->small;
    MummyKingData::Slot *sl = &d->slots[3];
    for (int n = 3; n >= 0; n--, sl--)
        sl->v = -1;
    sm->b0 = -1;
    sm->b1 = -1;
    char *b0 = (char *)sm;
    char *b1 = b0 + 8;
    for (int off = 0x10, n = 3; n >= 0; n--, off += 2) {
        *(short *)(b0 + off) = 0;
        *(short *)(b1 + off) = 0;
    }
    int *w = d->cA;
    for (int n = 4; n--;)
        *w++ = 0;
    d->f464 = 0;
    w = d->cB;
    for (int n = 4; n--;)
        *w++ = 0;
    c29 = 0x32;
    c28 = 0x32;
    flags64 |= 0x820010000LL;
    turnSpeed = D_00481BDC;
    radius = 25.0f;
    f58[0] = D_00481BE0;
    f58[3] = D_00481BE4;
    f58[2] = D_00481BE8;
    speedScale = 1.0f;
    d->weapon = 0xE;
    createdFrame = frameNm;
    f58[4] = D_00481BEC;
    moveSpeed = 0;
    damageTaken = 0;
    active = 0;
    state = 0;
    f100 = 0;
    *(int *)(p + 0x46C) = 0;
    setParameters(34.0f, D_00481BF0, 2.5f, D_00481BF4, 10.5f, 1);
    *(int *)(p + 0x450) = 0;
    setAnimEventFlags(3, D_00481BEC, 1, D_00481BF8, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, D_00481BEC, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xA, D_00481BFC, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(5, D_00481C00, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[8].anim, 1);
    objectAddToSlowRunList(this);
}
#endif

void matMakeTrans(Matrix34 *m, Point3 at);
void matRot(Matrix34 *m, int axis, short ang);
void P_OpenParticleSystem(int id);
void P_CloseParticleSystem(int id);
void P_SetParticleSystemMatrix(int id, Matrix34 *m);
extern ParticleDef fxDust;
extern const float D_00481C5C;               // how fast the dust of a devil flies

// While it waits, its sand grows in strength and a whirl of dust is drawn at its place, a ring of particles per unit of height.
void DustDevil::msg_run()
{
    if (frameNm < startFrame) {
        if (f4C < 96.0f)
            f4C += 2.0f;
        P_OpenParticleSystem(particles);
        Matrix34 m;
        matMakeTrans(&m, Point3(pos.x, pos.y, pos.z));
        matRot(&m, 2, (short)(frameNm << 12));
        P_SetParticleSystemMatrix(particles, &m);
        for (int i = 0; i < (int)height * 2; i++) {
            Point3 start;
            start.z = (int)eRand() * 0.0000152587890625f * f4C;
            short ang = eRand();
            float radius = (int)eRand() * 0.0000152587890625f * (start.z * 0.25f + 16.0f);
            start.x = icos(ang) * radius;
            start.y = isin(ang) * radius;
            Point3 dir;
            Point3 *d = &dir;
            do {
                d->x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                d->y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                d->z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (d->x * d->x + d->y * d->y + d->z * d->z > 1.0f);
            dir.x *= D_00481C5C;
            dir.y *= D_00481C5C;
            dir.z *= D_00481C5C;
            P_AddParticle(&fxDust, &start, &dir, 0.0f);
        }
        P_CloseParticleSystem(particles);
    }
}

// Whether the king may spawn a snake: not once the int at 0x46C reaches stunStart, then while one of the
// per-player ints at 0x470 is still 0.
int MummyKing::bSpawnSnake()
{
    if (*(int *)((char *)this + 0x46C) >= stunStart)
        return 0;
    for (int i = 0; i < nmPlayers; i++) {
        if (*(int *)((char *)this + 0x470 + i * 4) == 0)
            return 1;
    }
    return 0;
}

// Whether the king may spawn a mummy: while one of the per-player ints at 0x454 is still 0, else if the int at 0x464 is.
int MummyKing::bSpawnMummy()
{
    for (int i = 0; i < nmPlayers; i++) {
        if (*(int *)((char *)this + 0x454 + i * 4) == 0)
            return 1;
    }
    return *(int *)((char *)this + 0x464) == 0;
}

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it, then the attachment.
void MummyKing::msg_draw()
{
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    int attachment = *(int *)((char *)this + 0x3C0);    // the resource index of the attachment, its texture follows
    if (attachment)
        modelDrawAttachment((_modelHeader *)resources[attachment].anim, (_texture *)resources[attachment + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}

extern int bossMeterCurrent;          // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);

void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);
void fxWeaponToSparkles(_modelHeader *holder, _modelHeader *weapon, AnimationState *anim, Point3 at, short heading, float scale,
                        float unused, int attach);
void fxWeaponToDust(_modelHeader *holder, _modelHeader *weapon, AnimationState *anim, Point3 at, short heading, float scale,
                    float unused, int attach);

// Trigger 1 puts it on the boss meter and starts its music; trigger 0 turns its weapon to dust, or when it has none gives it
// one in a burst of sparkles.
void MummyKing::msg_trigger(int id)
{
    if (id == 1) {
        flags64 &= ~0x4000000LL;
        flags &= ~0x1000000;
        strcpy(bossMeterName, "MummyKing");
        bossMeterCurrent = (int)hitPoints;
        soundResetStream(0);
        soundStartMusic("mx_boss_act3_mumking_l.vag", 0x103);
    } else if (id == 0) {
        if (*(int *)((char *)this + 0x3C0)) {
            fxWeaponToDust((_modelHeader *)resources[1].anim, (_modelHeader *)resources[14].anim, &animation, pos, heading,
                           speedScale, 0.0f, 0);
            *(int *)((char *)this + 0x3C0) = 0;
        } else {
            *(int *)((char *)this + 0x3C0) = 0xE;
            fxWeaponToSparkles((_modelHeader *)resources[1].anim, (_modelHeader *)resources[14].anim, &animation, pos, heading,
                               speedScale, 0.0f, 0);
        }
    }
}

// Unless bit 26 of its flags is set, the meter follows its hit points.
void MummyKing::msg_hurt(float damage, GameObject *from, int kind)
{
    if ((flags64 & 0x4000000) == 0) {
        Creature::msg_hurt(damage, from, kind);
        strcpy(bossMeterName, "MummyKing");
        bossMeterCurrent = (int)hitPoints;
    }
}

// Once its frame has come it conjures a mummy and links it; the mummy is told to change state (10) when the
// owner is gone or dying, and the spell ends when the mummy is gone.
void SpawnMummy::msg_run()
{
    if (startFrame < frameNm && spawned == 0) {
        Mummy *m = new (blockAlloc(0x468)) Mummy(pos, (short)eRand(), 0, f58);
        if (m) {
            listOnewayLink(&children, (ListHead *)m, m);
            m->flags64 |= 0x1000000;
        }
        spawned = 1;
    }
    if (owner.first == 0 || (((GameObject *)owner.first->object)->flags & 8)) {
        if (children.first)
            ((Creature *)children.first->object)->setState(10);
    }
    if (spawned && !children.first)
        objectAddToDeleteList(this);
    DustDevil::msg_run();
}

#ifdef NONMATCHING
#include "net.h"
#include "player.h"

struct ParticleDef;
extern ParticleDef SnakeParticle;
char getClosestLivingPlayer(Point3 p, float best);

// Draft. Follows its second target (a living player when it has none): turns 500 per frame towards it, matches its height and
// leaves a trail of particles; when it comes within range it hurts it (attribute 0x17 from a skill, 10000 as the kind) on behalf of
// the first target. It ends (a burst of effects) when either target is gone or when its time (endFrame) has run out.
void MummySnake::msg_run()
{
    Point3 *at;
    if (!targets[1].first || (((GameObject *)targets[1].first->object)->flags & 8)) {
        at = &pos;
        int p = getClosestLivingPlayer(*at, 1000.0f);
        if (p != -1 && player[p].creature)
            listOnewayLink(&targets[1], (ListHead *)player[p].creature, player[p].creature);
    } else {
        at = &pos;
    }
    if (!targets[1].first) {
        f54 += 0x96;
    } else {
        GameObject *t = (GameObject *)targets[1].first->object;
        int d = iatan2(t->pos.y - pos.y, t->pos.x - pos.x);
        if ((short)(d - f54) <= 0)
            f54 = f54 - 0x1F4;
        else
            f54 = f54 + 0x1F4;
        t = (GameObject *)targets[1].first->object;
        float want = t->pos.z + t->height * 0.5f;
        if (want < pos.z)
            pos.z = pos.z - 1.0f;
        else if (pos.z < want)
            pos.z = pos.z + 1.0f;
    }
    int done = 0;
    float speed = 2.1666665f;
    f5C += 0xD48;
    Point3 step(icos(f54) * speed, isin(f54) * speed, 0.0f);
    at->x += step.x;
    at->y += step.y;
    Point3 spot = *at;
    Point3 still(0.0f, 0.0f, 0.0f);
    spot.x += icos(f54 + 0x4000) * (isin(f5C) * 5.0f);
    spot.y += isin(f54 + 0x4000) * (isin(f5C) * 5.0f);
    P_AddParticle(&SnakeParticle, &spot, &still, 0.0f);
    __listNode *tn = targets[1].first;
    __listNode *on = targets[0].first;
    if (tn && on) {
        GameObject *t = (GameObject *)tn->object;
        Point3 q = t->pos;
        q.z += t->height * 0.5f;
        float dx = q.x - at->x;
        float dy = q.y - at->y;
        float dz = q.z - at->z;
        if (dx * dx + dy * dy + dz * dz < t->radius + 5.0f) {
            item::description desc;
            int base = ((SkillHead *)skills[26])->getPower(0, (int)worldDifficulty);
            short *a = &desc.attributes[0].v2;
            short *b = &desc.attributes[0].type;
            int i = 0;
            do {
                short cur = *b;
                if (cur == -1 || cur == 0x17) {
                    *b = 0x17;
                    *a = 0;
                    a[-2] = base;
                    a[-1] = base;
                    break;
                }
                i++;
                a += 4;
                b += 4;
            } while (i < 4);
            gameAttackResolver((GameObject *)targets[1].first->object, (GameObject *)targets[0].first->object, 50.0f, 50.0f, 0x2710,
                               0, 0, 0x10000, &desc, false);
            done = 1;
            if (anim)
                soundPlaySequence(anim, this, 1.0f);
        }
        on = targets[0].first;
    }
    if (!on)
        done = 1;
    else if (((GameObject *)on->object)->flags & 8)
        done = 1;
    else if (endFrame < frameNm)
        done = 1;
    if (done) {
        Point3 e = *at;
        e.x += icos(f54 + 0x4000) * (isin(f5C) * 5.0f);
        e.y += isin(f54 + 0x4000) * (isin(f5C) * 5.0f);
        addEffect(14, e);
        addEffect(14, e);
        addEffect(14, e);
        addEffect(14, e);
        addEffect(14, e);
        addEffect(14, e);
        addEffect(3, e);
        objectAddToDeleteList(this);
    }
}
#endif

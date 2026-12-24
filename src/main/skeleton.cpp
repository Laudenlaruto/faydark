// Unit main/Skeleton.
#include "monsters.h"
#include "fx.h"
#include "attribute.h"

extern GameObject::resourceMap skeletonResMap[];    // the weapon, shield and helmet models of the skeletons

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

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

int iatan2(float y, float x);

// A shield-bearing skeleton walking or running (state 3 or 5) turns to fight (state 15) when an alert of kind 2 comes from
// within about 55 degrees of the way it faces.
void Skeleton::msg_alert(int kind, float radius, Point3 where, GameObject *who)
{
    if (kind == 2 && f460 != 0) {
        if (state == 3 || state == 5) {
            if (who) {
                int r = iatan2(who->pos.y - pos.y, who->pos.x - pos.x);
                if ((unsigned)(r - heading + 0x270F) < 0x4E1F)
                    setState(15);
            }
        }
    }
}

// Whatever a creature fights is its enemy (one more than that says); besides, a skeleton that is not charmed fights the
// other skeletons of the opposite side (f3CC 1 and 2).
int Skeleton::isEnemy(GameObject *other)
{
    int result = 0;
    int r = Creature::isEnemy(other);
    if (r)
        result = r + 1;
    if (other) {
        if (result == 0) {
            if (typeid(*other) == typeid(Skeleton)) {
                if (!(other->flags & 8)) {
                    if (charmTimer == 0) {
                        if (f3CC == 2 && ((Skeleton *)other)->f3CC == 1) {
                            result = 1;
                        } else {
                            int c = (signed char)(unsigned char)f3CC;
                            if (c == 1) {
                                if (((Skeleton *)other)->f3CC == 2)
                                    result = c;
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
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

// Saves its state, difficulty, sword flag, f0D0 and whether either of two flag bits is set.
int Skelight::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f55;
    buf += 4;
    *(int *)buf = f450;
    buf += 4;
    *(int *)buf = f3C0;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    *buf = (flags64 & 0xC00000) != 0;
    buf += 1;
    return buf - start;
}

// Reads them back, arms it again and sets its parameters at the saved difficulty.
int Skelight::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    int t = *(int *)(buf - 4);
    f55 = t;
    buf += 4;
    f450 = *(int *)(buf - 4);
    buf += 4;
    f3C0 = *(int *)(buf - 4);
    buf += 4;
    *(int *)&fD0 = *(int *)(buf - 4);
    buf += 1;
    if (*(buf - 1))
        flags64 |= 0x400000;
    initWeapon();
    float saved = worldDifficulty;
    worldDifficulty = (float)f450;
    setParameters(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0);
    worldDifficulty = saved;
    return buf - start;
}

void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void animGlobalSync(AnimationState *a);

extern GameObject::resourceMap skelightResourceMap[];
void objectAddToRunList(GameObject *o);
#include "player.h"

Skelight::Skelight(Point3 at, short h, char **tags, char flag, int difficulty) :
    Creature(at, h, skelightResourceMap, 10.0f, tags)
{
    c28 = 0x14;
    turnSpeed = 1.2f;
    radius = 15.0f;
    createdFrame = frameNm;
    flags64 |= 0x10000LL;
    f3C0 = 4;
    moveSpeed = 0;
    damageTaken = 0;
    active = 0;
    state = 0;
    f58[3] = 1.0f;
    f58[2] = 1.0f;
    if (flag)
        fD0 = (GameObject *)(eRand() % 3 + 1);
    initWeapon();
    f450 = difficulty;
    float saved = worldDifficulty;
    worldDifficulty = (float)difficulty;
    setParameters(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1);
    worldDifficulty = saved;
    chunkSet = 0;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 0);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[7].anim, 0xC);
    setState(13);
    objectAddToRunList(this);
    charmTimer = -1;
    setAnimEventFlags(3, 0.2f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.2f, 1, 1.0f, 1, 0.0f, 0, 0.0f, 0);
    finishConstruction();
    active = 1;
}

// Gives its attacks the glow and the attribute of its variant (fD0), scaled by the difficulty with some random spread.
void Skelight::initWeapon()
{
    glowType = 0;
    clearAttributes(&attack);
    switch ((int)fD0) {
    case 1:
        {
            int base = ((SkillHead *)skills[13])->getPower(0, (int)worldDifficulty);
            float range = (float)base * 0.2f;
            setAttribute(&attack, 0x15, base, base + (int)(range * ((float)(int)eRand() * 0.0000152587890625f)), 0);
        }
        glowType = 2;
        break;
    case 2:
        {
            int base = ((SkillHead *)skills[14])->getPower(0, (int)worldDifficulty);
            float range = (float)base * 0.2f;
            setAttribute(&attack, 0x16, base, base + (int)(range * ((float)(int)eRand() * 0.0000152587890625f)), 0);
        }
        glowType = 3;
        break;
    case 3:
        {
            int base = ((SkillHead *)skills[12])->getPower(0, (int)worldDifficulty);
            float range = (float)base * 0.2f;
            setAttribute(&attack, 0x18, base, base + (int)(range * ((float)(int)eRand() * 0.0000152587890625f)), 0);
        }
        glowType = 1;
        break;
    }
}

#ifdef NONMATCHING
void Skeleton::initType(bool flag)
{
    setParameters(1.3f, 1.2f, 1.0f, 1.0f, 1.0f, !flag);
    flags64 &= ~(0x128LL << 32);
    glowType = 0;
    if (chunkSet & 0x21E00)
        flags64 |= 0x8000LL << 20;
    else if (chunkSet & 0x1DE000)
        flags64 |= 0x8000LL << 22;
    else
        flags64 |= 0x8000LL << 25;
    if (f3CC)
        homeRadius = 200.0f;
    else
        homeRadius = 1000.0f;
    item::description *d = &attack;
    clearAttributes(d);
    switch ((int)fD0) {
    case 1:
        if (f3C8 == 4) {
            glowType = 3;
        } else if (f3C8 == 2 || f3C8 == 3) {
            {
                int base = ((SkillHead *)skills[13])->getPower(0, (int)worldDifficulty);
                float range = (float)base * 0.2f;
                setAttribute(d, 0x15, base, base + (int)(range * ((float)(int)eRand() * 0.0000152587890625f)), 0);
            }
            glowType = 2;
        } else {
            {
                int base = ((SkillHead *)skills[12])->getPower(0, (int)worldDifficulty);
                float range = (float)base * 0.2f;
                setAttribute(d, 0x18, base, base + (int)(range * ((float)(int)eRand() * 0.0000152587890625f)), 0);
            }
            glowType = 1;
        }
        break;
    case 2:
        if (f3C8 == 4) {
            glowType = 2;
        } else {
            {
                int base = ((SkillHead *)skills[14])->getPower(0, (int)worldDifficulty);
                float range = (float)base * 0.2f;
                setAttribute(d, 0x16, base, base + (int)(range * ((float)(int)eRand() * 0.0000152587890625f)), 0);
            }
            glowType = 3;
        }
        break;
    case 3:
        if (f3C8 == 3)
            glowType = 2;
        break;
    case 4:
        if (f3C8 == 4)
            glowType = 8;
        break;
    }
}
#endif

#ifdef NONMATCHING
void *blockAlloc(int size);

static inline void dropWeaponProp(Skeleton *s, int slot)
{
    Point3 at = s->pos;
    at.z += 36.0f;
    PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
    if (prop)
        new (prop) PhProp(at, (char *)skeletonResMap[0].id, (char *)skeletonResMap[slot].id, (char *)skeletonResMap[slot + 1].id, 1,
                          0x4103, 0, 1.0f);
}
#endif


// Item 1-5 and 8 break chunks of the model off (the masks per item in a static list, each chunk still
// in activeChunks becomes a physical prop); 6 and 7 drop its weapon (f3D0) and shield (f460).
void Skeleton::dropItem(int which)
{
    static long long partlist[17];
    partlist[0] = 0;
    switch (which) {
    case 1:
        partlist[0] = 0xFE00LL << 40;
        partlist[1] = 0xC0;
        partlist[2] = 0;
        break;
    case 2:
        partlist[0] = 0x80000;
        partlist[1] = 0x100000;
        partlist[2] = 0x200000;
        partlist[3] = 0x10000010LL << 32;
        partlist[4] = 0;
        break;
    case 3:
        partlist[0] = 0x10000;
        partlist[1] = 0x20000;
        partlist[2] = 0x40000;
        partlist[3] = 0x20000020LL << 32;
        partlist[4] = 0;
        break;
    case 4:
        partlist[0] = 2;
        partlist[1] = 0x4000;
        partlist[2] = 0x8000;
        partlist[3] = 0;
        break;
    case 5:
        partlist[0] = 1;
        partlist[1] = 0x1000;
        partlist[2] = 0x2000;
        partlist[3] = 0;
        break;
    case 8:
        partlist[0] = 0xC0;
        partlist[1] = 0x338;
        partlist[2] = 0xC04;
        partlist[3] = 0x10000;
        partlist[4] = 0x20000;
        partlist[5] = 0x80000;
        partlist[6] = 0x100000;
        partlist[7] = 1;
        partlist[8] = 2;
        partlist[9] = 0x1000;
        partlist[10] = 0x4000;
        partlist[11] = 0x40000;
        partlist[12] = 0x200000;
        partlist[13] = 0x8000;
        partlist[14] = 0x2000;
        partlist[15] = 0xFE00LL << 40;
        partlist[16] = 0;
        break;
    }
    long long active = activeChunks;
    for (int i = 0; partlist[i]; i++) {
        long long m = partlist[i];
        long long part = active & m;
        if (part) {
            new (blockAlloc(sizeof(PhProp))) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                                  (char *)resources[1].id, (char *)resources[2].id, part, 0x107, 0, 1.0f);
            active &= ~m;
        }
    }
    activeChunks = active;
    if ((f3D0 && (which == 6 || !(active & 0x40000))) || (f3D0 >= 0x53 && f3D0 < 0x62 && !(active & 0x200000))) {
        Point3 at(pos.x, pos.y, pos.z + 36.0f);
        new (blockAlloc(sizeof(PhProp))) PhProp(at, (char *)skeletonResMap[0].id, (char *)skeletonResMap[f3D0].id, (char *)skeletonResMap[f3D0 + 1].id, 1,
                                               0x4103, 0, 1.0f);
        f3D0 = 0;
    }
    if (f460 && (which == 7 || !(activeChunks & 0x200000))) {
        Point3 at(pos.x, pos.y, pos.z + 36.0f);
        new (blockAlloc(sizeof(PhProp))) PhProp(at, (char *)skeletonResMap[0].id, (char *)skeletonResMap[f460].id, (char *)skeletonResMap[f460 + 1].id, 1,
                                               0x4103, 0, 1.0f);
        f460 = 0;
    }
}

void Skelight::msg_run()
{
    if (state != 13)
        newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    objectActivationCheck(600);
    int adv = creatureAdvanceAnimation(1.0f);
    slideBack(0.7f);
    vfn19b();
    switch (state) {
    case 13:
        if (animation.status & 0x80)
            setState(0);
        addEffect(7, pos);
        break;
    case 0:
        if (enemies.first)
            setState(3);
        else if (bFarFromHome())
            setState(1);
        else if ((int)f100 < stunStart)
            setState(1);
        break;
    case 1:
        if ((int)f100 < stunStart)
            setState(0);
        else
            smartWander();
        break;
    case 3:
        if (!enemies.first)
            setState(0);
        else if (enemyInZone(radius + 50.0f, 0x1770))
            setState(6);
        else if (enemyInZone(radius + 30.0f, 0x7FFF))
            turnToFaceEnemy();
        else
            steerAndRouteToEnemy();
        break;
    case 5:
        if (enemyInZone(radius + 50.0f, 0x1770))
            setState(6);
        else if (bExitStatePersueIdle())
            setState(3);
        break;
    case 6:
        if (enemies.first) {
            if (adv & 1)
                produceMeleeDamage(36.0f, statA, statB, statC, 8, &attack);
            if (animation.status & 8)
                turnToFaceEnemy();
        }
        if (!(animation.status & 8))
            f100 = (GameObject *)((int)f100 - 1);
        if ((int)f100 <= 0)
            setState(3);
        break;
    case 8:
        setState(3);
        break;
    }
}

void Skelight::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 0:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[6].anim, 0.1f, 3);
        f100 = (GameObject *)(stunStart + 0x3C);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(300);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[8].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        f100 = (GameObject *)(stunStart + 0x12C);
        break;
    case 3:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[8].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 5:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[6].anim, 0.1f, 3);
        break;
    case 6:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[6].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[3 + (eRand() & 1)].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)1;
        break;
    case 8:
        newState = state;
        break;
    case 10:
        flags |= 2;
        flags64 |= 0x20000000000LL;
        dropItem(8);
        objectAddToDeleteList(this);
        break;
    case 13:
        break;
    }
    state = newState;
}

// Picks the nearest skeleton in front of it (within 120 units, not itself, without a leader, not circular) as its leader and
// links the two lists (0x3C4 of the leader, 0x3C0 of itself).
// Draft, not matching (0x240 against 0x244 bytes, gcc takes an extra float register for the hoisted 0.5f).
#ifdef NONMATCHING
void Skeleton::findLeader()
{
    GameObject *found[32];
    Point3 lo, hi;
    Skeleton *leader = 0;
    float best = 120.0f;
    int i = 0;
    lo.x = pos.x - 200.0f;
    lo.y = pos.y - 200.0f;
    lo.z = pos.z - 200.0f;
    hi.x = pos.x + 200.0f;
    hi.y = pos.y + 200.0f;
    hi.z = pos.z + 200.0f;
    objectFindInBox(lo, hi, found, 32);
    for (; found[i]; i++) {
        GameObject *o = found[i];
        if (!(typeid(*o) == typeid(Skeleton)))
            continue;
        if (o == this)
            continue;
        if (*(int *)((char *)o + 0x3C4))
            continue;
        if (bIsCircular((Skeleton *)o, this))
            continue;
        Point3 d;
        d.x = found[i]->pos.x - pos.x;
        d.y = found[i]->pos.y - pos.y;
        d.z = (found[i]->pos.z + *(float *)((char *)found[i] + 0x20) * 0.5f) - (pos.z + *(float *)((char *)this + 0x20) * 0.5f);
        short a = 0x4000 - iatan2(d.x, d.y);
        if ((unsigned)(a - 1) >= 0x1FFF) {
            if (a >= 0)
                continue;
            if (a < -0x4E1F)
                continue;
        }
        Point3 *p = &pos;
        Point3 *q = &found[i]->pos;
        float dy = p->y - q->y;
        float dx = p->x - q->x;
        float dist = dx * dx + dy * dy;
        if (dist < best) {
            leader = (Skeleton *)found[i];
            best = dist;
        }
    }
    if (leader) {
        listOnewayLink((ListHead *)((char *)leader + 0x3C4), (ListHead *)this, this);
        listOnewayLink((ListHead *)((char *)this + 0x3C0), (ListHead *)leader, leader);
    }
}
#endif

// Hurt by anything but another skeleton.
void Skeleton::msg_hurt(float damage, GameObject *from, int kind)
{
    if (from && typeid(*from) != typeid(Skeleton))
        Creature::msg_hurt(damage, from, kind);
}

#ifdef NONMATCHING
#include "list.h"
#include "vec.h"
extern "C" float sqrtf(float);
void P_Line(Point3 from, Point3 to, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0, unsigned char r1,
            unsigned char g1, unsigned char b1, unsigned char a1, float width);

// Walks to a spot 48 units behind its leader (at its side when the leader is more than 0x1FFF off to one side), then
// turns towards a point 10 units ahead of the leader and steps towards the spot (50 units) when it is more than 2 away and
// nearer to it than to the leader; a blue debug line marks the spot behind.
void Skeleton::followLeader()
{
    Point3 move(0.0f, 0.0f, 0.0f);
    ListNode *node = *(ListNode **)((char *)this + 0x3C0);
    if (node) {
        Skeleton *leader = (Skeleton *)node->object;
        Point3 *lp = &leader->pos;
        Point3 spot = *lp;
        Point3 d(lp->x - pos.x, lp->y - pos.y,
                 (lp->z + leader->height * 0.5f) - (pos.z + height * 0.5f));
        if ((short)(0x4000 - iatan2(d.x, d.y)) >= -0x1FFF) {
            spot.x += icos(leader->heading + 0x8000) * 48.0f;
            spot.y += isin(leader->heading + 0x8000) * 48.0f;
            P_Line(pos, spot, 0, 0, 255, 255, 0, 0, 255, 255, 0.0f);
        } else {
            spot.x += icos(leader->heading + 0x4000) * 48.0f;
            spot.y += isin(leader->heading + 0x4000) * 48.0f;
        }
        float toSpot = sqrtf((pos.x - spot.x) * (pos.x - spot.x) + (pos.y - spot.y) * (pos.y - spot.y));
        float toLeader = sqrtf((pos.x - lp->x) * (pos.x - lp->x) + (pos.y - lp->y) * (pos.y - lp->y));
        if (2.0f < toSpot) {
            move = Point3(spot.x - pos.x, spot.y - pos.y, spot.z - pos.z);
            Point3 *m = &move;
            float inv = 1.0f / sqrtf(m->x * m->x + m->y * m->y + m->z * m->z);
            m->x *= inv;
            m->y *= inv;
            m->z *= inv;
            m->x *= 50.0f;
            m->y *= 50.0f;
            m->z *= 50.0f;
        }
        turnToFace(0, Point3(pos.x + icos(leader->heading) * 10.0f, pos.y + isin(leader->heading) * 10.0f, pos.z));
        if (toSpot < toLeader)
            move2(move);
    } else {
        move2(move);
    }
}

#endif

// Enters a state: the animation blend comes from the skeleton's kind (f3C8) in skeletonResMap, 13 entries per kind.
void Skeleton::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    flags64 &= ~0x200LL;
#define RES(k) ((AnimationHeader *)skeletonResMap[f3C8 * 13 + (k)].anim)
    switch (newState) {
    case 0:
        animAddTransitionTo(&animation, RES(8), 0.1f, 3);
        f100 = (GameObject *)(stunStart + 0xB4);
        break;
    case 1:
        animAddTransitionTo(&animation, RES(10), 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 3:
        animAddTransitionTo(&animation, RES(13), 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 5:
        animAddTransitionTo(&animation, RES(5), 0.1f, 3);
        break;
    case 15:
        animAddTransitionTo(&animation, RES(5), 0.1f, 3);
        f100 = (GameObject *)(stunStart + 0x78);
        flags64 |= 0x200LL;
        break;
    case 6:
        animAddTransitionTo(&animation, RES(5), 0.1f, 3);
        animAddOneShot(&animation, ((AnimationHeader *)skeletonResMap[(eRand() & 1) + 1 + f3C8 * 13].anim), 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 20 + 20);
        break;
    case 13:
        animAddTransitionTo(&animation, RES(5), 0.1f, 3);
        animAddOneShot(&animation, RES(3), 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 20 + 20);
        break;
    case 14:
        animAddTransitionTo(&animation, RES(7), 0.1f, 3);
        animAddOneShot(&animation, ((AnimationHeader *)skeletonResMap[(eRand() & 1) + 1 + f3C8 * 13].anim), 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)1;
        break;
    case 9:
        animAddTransitionTo(&animation, RES(8), 0.1f, 3);
        break;
    case 8:
        if (state == 9) {
            newState = state;
            break;
        }
        if (flags64 & 0x200)
            animAddOneShot(&animation, RES(4), 0.1f, 0.1f, 0x10);
        else
            animAddOneShot(&animation, RES(6), 0.1f, 0.1f, 0x10);
        break;
    case 10:
        flags |= 0x4002;
        flags64 |= 0x20000000000LL;
        dropItem(8);
        if (!(flags64 & 0x1000000))
            dropTreasure(pos, heading, 36.0f, 2.0f, 1.6f, 0.6f, 1.6f, 0.25f, "bonechip");
        objectAddToDeleteList(this);
        vfnC0();
        break;
    }
    state = newState;
}

// Unit main/Scorpion.
#include "monsters.h"
#include "gameobject.h"

// The chunk of the model that the lost parts (mask) leave behind.
static inline GutChunk *makeChunk(Scorpion *s, long long mask)
{
    GutChunk *chunk = (GutChunk *)blockAlloc(0x268);
    if (chunk)
        new (chunk) GutChunk(s->pos, s->heading, (_modelHeader *)s->resources[1].anim, &s->animation,
                             (char *)s->resources[0].id, (char *)s->resources[1].id, (char *)s->resources[2].id, mask, 14, 2,
                             1.0f);
    return chunk;
}

// Marks body part `part` as lost and throws what was showing of it off as a chunk, hopping up.
void Scorpion::loseBodyPart(int part)
{
    long long before = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    chunkSet |= 1 << part;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    before &= ~activeChunks;
    GutChunk *chunk = makeChunk(this, before);
    if (chunk)
        chunk->body.vel.z += 2.0f;
}

extern GameObject::resourceMap scorpionResourceMap[];
extern const float D_00480D68;
extern const float D_00480D6C;
extern const float D_00480D70;
extern const float D_00480D74;
extern const float D_00480D78;
void objectAddToSlowRunList(GameObject *o);

// NONMATCHING: 176/180 identical. Retail loads the 0.5 for $f22 one instruction later and keeps the state store in the
// delay slot of setParameters; the locals below get the constants close but not into those slots.
#ifdef NONMATCHING
Scorpion::Scorpion(Point3 pos, short h, char **tags) : Creature(pos, h, scorpionResourceMap, 10.0f, tags)
{
    c28 = 0x46;
    radius = 30.0f;
    createdFrame = frameNm;
    turnSpeed = D_00480D68;
    fAC = 0x12;
    flags64 |= 0x8000001000LL;
    fD8 = 1;
    moveSpeed = 0;
    damageTaken = 0;
    active = 0;
    state = 0;
    float ev = D_00480D70;
    setParameters(D_00480D6C, D_00480D68, 1.0f, 1.0f, 1.0f, 1);
    float half = 0.5f;
    chunkSet = 0;
    f58[2] = D_00480D74;
    speedScale = (float)((int)(eRand() % 6) * D_00480D78 + 0.75);
    radius *= speedScale;
    variant = eRand() & 1;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[16].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(5, ev, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, ev, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(7, ev, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, ev, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xB, half, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xC, half, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
#endif

extern const float D_00480D7C;
extern const float D_00480D80;
extern const float D_00480D84;
extern const float D_00480D88;
extern const float D_00480D8C;
extern const float D_00480D90;
extern const float D_00480D94;
extern const float D_00480D98;
extern const float D_00480D9C;
extern const float D_00480DA0;
extern const float D_00480DA4;
extern const float D_00480DA8;
extern const float D_00480DAC;
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);

// NONMATCHING: 253/255 identical. In state 10 retail loads the third treasure float before `move a0,s1` and fills the call delay
// slot with the move; ours swaps those two.
#ifdef NONMATCHING
void Scorpion::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 0x3C + 0x78);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, D_00480D7C, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[18].anim, D_00480D80, 0x803);
        break;
    case 3:
        resetRouting();
        animAddTransitionTo(&animation, (AnimationHeader *)resources[19].anim, D_00480D84, 0x803);
        break;
    case 5:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[17].anim, D_00480D88, 3);
        break;
    case 6: {
        float t = D_00480D8C;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[17].anim, t, 3);
        if (eRand() % 6 != 0) {
            animAddOneShot(&animation, (AnimationHeader *)resources[5 + eRand() % 3].anim, t, t, 8);
        } else {
            newState = 0xD;
            animAddOneShot(&animation, (AnimationHeader *)resources[8].anim, t, t, 8);
        }
        f100 = (GameObject *)(eRand() % 0x14);
        break;
    }
    case 14: {
        float t = D_00480D90;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[17].anim, t, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[13].anim, t, t, 0x808);
        break;
    }
    case 15: {
        float t = D_00480D94;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[17].anim, t, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[14].anim, t, t, 0x808);
        break;
    }
    case 9:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, D_00480D98, 3);
        break;
    case 8:
        if (state == 9 || (state == 6 && (animation.status & 8)))
            newState = state;
        else
            animAddOneShot(&animation, (AnimationHeader *)resources[15].anim, D_00480D9C, D_00480D9C, 0x10);
        break;
    case 10:
        if (eRand() % 3 == 0)
            loseBodyPart(eRand() % 6);
        dropTreasure(pos, heading, 36.0f, 2.0f, D_00480DA0, D_00480DA4, D_00480DA8, 0.25f, "poisongland");
        animAddTransitionTo(&animation, (AnimationHeader *)resources[11 + (eRand() & 1)].anim, D_00480DAC, 0x806);
        vfnC0();
        break;
    }
    state = newState;
}
#endif

extern int gameDifficulty;
void floorAdd(Point3 pos, short heading, float size, int a, int b);
void objectRemoveFromRunList(GameObject *o);

// NONMATCHING: 97/361 identical, size 0x5cc vs 0x5b0. Retail's stack frame is 16 bytes larger and the branch shapes in
// the state cases (inverted beqzl/bnezl) differ from ours; not tuned further.
#ifdef NONMATCHING
void Scorpion::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    if (!objectActivationCheck(600))
        return;
    int adv = creatureAdvanceAnimation(1.0f);
    slideBack(0.5f);
    vfn19b();
    switch (state) {
    case 0:
        if (enemyInZone(400.0f, 0x7FFF) || enemyInZone(500.0f, 0x3E80))
            setState(3);
        else if ((int)f100 < stunStart)
            setState(1);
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
        if (!enemies.first)
            setState(0);
        else if (enemyInZone(radius + 20.0f, 0x1770))
            setState(6);
        else if (enemyInZone(radius + 20.0f, 0x7FFF))
            turnToFaceEnemy();
        else
            steerAndRouteToEnemy();
        break;
    case 5:
        if (enemyInZone(radius + 20.0f, 0x1770))
            setState(6);
        else if (bExitStatePersueIdle())
            setState(3);
        break;
    case 6:
    case 13:
        if (enemies.first) {
            if (adv & 1) {
                if (state == 0xD) {
                    item::description d;
                    if (gameDifficulty == 2) {
                        statA /= 4;
                        statB /= 4;
                    } else if (gameDifficulty == 3) {
                        statA /= 8;
                        statB /= 8;
                    }
                    for (int i = 0; i < 4; i++) {
                        if (d.attributes[i].type == -1 || d.attributes[i].type == 0x17) {
                            d.attributes[i].type = 0x17;
                            d.attributes[i].v2 = 0;
                            d.attributes[i].value = statA;
                            d.attributes[i].v1 = statB;
                            break;
                        }
                    }
                    produceMeleeDamage(36.0f, statA, statB, statC, 0x10004, &d);
                } else {
                    produceMeleeDamage(36.0f, statA, statB, statC, 8, 0);
                }
            }
            if (animation.status & 8)
                turnToFaceEnemy();
        }
        if (!(animation.status & 8))
            f100 = (GameObject *)((int)f100 - 1);
        if ((int)f100 <= 0) {
            unsigned r = eRand();
            if (r & 1)
                setState(14);
            else if (r & 2)
                setState(15);
            else
                setState(3);
        }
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
        if (adv & 1) {
            if (flags & 2)
                return;
            Point3 p;
            p.x = pos.x + icos(heading);
            p.y = pos.y + isin(heading);
            p.z = pos.z;
            short ang = eRand();
            floorAdd(p, ang, (float)(int)(eRand() % 10 + 25), 6, 1);
        }
        break;
    case 14:
    case 15: {
        Point3 none;
        none.x = 0.0f;
        none.z = 0.0f;
        none.y = 0.0f;
        move2(none);
        if (!(animation.status & 8))
            setState(3);
        break;
    }
    }
}
#endif

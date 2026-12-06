// Unit main/Cyclops.
#include "monsters.h"
#include "gameobject.h"

// Reads the creature's state; a cyclops that was in state 10 comes back with its c28 byte at 0x78.
int Cyclops::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    if (state == 10)
        c28 = 0x78;
    return buf - start;
}

void *blockAlloc(int size);

// Item 1 (its weapon, the two chunk bits 0x30) is knocked off: whatever chunks that hides fall away as a physical prop,
// and the active chunks are worked out again.
void Cyclops::dropItem(int item)
{
    long long dropped = 0;
    if (item == 1) {
        dropped = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
        chunkSet &= ~0x30;
        dropped ^= modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    }
    if (dropped) {
        PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
        if (prop)
            new (prop) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                              (char *)resources[1].id, (char *)resources[2].id, dropped, 0x4001, 0, 1.0f);
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
}

extern ParticleDef hitParticleDust2_007D70C0;

extern GameObject::resourceMap cyclopsResourceMap[][27];
void objectAddToSlowRunList(GameObject *o);

Cyclops::Cyclops(Point3 pos, short h, char **tags, int kind)
    : Creature(pos, h, cyclopsResourceMap[kind], (float)(int)(eRand() % 14 + 4), tags)
{
    c28 = 0x37;
    turnSpeed = 1.2f;
    radius = 35.0f;
    createdFrame = frameNm;
    flags64 |= 0x8801LL << 18;
    moveSpeed = 0;
    active = 0;
    state = 0;
    f3C0 = 0;
    setParameters(7.2f, 1.3f, 5.4f, 1.0f, 1.0f, 1);
    chunkSet = 0;
    int r = eRand();
    if (r & 1)
        chunkSet |= 1;
    if (r & 2)
        chunkSet |= 2;
    if (r & 4)
        chunkSet |= 4;
    if (r & 8)
        chunkSet |= 8;
    if (r & 0x10)
        chunkSet |= 0x10;
    else
        chunkSet |= 0x20;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[13].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, 0.6f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.5f, 1, 1.5f, 2, 2.5f, 4, 0.0f, 0);
    setAnimEventFlags(5, 0.6f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.6f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(9, 0.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x10, 0.2f, 4, 0.8f, 8, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x12, 3.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}

#ifdef NONMATCHING
// Draft, frame size (0xB0) and logic agree, registers do not: retail keeps a second copy of &vel in s6 (the rejection
// loop writes through s3, the scaling and the call use s6) and one more saved register; ours folds the two pointers and
// hoists the particle def's address into s8.

// 50 dust particles thrown out of `at`: a random direction inside the unit sphere, 3.45 times as fast, from a point
// scattered around `at` by up to 50 units on a random heading and 10 up or down.
void Cyclops::generateDust(Point3 at)
{
    Point3 base = at;
    Point3 *b = &base;
    int i = 0;
    do {
        Point3 vel;
        Point3 p;
        Point3 *pp = &p;
        Point3 *pv = &vel;
        Point3 *d = &vel;
        do {
            d->x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            d->y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            d->z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (d->x * d->x + d->y * d->y + d->z * d->z > 1.0f);
        i++;
        pv->x *= 3.45f;
        vel.y *= 3.45f;
        vel.z *= 3.45f;
        short ang = eRand();
        p.x = (float)(eRand() % 50) * icos(ang);
        p.y = (float)(eRand() % 50) * isin(ang);
        p.z = (float)(eRand() % 20 - 10);
        pp->x += b->x;
        p.y += b->y;
        p.z += b->z;
        P_AddParticle(&hitParticleDust2_007D70C0, pp, pv, 0.0f);
    } while (i < 50);
}
#endif

void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void animGlobalSync(AnimationState *a);

void Cyclops::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 0x3C + 0x78);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[13].anim, 0.3f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(300);
        moveSpeed = 0.0f;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, 0.3f, 0x803);
        animGlobalSync(&animation);
        break;
    case 2:
        resetRouting();
        moveSpeed = 0.0f;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, 0.3f, 0x803);
        animGlobalSync(&animation);
        break;
    case 7:
        resetRouting();
        animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, 0.3f, 0x803);
        animGlobalSync(&animation);
        moveSpeed = 0.0f;
        f100 = (GameObject *)(stunStart + 0x3C);
        break;
    case 3:
        resetRouting();
        if (state != 3 && state != 6 && state != 13 && state != 14 && state != 15 && state != 16) {
            animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, 0.3f, 0x803);
            animGlobalSync(&animation);
        }
        break;
    case 5:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[12].anim, 0.1f, 3);
        break;
    case 6:
        animAddOneShot(&animation, (AnimationHeader *)resources[3].anim, 0.1f, 0.1f, 8);
        break;
    case 13:
        if (enemies.first) {
            GameObject *e = (GameObject *)enemies.first->object;
            if ((short)(iatan2(e->pos.y - pos.y, e->pos.x - pos.x) - heading) > 0)
                animAddOneShot(&animation, (AnimationHeader *)resources[5].anim, 0.1f, 0.1f, 8);
            else
                animAddOneShot(&animation, (AnimationHeader *)resources[6].anim, 0.1f, 0.1f, 8);
        }
        break;
    case 14:
        animAddOneShot(&animation, (AnimationHeader *)resources[8].anim, 0.1f, 0.1f, 8);
        break;
    case 15:
        animAddOneShot(&animation, (AnimationHeader *)resources[9].anim, 0.1f, 0.1f, 8);
        break;
    case 16:
        animAddOneShot(&animation, (AnimationHeader *)resources[4].anim, 0.1f, 0.1f, 8);
        f3C0 = stunStart + 0x258;
        break;
    case 9:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[13].anim, 0.3f, 3);
        break;
    case 8:
        if (state == 9 || (state == 6 && (animation.status & 8)))
            newState = state;
        else
            animAddOneShot(&animation, (AnimationHeader *)resources[11].anim, 0.1f, 0.1f, 0x10);
        break;
    case 10:
        c28 = 0x78;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[18].anim, 0.3f, 6);
        dropTreasure(pos, heading, 36.0f, 2.0f, 1.6f, 0.6f, 1.6f, 0.25f, 0);
        vfnC0();
        break;
    }
    state = newState;
}

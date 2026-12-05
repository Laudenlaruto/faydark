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

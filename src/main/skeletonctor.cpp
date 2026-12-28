// Skeleton's constructor (main/Skeleton), on its own.
#define SKELETON_CTOR           // its declaration in monsters.h
#include "monsters.h"
#include "gameobject.h"

int strticmp(const char *a, const char *b);
void objectAddToSlowRunList(GameObject *o);
extern int resourceFrame;
extern GameObject::resourceMap skeletonResourceMap[][8];
extern GameObject::resourceMap skeletonResMap[];    // the weapons, and 13 animations for each kind of them
extern char D_00473F20[];       // "skeletonred"
extern char D_00473F30[];       // "skeletonblue"
extern char D_00473F40[];       // "skeletonswordohwred"
extern char D_00473F58[];       // "skeletonswordohwblue"
extern char D_00473F70[];       // "skeletonsworddhwred"
extern char D_00473F88[];       // "skeletonsworddhwblue"
extern char D_00473FA0[];       // "skeletonaxered"
extern char D_00473FB0[];       // "skeletonaxeblue"
extern char D_00473FC0[];       // "skeletonspearred"
extern char D_00473FD8[];       // "skeletonspearblue"
extern char D_00473FF0[];       // "skeletonbowred"
extern char D_00474000[];       // "skeletonbowblue"
extern char D_00474010[];       // "skeletonswordohw"
extern char D_00474028[];       // "skeletonsworddhw"
extern char D_00474040[];       // "skeletonaxe"
extern char D_00474050[];       // "skeletonspear"
extern char D_00474060[];       // "skeletonbow"

inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

// A skeleton of a random kind (f3C8: sword and shield, two swords, axe, spear, bow) unless its name says which, and which side it is on (f3CC); then the
// weapon it holds (f3D0) and what is left of its armour (chunkSet).
Skeleton::Skeleton(Point3 at, short h, char **tags, char *name, int look) : Creature(at, h, skeletonResourceMap[look], 10.0f, tags)
{
    if ((int)skeletonResMap[0].anim != resourceFrame) {
        for (int i = 1; skeletonResMap[i].id; i++)
            skeletonResMap[i].anim = (AnimData *)lumpFindResource((char *)skeletonResMap[0].id, (char *)skeletonResMap[i].id);
        skeletonResMap[0].anim = (AnimData *)resourceFrame;
    }
    c28 = 0x14;
    moveSpeed = 0.0f;
    turnSpeed = 1.2f;
    radius = 18.0f;
    createdFrame = frameNm;
    flags64 |= 0x10000;
    fAC = 0x10;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    f58[3] = 1.0f;
    f58[2] = 1.0f;
    f3C8 = eRand() % 5;
    f3CC = 0;
    if (!strticmp(name, D_00473F20)) {
        f3CC = 2;
    } else if (!strticmp(name, D_00473F30)) {
        f3CC = 1;
    } else if (!strticmp(name, D_00473F40)) {
        f3C8 = 0;
        f3CC = 2;
    } else if (!strticmp(name, D_00473F58)) {
        f3C8 = 0;
        f3CC = 1;
    } else if (!strticmp(name, D_00473F70)) {
        f3CC = 2;
        f3C8 = 1;
    } else if (!strticmp(name, D_00473F88)) {
        f3CC = 1;
        f3C8 = 1;
    } else if (!strticmp(name, D_00473FA0)) {
        f3CC = 2;
        f3C8 = 2;
    } else if (!strticmp(name, D_00473FB0)) {
        f3CC = 1;
        f3C8 = 2;
    } else if (!strticmp(name, D_00473FC0)) {
        f3CC = 2;
        f3C8 = 3;
    } else if (!strticmp(name, D_00473FD8)) {
        f3CC = 1;
        f3C8 = 3;
    } else if (!strticmp(name, D_00473FF0)) {
        f3CC = 2;
        f3C8 = 4;
    } else if (!strticmp(name, D_00474000)) {
        f3CC = 2;
        f3C8 = 4;
    } else if (!strticmp(name, D_00474010)) {
        f3C8 = 0;
    } else if (!strticmp(name, D_00474028)) {
        f3C8 = 1;
    } else if (!strticmp(name, D_00474040)) {
        f3C8 = 2;
    } else if (!strticmp(name, D_00474050)) {
        f3C8 = 3;
    } else if (!strticmp(name, D_00474060)) {
        f3C8 = 4;
    }
    fD0 = 0;
    switch (f3C8) {
    case 0:
        if (randf(this) < 0.099995f)
            fD0 = 1;
        if ((unsigned short)(eRand() & 1))
            f3D0 = 0x4D;
        else
            f3D0 = 0x4F;
        f460 = (eRand() & 1) * 2 + 0x5B;
        break;
    case 1:
        if (randf(this) < 0.099995f)
            fD0 = 1;
        f3D0 = 0x59;
        break;
    case 2:
        if (randf(this) < 0.099996f)
            fD0 = 1;
        if ((unsigned short)(eRand() & 1))
            f3D0 = 0x55;
        else
            f3D0 = 0x57;
        break;
    case 3:
        if (randf(this) < 0.1f)
            fD0 = (eRand() & 1) + 1;
        if ((unsigned short)(eRand() & 1))
            f3D0 = 0x5F;
        else
            f3D0 = 0x61;
        break;
    case 4:
        if (randf(this) < 0.099998f)
            fD0 = (eRand() & 3) + 1;
        f464 = false;
        f3D0 = 0x53;
        break;
    }
    chunkSet = 0;
    int r = eRand();
    if (r & 1)
        chunkSet |= 1 << (eRand() % 3);
    if (f3C8 != 4) {
        if (r & 2)
            chunkSet |= 1 << (eRand() % 12 + 9);
    } else {
        chunkSet |= 0x80;
    }
    if (!(chunkSet & 0x4000))
        chunkSet |= 1 << (eRand() % 5 + 21);
    chunkSet |= 1 << ((eRand() & 1) + 5);
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    initType(false);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)skeletonResMap[f3C8 * 13 + 8].anim, 1);
    setState(0);
    objectAddToSlowRunList(this);
    setAnimEventFlagsResMap(skeletonResMap, 1, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 2, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 3, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 14, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 15, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 16, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 27, 0.3f, 1, 0.9f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 28, 0.3f, 1, 0.9f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 29, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 40, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 41, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 42, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 53, 0.2f, 2, 1.3f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 54, 0.2f, 2, 1.3f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlagsResMap(skeletonResMap, 55, 0.2f, 2, 1.3f, 1, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}

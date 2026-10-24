// Props: physical objects in the world (original unit main/Prop).
#ifndef PROP_H
#define PROP_H

#include "item.h"

void *blockAlloc(int size);     // mem.h

// Only the parts known so far; derives from GameObject in the original (the
// base is still declared piecemeal in several .cpp files).
class PhProp {
public:
    PhProp(Point3 pos, char *model, char *anim, char *anim2, long a, int flags, item::description *d, float scale);
    void setOnFire(int f);
    void initStuff(int flags);

    static void *operator new(unsigned int n) { return blockAlloc(n); }
    static void *operator new(unsigned int n, void *p) { return p; }

    char pad000[0xFC];
    float velX;                 // 0xFC
    float velY;                 // 0x100
    char pad104[0x23A - 0x104];
    char onFire;                // 0x23A
    char pad23B[0xD];           // size 0x248
};

// A pile of gold on the floor (size 0xC0).
class Gold {
public:
    Gold(Point3 pos, int amount);

    static void *operator new(unsigned int n) { return blockAlloc(n); }
    static void *operator new(unsigned int n, void *p) { return p; }

    char pad000[0xC0];
};

struct _worldHeader;
extern _worldHeader *world;
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);

#endif

// Creature: the base class of monsters and players (GameObject -> Creature).
// Original translation unit: main/Creature (0x00108528-0x00113CE0).
//
// Only the parts of the layout the decompiled functions touch are named; the
// rest is padding. GCC 2 puts the vptr at the point of the first virtual
// declaration, which is why it shows up at 0x48 below.
#ifndef CREATURE_H
#define CREATURE_H

#include "item.h"

struct AnimationState;
class GameObject;

struct ListNode {
    char pad00[0xC];
    GameObject *object;         // 0x0C
};

struct ListHead {
    ListNode *first;
};

class GameObject {
public:
    char pad00[0xC];
    int flags;                  // 0x0C: bit 1 deletable, bit 5 charmable, bit 14 dying
    Point3 pos;                 // 0x10
    char pad1C[0x48 - 0x1C];

    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn19b();
    virtual int turnToFace(int what, Point3 target);    // vtable slot 0xB0
    virtual void vfn21(int arg);                        // vtable slot 0xB8

    void genericMove(Point3 delta, GameObject *other);
    char *findTagString(char *key, int index);
};

class Creature : public GameObject {
public:
    char miniboss;              // 0x4C
    char pad4D[0x120 - 0x4D];
    char animation[0x23A - 0x120]; // 0x120: AnimationState
    char processing;            // 0x23A
    char pad23B;
    short state;                // 0x23C
    char pad23E[0x240 - 0x23E];
    ListHead enemies;           // 0x240
    char pad244[0x308 - 0x244];
    Point3 home;                // 0x308
    float homeRadius;           // 0x314
    short charmTimer;           // 0x318
    short stateTimer;           // 0x31A
    short confuseTimer;         // 0x31C
    char pad31E[0x324 - 0x31E];
    int stunEnd;                // 0x324
    int stunStart;              // 0x328

    void initMiniboss();
    const char *getMinibossName();
    void move(Point3 delta);
    int bExitStatePersueIdle();
    void charm(int duration);
    void confuse(int duration);
    void stun(int duration);
    void death();
    int enemyInZone(float radius, short zone);
    int objectInZone(GameObject *o, float radius, short zone);
    int turnToFaceEnemy();
    int setStateProcessing(int *state);
    int bFarFromHome();
};

void creatureGetParams();
void listDestroy(ListHead *l);
void scriptStart(char *name);
void animSetToEnd(AnimationState *a);
void objectAddToDeleteList(GameObject *o);

extern const char D_00460750[];  // "Pablo The Great"
extern const char D_00460798[];  // "deathScript"
extern const char D_004607A8[];  // "dropitem"

#endif

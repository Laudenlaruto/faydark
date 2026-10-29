// Cat (main/Cat): a Creature with a run/walk animation blend and a turn lean.
#ifndef CAT_H
#define CAT_H

#include "creature.h"

class Cat : public Creature {
public:
    int skin;                   // 0x3C0: index of the texture in resources[2...]
    int running;                // 0x3C4: 1 while in the run state
    int f3C8;                   // 0x3C8
    int f3CC;                   // 0x3CC
    int leanInt;                // 0x3D0: lean as fixed point
    float lean;                 // 0x3D4
    float leanVel;              // 0x3D8

    // fields of the embedded AnimationState (0x120)
    char &animMode() { return ((char *)&animation)[0x124 - 0x120]; }
    float &walkWeight() { return *(float *)((char *)&animation + 0x170 - 0x120); }
    float &runWeight() { return *(float *)((char *)&animation + 0x190 - 0x120); }

    Cat(Point3 pos, short heading, char **tags);
    int readyToSwitch();
    void addTurnAnimation();
    void subTurnAnimation();
    void msg_collision(GameObject *other);
    void msg_draw();
    void switchToRun();
};

extern GameObject::resourceMap catResourceMap[];
extern const char D_00485150[];  // "type"
void objectAddToSlowRunList(GameObject *o);

extern const float D_00480CB4;
extern const float D_00480CB8;
extern const float D_00480CBC;
extern const float D_00480CC0;
extern const float D_00480CC4;

#endif

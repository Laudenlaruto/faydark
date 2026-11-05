// Cat (main/Cat): a Creature with a run/walk animation blend and a turn lean.
#ifndef CAT_H
#define CAT_H

#include "creature.h"

struct AnimBlock {
    int w[8];
};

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

    // the 32-byte block at animation+0x08 that survives animResetFramestates, and its copy at +0x88
    AnimBlock &keptBlock() { return *(AnimBlock *)((char *)&animation + 0x128 - 0x120); }
    AnimBlock &blendBlock() { return *(AnimBlock *)((char *)&animation + 0x1A8 - 0x120); }
    float &blendWalk() { return *(float *)((char *)&animation + 0x1B0 - 0x120); }
    float &blendSpeed() { return *(float *)((char *)&animation + 0x1B4 - 0x120); }
    float &blendRun() { return *(float *)((char *)&animation + 0x1B8 - 0x120); }

    unsigned short animFlags() { return *(unsigned short *)((char *)&animation + 0x126 - 0x120); }
    float slideClamp() { return *(float *)((char *)&animation + 0x150 - 0x120); }
    void setSlideClamp(float v) { *(float *)((char *)&animation + 0x150 - 0x120) = v; }
    void setSlideRate(float v) { *(float *)((char *)&animation + 0x154 - 0x120) = v; }

    Cat(Point3 pos, short heading, char **tags);
    void setState(int newState);
    GameObject *clone();
    void msg_run();
    int readyToSwitch();
    void addTurnAnimation();
    void subTurnAnimation();
    void msg_collision(GameObject *other);
    void msg_draw();
    void switchToWalk();
    void switchToRun();
};

void animAddHairy(AnimationState *a, AnimationHeader *h, float f0, float f1, float f2, float f3, float f4, int mode);

extern GameObject::resourceMap catResourceMap[];
extern const char D_00485150[];  // "type"
void objectAddToSlowRunList(GameObject *o);

void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
extern const float D_00480C94;
extern const float D_00480C98;
extern const float D_00480C9C;
extern const float D_00480CA0;
extern const float D_00480CA4;
extern const float D_00480CA8;
extern const float D_00480CAC;
extern const float D_00480CB0;
extern const float D_00480CB4;
extern const float D_00480CB8;
extern const float D_00480CBC;
extern const float D_00480CC0;
extern const float D_00480CC4;

#endif

// BlackWidow's constructor (main/BlackWidow), on its own.
#define BLACKWIDOW_CTOR         // its declaration in monsters.h
#define WEB_USER                // Web in full
#include "monsters.h"
#include "web.h"
#include "gameobject.h"

extern "C" char *strstr(const char *a, const char *b);
int strticmp(const char *a, const char *b);
void animRandomizeTime(AnimationState *a);
void objectAddToSlowRunList(GameObject *o);
extern char D_0046FFE0[];       // "blackwidowpit"
extern GameObject::resourceMap blackWidowResourceMap[];

#ifdef NONMATCHING
// The same as retail with the radius set twice, as below: 18 like the other creatures and then its own. The compiler drops the first store; all that is
// left of it in retail is that $f0 is not used in the whole block (the constants begin with $f1). Without that line the code is the same but for eight
// register names.
// The widow; the one of the pit waits (state 16) until it is called.
BlackWidow::BlackWidow(Point3 pos, short h, char **tags, char *name)
    : Creature(pos, h, blackWidowResourceMap, (float)(int)((eRand() & 7) + (eRand() & 7) + 0x20), tags), web(0x23, 0xB4)
{
    heading = h;
    moveSpeed = 140.0f;
    turnSpeed = 0.7f;
    radius = 18.0f;
    createdFrame = frameNm;
    radius = 15.0f;
    speedScale = 0.5f;
    fAC = 0x12;
    flags64 |= 0x8000001000LL;
    f58[2] = 0.9f;
    active = 0;
    state = 0;
    f3CC = 0;
    f3C0 = 0;
    setParameters(1.0f, 1.2f, 1.0f, 1.0f, 1.0f, 1);
    animInitState(&animation);
    if (strticmp(name, D_0046FFE0) == 0) {
        animAdd(&animation, (AnimationHeader *)resources[18].anim, 4);
        flags |= 1;
        flags64 |= 0x01200800LL;
        state = 0x10;
    } else {
        animAdd(&animation, (AnimationHeader *)resources[14].anim, 1);
        animRandomizeTime(&animation);
        state = 0;
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 0);
    objectAddToSlowRunList(this);
    setAnimEventFlags(0x10, 0.4f, 1, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(4, 0.5f, 2, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(6, 0.2f, 2, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(8, 0.3f, 4, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(9, 0.3f, 4, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(10, 0.3f, 4, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(11, 0.3f, 4, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(0x12, 2.3f, 1, 0, 0, 0, 0, 0, 0);
    finishConstruction();
}
#endif

// Spider's constructor (main/Spider), on its own.
#define SPIDER_CTOR             // its declaration in monsters.h
#define WEB_USER                // Web in full
#include "monsters.h"
#include "web.h"
#include "gameobject.h"

extern "C" char *strstr(const char *a, const char *b);
int strticmp(const char *a, const char *b);
void animRandomizeTime(AnimationState *a);
void objectAddToSlowRunList(GameObject *o);
extern char D_00485308[];       // "ice"
extern char D_00485310[];       // "tower"
extern char levelName[];        // (the short name of the level at 0x51)
extern GameObject::resourceMap spiderResourceMap[];

#ifdef NONMATCHING
// All 136 instructions; six differ in the names of the registers of the constants 80, 0.7 and 48 ($f1, $f2, $f0 in retail, $f0, $f1, $f2 here). With a
// first `radius = 18.0f;` as in blackwidowctor.cpp only the 48 is left ($f0, here $f3).
// The spider of the ice (kind 1) and of the tower (2) look different; which it is the name of the level says.
Spider::Spider(Point3 pos, short h, char **tags)
    : Creature(pos, h, spiderResourceMap, (float)(int)((eRand() & 7) + (eRand() & 7) + 0x20), tags)
{
    moveSpeed = 80.0f;
    turnSpeed = 0.7f;
    radius = 48.0f;
    createdFrame = frameNm;
    heading = h;
    active = 0;
    state = 0;
    setParameters(8.0f, 1.0f, 1.6f, 1.6f, 5.5f, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[7].anim, 1);
    animRandomizeTime(&animation);
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 0);
    objectAddToSlowRunList(this);
    resources[9].anim->events[0].time = 0.3f;
    resources[9].anim->events[0].flags = 2;
    resources[9].anim->events[1].time = 0.3f;
    resources[9].anim->events[1].flags = 1;
    resources[12].anim->events[0].time = 0.01f;
    resources[12].anim->events[0].flags = 1;
    resources[11].anim->events[0].time = 0.4f;
    resources[11].anim->events[0].flags = 4;
    resources[11].anim->events[1].time = 0.4f;
    resources[11].anim->events[1].flags = 1;
    if (strstr(levelName + 0x51, D_00485308)) {
        kind = 1;
        f58[1] = 1.0f;
        f58[2] = -1.0f;
    } else if (strstr(levelName + 0x51, D_00485310)) {
        kind = 2;
    }
}
#endif

// SmallSpider's constructor (main/Spider), on its own.
#define WEB_USER                // Web in full
#include "monsters.h"
#include "web.h"
#include "gameobject.h"

extern "C" char *strstr(const char *a, const char *b);
int strticmp(const char *a, const char *b);
void animRandomizeTime(AnimationState *a);
void objectAddToSlowRunList(GameObject *o);
extern GameObject::resourceMap smallSpiderResourceMap[];

// The same as retail with the radius and the speed set twice, as below: first the radius of the other creatures, 18, then its own. The compiler drops the first stores; all that is
// left of it in retail is that $f0 is not used in the whole block (the constants begin with $f1). Without them the code is the same but for eight
// register names. The values set first are a guess. Accepted by the owner on 2026-12-30.
SmallSpider::SmallSpider(Point3 pos, short h, char **tags) : Creature(pos, h, smallSpiderResourceMap, 1.0f, tags)
{
    moveSpeed = 50.0f;
    turnSpeed = 0.7f;
    radius = 18.0f;
    createdFrame = frameNm;
    radius = 5.0f;
    speedScale = 0.2f;
    moveSpeed = 50.0f;
    heading = h;
    species = 0x12;
    flags64 |= 0x8004001000LL;
    resist[2] = 1.0f;
    active = 0;
    state = 0;
    setParameters(0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 1);
    animAdd(&animation, (AnimationHeader *)resources[7].anim, 1);
    animRandomizeTime(&animation);
    state = 0;
    objectAddToSlowRunList(this);
    finishConstruction();
}

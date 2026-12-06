// Unit main/Wraith.
#include "monsters.h"

void modelSetFade(char fade);
void modelResetOptionalParams();

extern GameObject::resourceMap wraithResourceMap[];
void objectAddToSlowRunList(GameObject *o);

#ifdef NONMATCHING
// 111/132 aligned, 0x208 vs 0x210: retail zeroes list3C8 right after the Creature constructor (a member initialiser) as
// well as in the body, and schedules the constant loads after the stores; ListHead() is empty here so only one store is emitted.
Wraith::Wraith(Point3 pos, short h, char **tags) : Creature(pos, h, wraithResourceMap, (float)(int)(eRand() % 14 + 4), tags)
{
    float ev = 0.3f;
    list3C8.first = 0;
    c28 = 0x14;
    fade = 100;
    list3C8.first = 0;
    radius = 18.0f;
    createdFrame = frameNm;
    turnSpeed = 1.2f;
    moveSpeed = 140.0f;
    damageTaken = 0;
    active = 0;
    state = 0;
    f58[2] = 1.0f;
    f58[3] = 1.0f;
    f58[4] = ev;
    setParameters(1.4f, 1.4f, 1.3f, 1.0f, 1.0f, 1);
    homeRadius = 600.0f;
    fAC = 0x10;
    flags64 |= 0x400200000LL;
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[19].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, ev, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(5, 0.4f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    listOnewayLink((ListHead *)&s_rWraithList[s_wraithCount], (ListHead *)this, this);
    s_wraithCount++;
    finishConstruction();
}
#endif

// A wraith that is being fought by something else, and is much farther from it than this one, lets go of its target.
int Wraith::isEnemy(GameObject *other)
{
    int found = 0;
    if (other) {
        for (int i = 0; i < s_wraithCount; i++) {
            if (s_rWraithList[i]) {
                Wraith *w = (Wraith *)s_rWraithList[i]->object;
                if (w == this) {
                    found = 1;
                } else if (w->enemies.first && w->enemies.first->object == other) {
                    float near = dist2D(&pos, &other->pos);
                    float far = dist2D(&w->pos, &other->pos);
                    if (near * 3.0f < far || (near < far && found == 1)) {
                        listDestroy(&w->enemies);
                        ((Wraith *)s_rWraithList[i]->object)->enemies.first = 0;
                    } else {
                        return 0;
                    }
                }
            }
        }
    }
    return Creature::isEnemy(other);
}

// Draws the wraith at its fade, not at all once it has faded out.
void Wraith::msg_draw()
{
    modelSetFade(fade);
    if (fade < 0x62)
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    modelResetOptionalParams();
}

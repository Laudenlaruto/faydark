// Unit main/Critter.
#include "monsters.h"

__listNode *listOnewayLink(ListHead *a, ListHead *b, void *obj);
void modelSetFade(char fade);
void modelResetOptionalParams(void);

// Draws the critter lifted by `lift`; while it dies (states 14 and 16) it is faded out by half of that lift and not drawn at all
// once the fade is 0x62 or more.
void Critter::msg_draw()
{
    Point3 saved = pos;
    pos.z += lift;
    if (state == 14 || state == 16) {
        int fade = (int)(lift * 0.5f);
        modelSetFade(fade);
        if (fade < 0x62)
            draw(model, texture, 0);
        modelResetOptionalParams();
    } else
        draw(model, texture, 0);
    pos = saved;
}

// Touching a critter: one that is dying (state 12) ignores it, one that is frightened (13) calms down into state 14, and an idle
// one (state 0 or 1) with f3CC (at 0x428) set remembers what touched it as an enemy and goes to state 7.
void Critter::msg_collision(GameObject *other)
{
    if (state == 12)
        return;
    if (state == 13) {
        setState(14);
        return;
    }
    if ((unsigned short)state < 2) {
        if (!f3CC)
            return;
        if (other)
            listOnewayLink(&enemies, (ListHead *)other, other);
        setState(7);
    }
}

void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
extern const char D_00485190[];  // "path"

// The critter's states: 0 and 1 idle / wander (both pick when to move next), 7 flee, 12 idle animation, 13 and 15 the
// attack animation (15 also resets the lift), 14 and 16 the dying ones. A critter with a "path" tag always goes to 12 first;
// states 13-16 can only move among themselves (13 -> 14, 15 -> 16). Any other state keeps the current one.
void Critter::setState(int newState)
{
    if (newState != 12 && findTagString((char *)D_00485190, 0))
        newState = 12;
    if (state == 13 && (unsigned)(newState - 13) >= 2)
        newState = 13;
    else if (state == 14)
        newState = 14;
    if (state == 15 && (unsigned)(newState - 15) >= 2)
        newState = 15;
    else if (state == 16 && (unsigned)(newState - 15) >= 2)
        newState = 16;
    switch (newState) {
    case 12:
        animAddTransitionTo(&animation, anim420, 0.01f, 0x803);
        break;
    case 0:
        f100 = (GameObject *)(stunStart + f400 + eRand() % 0x78);
        f408 = stunStart + f404 + eRand() % 0x3C;
        animAddTransitionTo(&animation, anim414, 0.3f, 3);
        break;
    case 1:
        f100 = (GameObject *)(stunStart + f3FC + eRand() % 0x78);
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        if ((flags64 & 0xC00000) && anim424)
            animAddTransitionTo(&animation, anim424, 0.1f, 0x803);
        else
            animAddTransitionTo(&animation, anim420, 0.1f, 0x803);
        break;
    case 7:
        if (!f3CC)
            newState = state;
        else {
            f100 = (GameObject *)(stunStart + eRand() % 0x78 + 0x3C);
            resetRouting();
            animAddTransitionTo(&animation, (AnimationHeader *)f3CC, 0.01f, 0x803);
        }
        break;
    case 15:
        if (f434 & 1)
            lift = 0.0f;
    case 13:
        f100 = (GameObject *)(stunStart + 0x12C);
        f408 = stunStart + f404 + eRand() % 0x3C;
        animAddTransitionTo(&animation, anim42C, 0.3f, 3);
        break;
    case 14:
    case 16:
        f100 = (GameObject *)stunStart;
        flags |= 1;
        animAddTransitionTo(&animation, anim430, 0.01f, 0x803);
        break;
    default:
        newState = state;
        break;
    }
    state = newState;
}

// Unit main/Container.
#include "gameobject.h"
#include "trigger.h"
#include "timer.h"

void objectAddToRunList(GameObject *obj);
extern const char D_004853A0[];     // "onOnly"
extern const char D_004853A8[];     // "offOnly"
extern const char D_004853E0[];     // "time"
extern const float D_00481598;      // the time step of a frame

// FAKEMATCH-free draft, matches with these declared in Lever (gameobject.h): `void msg_run(); int msg_load(char *buf);`
// and the fields renamed level (0x4C), dir (0x50, signed char), active (0x51, signed char). Declaring them there changes
// peerMsg's code (header fragility), so they stay out of the build.
#ifdef NONMATCHING
// Swings on and off while active; at either end it sends the actions (on, or off when it was swinging down), unless the
// "onOnly" or "offOnly" tag forces the side, and leaves itself ready (flag 0x100000) when not forced.
void Lever::msg_run()
{
    int changed = 0;
    if (active) {
        level += dir * 1.5f * D_00481598;
        if (level >= 1.0f) {
            level = 1.0f;
            changed = 1;
        }
        if (level < 0.0f) {
            level = 0.0f;
            changed = 1;
        }
        if (changed) {
            int on;
            int forced = 0;
            objectRemoveFromRunList(this);
            active = 0;
            on = dir == 1;
            if (findTagInt((char *)D_004853A0, 0)) {
                on = 1;
                forced = 1;
            }
            if (findTagInt((char *)D_004853A8, 0)) {
                on = 0;
                forced = 1;
            }
            objectDoMyActions(this, on);
            dir *= -1;
            if (!forced)
                flags |= 0x100000;
        }
    }
}

// Loads its level, flags, direction and whether it still swings (back in the run list when it does).
int Lever::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    float v = *(float *)(buf - 4);
    buf += 4;
    int fl = *(int *)(buf - 4);
    buf += 1;
    level = v;
    flags = fl;
    signed char c = *(signed char *)(buf - 1);
    buf += 1;
    dir = c;
    signed char d = *(signed char *)(buf - 1);
    active = d;
    if (d != 0)
        objectAddToRunList(this);
    return buf - start;
}
#endif

// Started by a trigger: runs for the "time" tag's seconds, then does the actions of the id.
void Timer::msg_trigger(int id)
{
    objectAddToRunList(this);
    int t = findTagInt((char *)D_004853E0, 0);
    f50 = id;
    f4C = t * 60;
}

void Timer::msg_run()
{
    if (--f4C <= 0) {
        objectDoMyActions(this, f50);
        objectRemoveFromRunList(this);
    }
}

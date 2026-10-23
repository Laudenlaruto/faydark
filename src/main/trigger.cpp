// Trigger (main/Trigger).
#include "trigger.h"

int Trigger::objectInside(GameObject *o)
{
    int inside = 0;
    if (minX <= o->pos.x && minY <= o->pos.y && o->pos.x <= maxX && o->pos.y <= maxY)
        inside = 1;
    return inside;
}

#ifdef NONMATCHING
// 0/9 each (msg_save, msg_load): retail keeps the running pointer in a1 and returns `a1 - start` (move v0,a1;
// addiu a1,a1,4 ...; subu v0,a1,v0); GCC folds our version to a constant 5.
int Trigger::msg_save(char *buf)
{
    char *p = buf;
    *(int *)p = delay;
    p += 4;
    *p = state;
    p += 1;
    return p - buf;
}

int Trigger::msg_load(char *buf)
{
    char *p = buf;
    delay = *(int *)p;
    p += 4;
    state = *p;
    p += 1;
    return p - buf;
}
#endif

void TriggerParams::msg_trigger(int on)
{
    if (owner) {
        if (on)
            owner->delay = 0;
        else
            owner->delay = -1;
    }
}

#ifdef NONMATCHING
// 48/67: same calls and layout; retail's loop-continue branch is a plain `bnez` whose delay slot (move a0,s1)
// serves the lock-message path, ours picks a branch-likely that copies the loop head's `move a2,s0`.
int PushTrigger::msg_getPokeName(unsigned short *buf, int who)
{
    int i = 0;
    char *key;
    for (;;) {
        key = findTagString((char *)D_00484FB0, i++);
        if (!key)
            break;
        if (scriptStart(key) == 0) {
            char *msg = findTagString((char *)D_0046CD80, 0);
            if (msg)
                ustrcpy(buf, textGetString(msg));
            else
                *buf = 0;
            return 0;
        }
    }
    if (findTagString((char *)D_00484FB8, 0))
        ustrcpy(buf, textGetString(findTagString((char *)D_00484FB8, 0)));
    else
        *buf = 0;
    return 1;
}
#endif

void PushTrigger::msg_poke(int who)
{
    if (findTagString((char *)D_00484FC0, 0)) {
        objectDoMyActions(this, findTagInt((char *)D_00484FC8, 0) == 0);
        if (findTagInt((char *)D_00484FD0, 0) && this)
            this->msg_trigger(3);
    }
}

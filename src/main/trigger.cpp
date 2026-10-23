// Trigger (main/Trigger).
#include "trigger.h"

int Trigger::objectInside(GameObject *o)
{
    int inside = 0;
    if (minX <= o->pos.x && minY <= o->pos.y && o->pos.x <= maxX && o->pos.y <= maxY)
        inside = 1;
    return inside;
}

// Advance the buffer parameter itself and subtract a saved copy; advancing a copy lets GCC fold the result to 5.
int Trigger::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = delay;
    buf += 4;
    *buf = state;
    buf += 1;
    return buf - start;
}

#ifdef NONMATCHING
// 8/9: retail loads the byte with lb, ours narrows it to lbu (combine drops the sign extension before the sb).
int Trigger::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    delay = ((int *)buf)[-1];
    buf += 1;
    state = buf[-1];
    return buf - start;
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

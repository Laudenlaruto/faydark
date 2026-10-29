// Trigger (main/Trigger).
#include "trigger.h"

PushTrigger::PushTrigger(Point3 pos, int h, char **tags) : GameObject(pos, 0, tags)
{
    flags |= 0x10000B;
    heading = h;
    if (findTagInt((char *)D_0046CD20, 0))
        flags &= ~1;
    char *icon = findTagString((char *)D_00484FA0, 0);
    if (icon) {
        int ladderUp = 0;
        if (strcmp(icon, D_00484FA8) != 0)
            ladderUp = strcmp(icon, D_0046CD30) != 0;
        char *offset = findTagString((char *)D_0046CD40, 0);
        char *half = findTagString((char *)D_0046CD50, 0);
        char *value = findTagString((char *)D_0046CD60, 0);
        char *script = findTagString((char *)D_0046CD70, 0);
        map::addIcon(&pos, ladderUp, icon, h, offset, half, value, script);
    }
}

#ifdef NONMATCHING
// 54/64 aligned: only the float registers/operand order of the min/max pairs and where the script store lands differ
// (retail: pos.x in $f1, pos.y in $f0, min.s/max.s with pos first).
Trigger::Trigger(Point3 pos, char **tags) : GameObject(pos, 0, tags)
{
    float w = findTagInt((char *)D_00484FD8, 0);
    float h = -findTagInt((char *)D_00484FE0, 0);
    flags = 3;
    script = findTagString((char *)D_00484FE8, 0);
    float py = this->pos.y;
    float px = this->pos.x;
    float x2 = px + w;
    float y2 = py + h;
    minX = px < x2 ? px : x2;
    minY = py < y2 ? py : y2;
    maxX = px > x2 ? px : x2;
    maxY = py > y2 ? py : y2;
    objectAddToMediumRunList(this);
    activator = -1;
}
#endif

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

// Matched by the permuter farm (4 changed lines from the draft).
int Trigger::msg_load(char * buf) {
    char new_var;
    char * start = buf;
    buf += 4;
    delay = ((int *) buf) [- 1];
    buf += 1;
    new_var = buf [- 1];
    state = new_var;
    return buf - start;
}


TriggerParams::TriggerParams(Point3 pos, char **tags) : GameObject(pos, 0, tags)
{
    flags |= 0x100003;
}

void TriggerParams::msg_trigger(int on)
{
    if (owner) {
        if (on)
            owner->delay = 0;
        else
            owner->delay = -1;
    }
}

// Matched by the permuter farm (7 changed lines from the draft).
int PushTrigger::msg_getPokeName(unsigned short * buf, int who) {
    int i = 0;
    char * key;
    for (;;) {
        key = findTagString((char *) D_00484FB0, i);
        i = i++;
        if (!key) {
            break;
        }
        if (scriptStart(key) == 0) {
            char * msg = findTagString((char *) D_0046CD80, 0);
            if (msg) ustrcpy(buf, textGetString(msg));
            else * buf = 0;
            return 0;
        }
    }
    if (findTagString((char *) D_00484FB8, 0)) ustrcpy(buf, textGetString(findTagString((char *) D_00484FB8, 0)));
    else * buf = 0;
    return 1;
}


void PushTrigger::msg_poke(int who)
{
    if (findTagString((char *)D_00484FC0, 0)) {
        objectDoMyActions(this, findTagInt((char *)D_00484FC8, 0) == 0);
        if (findTagInt((char *)D_00484FD0, 0))
            delete this;
    }
}

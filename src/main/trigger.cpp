// Trigger (main/Trigger).
#include "trigger.h"
#include "net.h"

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
    zoneMin.x = px < x2 ? px : x2;
    zoneMin.y = py < y2 ? py : y2;
    zoneMax.x = px > x2 ? px : x2;
    zoneMax.y = py > y2 ? py : y2;
    objectAddToMediumRunList(this);
    activator = -1;
}
#endif

// Once, finds the TriggerParams partner placed in the zone; then every frame tests the players against the zone and
// runs the script (or "not<script>") when the state flips. The box corners go through locals so the float registers
// come out like retail's (rasolve: the first z constant had to be allocated first).
void Trigger::msg_run()
{
    int who = 0;
    GameObject *found[136];
    if (!scanned) {
        Point3 lo;
        Point3 hi;
        Point3 *plo = &lo;
        Point3 *phi = &hi;
        float x0 = zoneMin.x;
        float y0 = zoneMin.y;
        float x1 = zoneMax.x;
        scanned = 1;
        float y1 = zoneMax.y;
        plo->x = x0;
        lo.y = y0;
        lo.z = D_00480694;
        phi->x = x1;
        hi.y = y1;
        hi.z = D_00480698;
        objectFindInBox(lo, hi, found, 0x80);
        for (int i = 0; found[i]; i++) {
            if (typeid(*found[i]) == typeid(TriggerParams)) {
                params = (TriggerParams *)found[i];
                ((TriggerParams *)found[i])->owner = this;
                break;
            }
        }
    }
    if (delay) {
        delay--;
        return;
    }
    activator = -1;
    int i = 0;
    int inside = 0;
    if (nmPlayers > 0) {
        do {
            GameObject *p = player[i].creature;
            if (p && objectInside(p)) {
                who = i;
                inside = 1;
                activator = who;
                break;
            }
            i++;
        } while (i < nmPlayers);
    }
    if (inside == state)
        return;
    int on = inside;
    int changed = 0;
    if (params && params->findTagInt((char *)D_00484FF0, 0)) {
        on = 1;
        changed = 1;
    }
    if (params && params->findTagInt((char *)D_00484FC8, 0)) {
        on = 0;
        changed = 1;
    }
    if (params)
        objectDoMyActions(params, on);
    currentRunningObject = this;
    int result;
    if (on) {
        activePlayer = who;
        result = scriptStart(script);
    } else {
        char buf[0xA0];
        sprintf(buf, D_00484FF8, script);
        result = scriptStart(buf);
    }
    currentRunningObject = 0;
    state = inside;
    if (!changed)
        return;
    if (params && params->findTagInt((char *)D_00485000, 0)) {
        if (delay == -1) {
            state = 0;
            return;
        }
        delay = params->findTagInt((char *)D_00485000, 0) << 2;
    } else {
        if (params->findTagInt((char *)D_0046CD90, 0) && result == 0) {
            state = 0;
            return;
        }
        delay = -1;
    }
    state = 0;
}

int Trigger::objectInside(GameObject *o)
{
    int inside = 0;
    if (zoneMin.x <= o->pos.x && zoneMin.y <= o->pos.y && o->pos.x <= zoneMax.x && o->pos.y <= zoneMax.y)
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

// Matched by the permuter farm: the state goes through a local, read back from just behind the advanced pointer.
int Trigger::msg_load(char *buf)
{
    char loadedState;
    char *start = buf;
    buf += 4;
    delay = ((int *)buf)[-1];
    buf += 1;
    loadedState = buf[-1];
    state = loadedState;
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

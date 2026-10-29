// Generator (main/Generator).
#include "generator.h"

void objectAddToSlowRunList(GameObject *o);

#ifdef NONMATCHING
// 75/100 aligned, 0x190 vs 0x184 bytes: same stores and calls; retail's first store after the Creature constructor is
// `spawned = 0` (s1 = this + 0x3D8 is kept in a register for the second one at the end), the scheduling of the
// field stores and the frame size (0x30 vs 0x20) differ. `spawned` may be a ListHead.
Generator::Generator(Point3 pos, short h, char **tags) : Creature(pos, h, 0, 8.0f, tags), spawned(0)
{
    c28 = 0x14;
    flags |= 9;
    flags64 |= 0x4000000;
    radius = 20.0f;
    createdFrame = frameNm;
    damageTaken = 0;
    active = 0;
    state = 0;
    setParameters(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1);
    spawnName = findTagString((char *)D_0046DED0, 0);
    if (findTagInt((char *)D_0046DEE0, 0))
        spawnFlags |= 1;
    if (findTagInt((char *)D_0046DEF0, 0))
        spawnFlags |= 2;
    interval = 600;
    f3C8 = stunStart;
    f3CC = 4;
    spawned = 0;
    saved = 0;
    objectAddToSlowRunList(this);
    if (strcasecmp(spawnName, D_00485230) == 0)
        spawnFlags |= 2;
}
#endif

void Generator::msg_trigger(int id)
{
    if (spawnFlags & 1) {
        Creature *c = (Creature *)objectCreateByName(spawnName, pos, heading, 0);
        if (c)
            c->flags64 |= 0x01000000;
    }
    Creature::msg_trigger(id);
}

void Generator::setState(int s)
{
    if (setStateProcessing(&s))
        return;
    switch (s) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
        break;
    case 5:
    case 8:
    case 9:
    case 10:
        s = state;
        break;
    }
    state = s;
}

int Generator::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = state;
    buf += 4;
    *(int *)buf = saved;
    buf += 4;
    return buf - start;
}

// Matched by the permuter farm (4 changed lines from the draft).
int Generator::msg_load(char * buf) {
    int new_var;
    char * start = buf;
    buf += 4;
    new_var = ((int *) buf) [- 1];
    state = new_var;
    buf += 4;
    saved = ((int *) buf) [- 1];
    return buf - start;
}


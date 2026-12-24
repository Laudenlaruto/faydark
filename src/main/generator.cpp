// Generator (main/Generator).
#include "generator.h"
#include "vec.h"

void objectAddToSlowRunList(GameObject *o);

// flags64 is updated after createdFrame so its temporary is allocated after the vtable address.
Generator::Generator(Point3 pos, short h, char **tags) : Creature(pos, h, 0, 8.0f, tags)
{
    c28 = 0x14;
    flags |= 9;
    radius = 20.0f;
    createdFrame = frameNm;
    flags64 |= 0x4000000;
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
    spawned.first = 0;
    saved = 0;
    objectAddToSlowRunList(this);
    if (strcasecmp(spawnName, D_00485230) == 0)
        spawnFlags |= 2;
}

#ifdef NONMATCHING
// State 0 waits for something solid in front of it (or, with the radius flag, anything solid around a point 200 units
// ahead) and then switches to state 3, which creates the next object once the previous one is gone.
// 175/295 aligned, 0x480 vs 0x49c bytes: control flow and the pointer-for-x stores are retail's, locals up to
// `hi` sit at retail's offsets. Retail's frame has an unused 16-byte slot before end2 and another before `at`
// (end2 at sp+0x2C0, at at sp+0x2E0), and numbers the callee-saved registers differently (rasolve: partial).
void Generator::msg_run()
{
    GameObject *hit[8];
    Point3 c;
    GameObject *found[128];
    Point3 at;
    if (everyFrame(0))
        return;
    if (!objectActivationCheck(600))
        return;
    switch (state) {
    case 0:
        if (spawnFlags & 2) {
            float zero = 0.0f;
            float cs = icos(heading);
            Point3 dir(cs, isin(heading), zero);
            Point3 start(pos.x, pos.y, pos.z + 10.0f);
            Point3 end(dir.x * 500.0f, dir.y * 500.0f, dir.z * 500.0f);
            float r = worldHitscanWithObjects(world, start, end, 1.1f, this, hit, 0, 0);
            if (r > zero && r < 1.0f && hit[0] && (hit[0]->flags & 0x40)) {
                setState(3);
                return;
            }
            if ((frameNm ^ frameSlot) & 7)
                return;
            c = pos;
            Point3 off(icos(heading) * 200.0f, isin(heading) * 200.0f, 0.0f);
            c += off;
            Point3 lo(c.x - 200.0f, c.y - 200.0f, c.z - 200.0f);
            Point3 hi(c.x + 200.0f, c.y + 200.0f, c.z + 200.0f);
            objectFindInBox(lo, hi, found, 0x80);
            for (GameObject **f = found; *f; f++) {
                if ((*f)->flags & 0x40 && !((*f)->flags & 8))
                    setState(3);
            }
        } else if (!(spawnFlags & 1)) {
            float zero = 0.0f;
            Point3 dir2(icos(heading), isin(heading), zero);
            Point3 start2(pos.x, pos.y, pos.z + 10.0f);
            Point3 end2 = dir2 * 500.0f;
            float r = worldHitscanWithObjects(world, start2, end2, 1.1f, this, hit, 0, 0);
            if (r > zero && r < 1.0f && hit[0] && (hit[0]->flags & 0x40))
                setState(3);
        }
        break;
    case 3:
        if ((!spawned.first || (((ListObject *)spawned.first->object)->flags & 8)) && saved < f3CC) {
            listDestroy(&spawned);
            spawned.first = 0;
            at = pos;
            Creature *n = (Creature *)objectCreateByName(spawnName, at, heading, 0);
            if (n) {
                if (n->flags & 0x20) {
                    n->flags64 |= 0x01000000;
                    listOnewayLink(&spawned, (ListHead *)n, n);
                }
            }
            saved++;
        }
        break;
    }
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

// Matched by the permuter farm: the state goes through a local, read back from just behind the advanced pointer.
int Generator::msg_load(char *buf)
{
    int loadedState;
    char *start = buf;
    buf += 4;
    loadedState = ((int *)buf)[-1];
    state = loadedState;
    buf += 4;
    saved = ((int *)buf)[-1];
    return buf - start;
}


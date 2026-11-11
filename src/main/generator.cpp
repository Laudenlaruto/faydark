// Generator (main/Generator).
#include "generator.h"

void objectAddToSlowRunList(GameObject *o);

// `spawned` is a ListHead (msg_run calls listDestroy(&spawned)/listOnewayLink); a SpawnList whose constructor zeroes
// `first` gives retail's s1 = this + 0x3D8 and the early store. flags64 is updated after createdFrame so its
// temporary is allocated after the vtable address.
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
    Point3 dir;
    Point3 start;
    GameObject *hit[8];
    Point3 end;
    Point3 c;
    Point3 off;
    GameObject *found[128];
    Point3 lo;
    Point3 hi;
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
            dir.x = cs;
            dir.y = isin(heading);
            dir.z = zero;
            Point3 *ps = &start;
            ps->x = pos.x;
            start.y = pos.y;
            start.z = pos.z + 10.0f;
            Point3 *pe = &end;
            pe->x = dir.x * 500.0f;
            end.y = dir.y * 500.0f;
            end.z = dir.z * 500.0f;
            float r = worldHitscanWithObjects(world, start, end, D_00480D60, this, hit, 0, 0);
            if (r > zero && r < 1.0f && hit[0] && (hit[0]->flags & 0x40)) {
                setState(3);
                return;
            }
            if ((frameNm ^ frameSlot) & 7)
                return;
            Point3 *pc = &c;
            c = pos;
            Point3 *po = &off;
            po->x = icos(heading) * 200.0f;
            off.z = 0.0f;
            off.y = isin(heading) * 200.0f;
            pc->x += po->x;
            c.y += off.y;
            c.z += off.z;
            Point3 *plo = &lo;
            Point3 *phi = &hi;
            plo->x = c.x - 200.0f;
            lo.y = c.y - 200.0f;
            lo.z = c.z - 200.0f;
            phi->x = c.x + 200.0f;
            hi.y = c.y + 200.0f;
            hi.z = c.z + 200.0f;
            objectFindInBox(lo, hi, found, 0x80);
            for (GameObject **f = found; *f; f++) {
                if ((*f)->flags & 0x40 && !((*f)->flags & 8))
                    setState(3);
            }
        } else if (!(spawnFlags & 1)) {
            Point3 dir2;
            Point3 start2;
            Point3 end2;
            float zero = 0.0f;
            Point3 *pd = &dir2;
            pd->x = icos(heading);
            dir2.y = isin(heading);
            dir2.z = zero;
            Point3 *ps = &start2;
            ps->x = pos.x;
            start2.y = pos.y;
            start2.z = pos.z + 10.0f;
            Point3 *pe = &end2;
            pe->x = pd->x * 500.0f;
            end2.y = dir2.y * 500.0f;
            end2.z = dir2.z * 500.0f;
            float r = worldHitscanWithObjects(world, start2, end2, D_00480D64, this, hit, 0, 0);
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


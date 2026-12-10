// FireTrailMaker's constructor (unit main/Container), on its own: retail has FireTrail's constructor inlined in it (the
// trail it spawns right away), and an inline definition would drop the out-of-line copy from container.cpp.
#include "gameobject.h"

void objectUpdateInGrid(GameObject *o);
void objectAddToRunList(GameObject *o);
extern const float D_00481584;

inline FireTrail::FireTrail(Point3 pos, Point3 dir, int kind, GameObject *owner, float seconds) : GameObject(pos, 0, 0)
{
    flags |= 0x421A;
    ListHead *list = &f60;
    list->first = 0;
    if (owner)
        listOnewayLink(list, (ListHead *)owner, owner);
    radius = 12.0f;
    height = 12.0f;
    if (list->first && (((GameObject *)list->first->object)->flags & 0x40)) {
        flags |= 0x800;
        objectUpdateInGrid(this);
        radius = 28.0f;
    }
    f4C = dir;
    f5C = kind;
    f58 = frameNm + (int)(seconds * 60.0f);
    objectAddToRunList(this);
}

FireTrailMaker::FireTrailMaker(Point3 pos, short h, GameObject *a, GameObject *b, float secs, float p2, float p3,
                               short s1, short s2, float p4)
    : GameObject(pos, 0, 0)
{
    ListHead *l58 = &f58;
    ListHead *l5C = &f5C;
    ListHead *l6C = &f6C;
    l58->first = 0;
    l5C->first = 0;
    flags |= 0x480B;
    l6C->first = 0;
    objectUpdateInGrid(this);
    heading = h;
    if (a)
        listOnewayLink(l58, (ListHead *)a, a);
    if (b)
        listOnewayLink(l5C, (ListHead *)b, b);
    f66 = s2;
    f68 = p4;
    f62 = s1;
    f64 = (int)(p2 * 65536.0f * D_00481584);
    f60 = (int)(p3 * 65536.0f * D_00481584);
    f50 = (int)(frameNm + secs * 60.0f);
    objectAddToRunList(this);
    FireTrail *t = new (blockAlloc(sizeof(FireTrail))) FireTrail(this->pos, this->pos, l58->first != 0, b, f68);
    if (t)
        listOnewayLink(l6C, (ListHead *)t, t);
}

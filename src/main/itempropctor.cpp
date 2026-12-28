// ItemProp's constructor for levels (main/Prop), on its own; that of Prop stands expanded in it.
#define ITEMPROP_CTOR           // the constructor for levels in gameobject.h
#include "gameobject.h"
#include "resource.h"

void objectUpdateInGrid(GameObject *o);
void objectAddToRunList(GameObject *o);
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);

// The constructor of Prop as prop.cpp has it.
inline Prop::Prop(Point3 at, short h, char **tags) : GameObject(at, 0, tags)
{
    flags |= 0x1809;
    objectUpdateInGrid(this);
    heading = h;
    f140 |= 1;
    radius = 4.0f;
    matMakeTransYaw(&f110, pos, h + 0x4000);
}

// An item that a level puts down: the one that its "item" tag names, or a healing potion.
ItemProp::ItemProp(Point3 at, short h, char **tags) : Prop(at, h, tags)
{
    if (findTagString("item", 0))
        item::create(findTagString("item", 0), &contents, -1, 0);
    else
        item::create("healingpotion", &contents, -1, 0);
    strcpy(f54, "equipmnt.lmp");
    strcpy(f64, item::globalItem[item::getProxyMeshId(&contents)].name0);
    strcpy(fA4, item::globalItem[item::getProxyMeshId(&contents)].name1);
    f4C = (_modelHeader *)lumpFindResource(f54, f64);
    f50 = (_texture *)lumpFindResource(f54, fA4);
    fE8 = -1;
    flags |= 0x102000;
    flags &= ~0x1800;
    if (contents.flags & 0x8000000000LL)
        flags &= ~0x3000;
    objectUpdateInGrid(this);
    matMakeTransYaw(&f110, pos, heading + 0x4000);
}

// Unit main/FireBomblet.
#include "gameobject.h"
#include "light.h"
#include "item.h"

extern GameObject::resourceMap bombResMap[];
extern const char D_00477758[]; // "frequency"
extern const char D_004860B8[]; // "skydrop"
extern const char D_004860C0[]; // "fireOK"
void objectAddToRunList(GameObject *o);

#ifdef NONMATCHING
// NONMATCHING: matches by itself (tools/match.py OK), but declaring a FireBomb constructor in gameobject.h changes the
// code of Cyclops::Cyclops (214/228, unrelated file), so the declaration and this definition stay out of the build.
// A fire bomb dropper: "frequency" seconds (60 frames each, default 240 frames) between drops, from a random start.
FireBomb::FireBomb(Point3 pos, short heading, char **tags) : GameObject(pos, bombResMap, tags)
{
    radius = 60.0f;
    this->heading = heading;
    flags = 0x4001;
    f4D = 0;
    objectAddToRunList(this);
    if (findTagString((char *)D_00477758, 0))
        f50 = findTagInt((char *)D_00477758, 0) * 60;
    else
        f50 = 240;
    if (findTagString((char *)D_004860B8, 0))
        f4E = findTagInt((char *)D_004860B8, 0);
    else
        f4E = 0;
    if (findTagString((char *)D_004860C0, 0))
        f4F = findTagInt((char *)D_004860C0, 0);
    else
        f4F = 1;
    f54 = syncRand() % f50;
}
#endif

FireBomblet::~FireBomblet() { lightDeactivate(&light); }

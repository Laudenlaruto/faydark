// AnimatedMissile's constructor (unit main/Prop), on its own: retail has Projectile's constructor inlined in it (list init,
// flags 0x4081, radius 12, the owner link), and an inline definition would drop the out-of-line copy from prop.cpp.
#include "gameobject.h"
#include "animationstate.h"

int soundPlaySound(_vagHeader *snd, Point3 *at, float volume, float pitch, float pan);

inline Projectile::Projectile(Point3 at, GameObject *owner, resourceMap *res) : GameObject(at, res, 0)
{
    ListHead *list = &f4C;
    list->first = 0;
    flags |= 0x4081;
    f50 = 0;
    radius = 12.0f;
    if (owner)
        listOnewayLink(list, &owner->list00, owner);
}

// A shot with an animated model: it flies along `dir` (f60) for 300 frames (f58 = expiry), playing `shot` at its start
// (f5C = the voice) and keeping `hit` (f6C) for the impact.
AnimatedMissile::AnimatedMissile(resourceMap *res, Point3 at, Point3 dir, int h, Creature *owner, _vagHeader *shot,
                                 _vagHeader *hit)
    : Projectile(at, owner, res)
{
    f60 = dir;
    f54 = 0;
    flags |= 1;
    heading = h;
    f58 = frameNm + 300;
    if (shot)
        f5C = soundPlaySound(shot, &pos, 1.0f, 1.0f, 0.0f);
    else
        f5C = 0;
    f6C = (int)hit;
}

// Unit main/VampireLord.
#include "creature.h"
#include "animationstate.h"
#include "resource.h"

void makeExplosion(Point3 at, float size);

// Turns back into a lord: an explosion with its sound, its own model is used again with the animation of resource 3, and the flags 0x1 and 0x100000 are
// cleared.
void VampireLord::convertToLord()
{
    makeExplosion(pos, 4.0f);
    soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "spel_we_explarrow_hit.anm"), this, 1.0f);
    hasCustomModel = 0;
    ((AnimationState *)&animation)->count = 0;
    animAdd((AnimationState *)&animation, (AnimationHeader *)resources[3].anim, 1);
    flags &= ~1;
    flags64 &= ~0x100000LL;
}

// Turns into a bat: its own model is no longer used, the bat's flying animation starts, and the flags 0x1 and 0x100000 are set.
void VampireLord::convertToBat()
{
    hasCustomModel = 1;
    ((AnimationState *)&animation)->count = 0;
    animAdd((AnimationState *)&animation, (AnimationHeader *)lumpFindResource("bat.lmp", "bat_move.anm"), 0x801);
    flags |= 1;
    flags64 |= 0x100000;
}

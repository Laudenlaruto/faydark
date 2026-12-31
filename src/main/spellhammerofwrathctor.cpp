// SpellHammerOfWrath's constructor (unit main/SkillHammerOfWrath), on its own.
#include "spells.h"
#include "list.h"
#include "vec.h"

SpellHammerOfWrath::SpellHammerOfWrath(int r, Creature *c, Skill *s, GameObject *target) : Spell(r, c, s)
{
    if (target)
        listOnewayLink(&victims, (ListHead *)target, target);
}

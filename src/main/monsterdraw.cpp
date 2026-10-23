// msg_draw of monsters that just draw their first model/texture; moves into the per-monster units
// (main/Ghoul, main/Web, main/VampireLord, main/Cthulu) as they are decompiled.
#include "monsters.h"

void Ghoul::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

void BlackWidow::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

void Vampire::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

void Cthulu::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

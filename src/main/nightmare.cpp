// Nightmare (main/Nightmare).
#include "monsters.h"

void Nightmare::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

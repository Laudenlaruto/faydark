// Mermaid (main/Mermaid).
#include "monsters.h"

void Mermaid::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

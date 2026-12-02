// Unit main/Wraith.
#include "monsters.h"

void modelSetFade(char fade);
void modelResetOptionalParams();

// Draws the wraith at its fade, not at all once it has faded out.
void Wraith::msg_draw()
{
    modelSetFade(fade);
    if (fade < 0x62)
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    modelResetOptionalParams();
}

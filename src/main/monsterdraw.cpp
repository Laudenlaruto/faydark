// msg_draw of monsters that just draw their first model/texture; moves into the per-monster units
// (main/Ghoul, main/Web, main/VampireLord, main/Cthulu) as they are decompiled.
#include "monsters.h"
#include "web.h"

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

void Cyclops::msg_draw()
{
    modelSetShadowScale(3.0f);
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

void Arenabeast::msg_draw()
{
    modelSetShadowScale(5.0f);
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

void SmallSpider::msg_draw()
{
    modelSetShadowBrightness(0.0f);
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    modelResetOptionalParams();
}

void WoodElfSoldier::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    drawArrow();
}

extern char D_004858C0[];
extern char D_004858D0[];
void *lumpFindResource(char *name, char *type);

_modelHeader *VampireLord::getModel()
{
    if (hasCustomModel)
        return (_modelHeader *)lumpFindResource(D_004858C0, D_004858D0);
    return (_modelHeader *)resources[1].anim;
}

void Scorpion::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[variant + 2].anim, 0);
}

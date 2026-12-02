// Unit main/AntQueen.
#include "monsters.h"

// Draws the ant with its second texture when its variant is set.
void Ant::msg_draw()
{
    if (variant == 0)
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    else
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[3].anim, 0);
}

// Reads the creature's state and the kind word; kinds 1 and 2 light it up (glow 2 and 4).
int Ant::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    int v = *(int *)(buf - 4);
    glowType = 0;
    *(int *)&fD0 = v;
    switch (v) {
    case 1:
        glowType = 2;
        break;
    case 2:
        glowType = 4;
        break;
    }
    return buf - start;
}

// Drawn turned back by f3DC, with a big shadow.
void AntQueen::msg_draw()
{
    modelSetShadowScale(2.0f);
    heading -= f3DC;
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    heading += f3DC;
    modelResetOptionalParams();
}

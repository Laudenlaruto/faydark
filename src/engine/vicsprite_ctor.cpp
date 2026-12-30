// VICSprite's constructor.
#define VICSPRITE_HAIR
#include "vicsprite.h"

VICSprite::VICSprite() : f1200(0)
{
    int i;
    type = VISPRITE_CSPRITE;
    flags = 1;
    skeleton = (VICSpriteSkelType)0;
    race = VICSPRITE_RACE_NONE;
    sex = (VICSpriteSex)0;
    palette = -1;
    bonds = -1;
    dead = 0;
    nextAction = 0;
    lastAction = -1;
    playing[0].animation = VICSPRITE_IDLE;
    playing[0].play = -1;
    playing[0].f8 = VIPLAYBACK_LOOP;
    playing[0].sound = -1;
    before[0] = playing[0];
    playing[1] = playing[0];
    before[1] = before[0];
    trailLook.slot = 1;
    blink = 0;
    f11B8 = 0;
    trailLook.color = VIColor32F(0.25f, 0.25f, 0.25f, 1.0f);
    f11D8 = 0;
    trail = 0;
    f11E4 = -1;
    skin = -1;
    for (i = 0; i < 3; i++) {
        items[i].node = -1;
        items[i].type = VICSPRITE_ATTACK_NONE;
        items[i].sprite = -1;
    }
    for (i = 0; i < 9; i++)
        nodeIDs[i] = -1;
    for (i = 0; i < 6; i++)
        attached[i] = -1;
}

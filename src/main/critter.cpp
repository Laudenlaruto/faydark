// Unit main/Critter.
#include "monsters.h"

__listNode *listOnewayLink(ListHead *a, ListHead *b, void *obj);
void modelSetFade(char fade);
void modelResetOptionalParams(void);

// Draws the critter lifted by `lift`; while it dies (states 14 and 16) it is faded out by half of that lift and not drawn at all
// once the fade is 0x62 or more.
void Critter::msg_draw()
{
    Point3 saved = pos;
    pos.z += lift;
    if (state == 14 || state == 16) {
        int fade = (int)(lift * 0.5f);
        modelSetFade(fade);
        if (fade < 0x62)
            draw(model, texture, 0);
        modelResetOptionalParams();
    } else
        draw(model, texture, 0);
    pos = saved;
}

// Touching a critter: one that is dying (state 12) ignores it, one that is frightened (13) calms down into state 14, and an idle
// one (state 0 or 1) with f3CC (at 0x428) set remembers what touched it as an enemy and goes to state 7.
void Critter::msg_collision(GameObject *other)
{
    if (state == 12)
        return;
    if (state == 13) {
        setState(14);
        return;
    }
    if ((unsigned short)state < 2) {
        if (!f3CC)
            return;
        if (other)
            listOnewayLink(&enemies, (ListHead *)other, other);
        setState(7);
    }
}

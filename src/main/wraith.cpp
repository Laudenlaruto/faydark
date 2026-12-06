// Unit main/Wraith.
#include "monsters.h"

void modelSetFade(char fade);
void modelResetOptionalParams();

// A wraith that is being fought by something else, and is much farther from it than this one, lets go of its target.
int Wraith::isEnemy(GameObject *other)
{
    int found = 0;
    if (other) {
        for (int i = 0; i < s_wraithCount; i++) {
            if (s_rWraithList[i]) {
                Wraith *w = (Wraith *)s_rWraithList[i]->object;
                if (w == this) {
                    found = 1;
                } else if (w->enemies.first && w->enemies.first->object == other) {
                    float near = dist2D(&pos, &other->pos);
                    float far = dist2D(&w->pos, &other->pos);
                    if (near * 3.0f < far || (near < far && found == 1)) {
                        listDestroy(&w->enemies);
                        ((Wraith *)s_rWraithList[i]->object)->enemies.first = 0;
                    } else {
                        return 0;
                    }
                }
            }
        }
    }
    return Creature::isEnemy(other);
}

// Draws the wraith at its fade, not at all once it has faded out.
void Wraith::msg_draw()
{
    modelSetFade(fade);
    if (fade < 0x62)
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    modelResetOptionalParams();
}

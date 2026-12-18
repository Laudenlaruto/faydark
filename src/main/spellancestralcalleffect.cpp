// SpellAncestralCall::runEffect (unit main/SkillAncestralCall).
#include "player.h"

void fxRunCreatureShock(_modelHeader *model, AnimationState *anim, Point3 at, short heading, FxCreatureState *state, float f0,
                        float scale, float drift, unsigned int color);

#ifdef NONMATCHING
// NONMATCHING: 27/37 aligned, same size, only the glow stores differ: the scheduler orders the eight halfword stores differently.
// Tints a player in the aura blue and shocks their model.
void SpellAncestralCall::runEffect(Player *p)
{
    p->glow.g = 0x30;
    p->glow.b = 0xBE;
    p->glow.g2 = 0x30;
    p->glow.b2 = 0xBE;
    p->glow.r = 0x2C;
    p->glow.pad = 0x29;
    p->glow.r2 = 0x2C;
    p->glow.a = 0x29;
    fxRunCreatureShock(p->modelHeader, &p->animation, p->pos, p->heading, &p->fx, 1.0f, 1.0f, 0.0f, 0x5E808080);
}
#endif

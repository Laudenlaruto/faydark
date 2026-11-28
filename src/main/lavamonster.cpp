// Unit main/LavaMonster.
#include "monsters.h"

void modelSetShadowScale(float scale);
void lightSetColorScale(float r, float g, float b);
void modelResetOptionalParams(void);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// msg_draw matches in tools/match.py (2/2 with msg_save) when LavaMonster declares `int hasAttachment` (0x3C0), `float colorScale`
// (0x3C8), `void msg_draw()` and `_texture *getTexture()`, but those declarations in monsters.h make Creature::msg_poke 8 bytes
// longer (the same text-position sensitivity as in creature.h; moving its externs in creature.cpp did not restore it, renaming the
// fields made it 0x174 but not exact). Kept out of the build until msg_poke is made robust (isolated.cpp).
#if 0
// Draws the lava monster at its brightness (its shadow twice as big), with the second model on its back while it has one.
void LavaMonster::msg_draw()
{
    modelSetShadowScale(2.0f);
    lightSetColorScale(colorScale, colorScale, colorScale);
    _modelHeader *model = getModel();
    _drawRecord *rec = draw(model, getTexture(), 0);
    if (hasAttachment)
        modelDrawAttachment((_modelHeader *)resources[28].anim, (_texture *)resources[29].anim, 0, getModel(), rec, -1, -1, 0);
    modelResetOptionalParams();
}
#endif

// Writes whether its attacks carry attribute 0x15 after the creature's own state.
int LavaMonster::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = getAttribute(&attack, 0x15) != 0;
    buf += 4;
    return buf - start;
}

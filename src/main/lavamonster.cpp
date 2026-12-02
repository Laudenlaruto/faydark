// Unit main/LavaMonster.
#include "monsters.h"
#include "lavamonster.h"

void modelSetShadowScale(float scale);
void lightSetColorScale(float r, float g, float b);
void modelResetOptionalParams(void);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws the lava monster at its brightness (its shadow twice as big), with the second model on its back while it has one.
// (The fields are named f3C0 / f3C8 like Gnome's in monsters.h: other names in that header move the text before
// Creature::msg_poke and make it 8 bytes longer.)
void LavaMonster::msg_draw()
{
    modelSetShadowScale(2.0f);
    lightSetColorScale(f3C8, f3C8, f3C8);
    _modelHeader *model = getModel();
    _drawRecord *rec = draw(model, getTexture(), 0);
    if (f3C0)
        modelDrawAttachment((_modelHeader *)resources[28].anim, (_texture *)resources[29].anim, 0, getModel(), rec, -1, -1, 0);
    modelResetOptionalParams();
}

void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void matRot(Matrix34 *m, int axis, short angle);

// Draws the bomb tumbling about its x axis, turned to its heading.
void LavaBomb::msg_draw()
{
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading);
    matRot(&mat, 0, f1C4);
    modelDraw((_modelHeader *)f1BC, (_texture *)f1C0, 3, pos, &mat, 0, -1, 0, 0);
}

// Writes whether its attacks carry attribute 0x15 after the creature's own state.
int LavaMonster::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = getAttribute(&attack, 0x15) != 0;
    buf += 4;
    return buf - start;
}

// SpellHolyShield::run (unit main/SkillHolyShield), on its own: skill.h declares a different Spell base than creature.h.
#include "spellholyshield.h"

void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);
void P_SetParticleSystemMatrix(int id, Matrix34 *m);

#ifdef NONMATCHING
// NONMATCHING: 63/66 aligned, same size 0x108; only the order of the eight glow halfword stores differs (retail: 0x9A,
// 0x8C, 0x8E, 0x90, 0x94, 0x96, 0x98, 0x92; the permuter got no further than score 50).
void SpellHolyShield::run(Point3 p, short heading)
{
    Matrix34 mat;
    age += 0.016666666f;
    f1C -= 0.016666666f;
    if (age > duration) {
        delete this;
        return;
    }
    matMakeTransYaw(&mat, caster->pos, caster->heading);
    P_SetParticleSystemMatrix(particles, &mat);
    Creature *c = (Creature *)caster;
    c->glow.r = 0x15;
    c->glow.g = 0x1C;
    c->glow.b = 0x73;
    c->glow.pad = c->glow.a = 0x37;
    c->glow.r2 = 0x15;
    c->glow.g2 = 0x1C;
    c->glow.b2 = 0x73;
}
#endif

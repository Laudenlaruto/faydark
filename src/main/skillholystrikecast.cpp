// SkillHolyStrike::cast (unit main/SkillHolyStrike), on its own: the HolyStrike spell is not declared yet.
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class GameObject;

// The caster's glow colour (Creature::glow at 0x8C).
struct GlowView {
    char pad00[0x8C];
    short r, g, b, a, r2, g2, b2, pad;
};

class HolyStrike {
public:
    HolyStrike(short heading, int rank, Point3 at, GameObject *caster, Skill *skill);
};

// Tints the caster gold and starts the holy strike; the caller gets no handle back.
int SkillHolyStrike::cast(int rank, Creature *c, Point3 at, short heading)
{
    GlowView *v = (GlowView *)c;
    v->r2 = 255;
    v->g2 = 200;
    v->r = 255;
    v->g = 200;
    v->b2 = 135;
    v->pad = 64;
    v->b = 135;
    v->a = 64;
    HolyStrike *s = (HolyStrike *)blockAlloc(128);
    if (s != 0)
        new (s) HolyStrike(heading, rank, at, (GameObject *)c, this);
    return 0;
}

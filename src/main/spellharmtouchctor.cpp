// SpellHarmTouch's constructor (unit main/SkillHarmTouch), on its own: Spell's inlined base constructor is not declared in
// the shared headers in a form that fits (see spellminorhealingctor.cpp).
#include "list.h"

void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
class GameObject;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
extern unsigned int syncRandState;
extern char D_00486228[];
extern char D_00477FF8[];
extern const float D_004828BC;

class Creature;
class Skill;

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    Spell(char r, Skill *s, Creature *c)
    {
        rank = r;
        list04.first = 0;
        skill = s;
        caster = c;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    virtual void run(int p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellHarmTouch : public Spell {
public:
    float timer;                // 0x18: seconds left

    SpellHarmTouch(int rank, Creature *c, Skill *skill);
    virtual ~SpellHarmTouch();
};

#ifdef NONMATCHING
// 28/40: same instructions, but retail keeps `this` in v0 (ours v1) and stores skill before caster.
SpellHarmTouch::SpellHarmTouch(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    timer = D_004828BC;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486228, D_00477FF8), (GameObject *)c, 1.0f);
}
#endif

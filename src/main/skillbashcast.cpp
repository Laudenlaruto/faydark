// SkillBash::cast (unit main/SkillBash), on its own: skillbash.cpp declares its own SkillBash class.
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class AnimationHeader;
class GameObject;
extern char D_004862F8[];
extern char D_00478718[];
void soundPlaySequence(AnimationHeader *anim, GameObject *obj, float vol);

class SpellBash {
public:
    SpellBash(int rank, Creature *caster, Skill *skill);
};

// Plays the bash sound on the caster and starts the bash spell.
int SkillBash::cast(int rank, Creature *c, Point3 at, short heading)
{
    int level = getRank(rank, 0x13);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004862F8, D_00478718), (GameObject *)c, 1.0f);
    SpellBash *s = (SpellBash *)blockAlloc(0x28);
    if (s != 0)
        new (s) SpellBash(level, c, this);
    return (int)s;
}

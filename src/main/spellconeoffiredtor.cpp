// SpellConeOfFire::~SpellConeOfFire (unit main/SkillConeOfFire), on its own: the spell is declared only as far as the
// destructor uses it (same arrangement as spellconeoffrostctor.cpp).
#include "list.h"
#include "item.h"

#include "creature.h"

void lightDeactivate(Light *l);

class Skill {
public:
    char pad00[0x60];
};

inline Spell::~Spell() {}

void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
void soundStopSound(int id);

void blockFree(void *p);

class SpellConeOfFire : public Spell {
public:
    Light light;                // 0x18
    int sound;                  // 0x54: the cast sound
    void operator delete(void *p) { blockFree(p); }
    virtual ~SpellConeOfFire();
    virtual void run(Point3 p, short heading);
};

// Stops the cast sound, puts the light out and plays the cone's end sound where the caster stands.
SpellConeOfFire::~SpellConeOfFire()
{
    soundStopSound(sound);
    sound = -1;
    lightDeactivate(&light);
    soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "spel_ew_cfire_end.anm"), caster->pos, 1.0f);
}

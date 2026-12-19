// SpellConeOfFire::~SpellConeOfFire (unit main/SkillConeOfFire), on its own: the spell is declared only as far as the
// destructor uses it (same arrangement as spellconeoffrostctor.cpp).
#include "list.h"
#include "item.h"

struct Light {
    char pad00[0x3C];
    ~Light();
};
void lightDeactivate(Light *l);

class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
};

class Skill {
public:
    char pad00[0x60];
};

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
void soundStopSound(int id);
extern char D_004864A0[];   // "fx.lmp"
extern char D_00479480[];   // "spel_ew_cfire_end.anm"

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
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004864A0, D_00479480), caster->pos, 1.0f);
}

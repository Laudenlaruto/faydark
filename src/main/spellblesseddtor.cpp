// SpellBlessed::~SpellBlessed (unit main/SkillBlessed), on its own: Spell's inlined base destructor is not declared in
// the shared headers in a form that fits (same arrangement as spellundeadshield.cpp).
#include "list.h"
#include "item.h"

void blockFree(void *p);

struct Light {
    Light *next;                // 0x00
    Light *prev;                // 0x04
    char mode;                  // 0x08
    char castsFloorLight;       // 0x09
    short colR;                 // 0x0A
    short colG;                 // 0x0C
    short colB;                 // 0x0E
    short f10;                  // 0x10
    unsigned short worldCol[4]; // 0x12
    char pad1A[0x1C - 0x1A];
    float radius;               // 0x1C
    float intensity;            // 0x20
    float worldRadius;          // 0x24
    float worldDirZ;            // 0x28
    float worldDirW;            // 0x2C
    Point3 pos;                 // 0x30
    ~Light();
    Light() {}
};
void lightDeactivate(Light *l);

class Creature;
class Skill;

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

class SpellBlessed : public Spell {
public:
    char pad18[0xC0 - 0x18];
    Light light;                // 0xC0
    virtual ~SpellBlessed();
    void operator delete(void *p) { blockFree(p); }
};

SpellBlessed::~SpellBlessed()
{
    lightDeactivate(&light);
}

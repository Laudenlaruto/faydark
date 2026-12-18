// SpellFireFlares (unit main/SkillFireFlares), on its own: Spell's inlined base constructor and the Skill virtuals are not
// declared in the shared headers in a form that fits (same arrangement as spellundeadshield.cpp).
#include "list.h"
#include "item.h"

void blockFree(void *p);
void soundStopSound(int id);
extern unsigned int syncRandState;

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

class GameObject {
public:
    char pad00[0x48];
    virtual ~GameObject();
};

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
    virtual void run(int p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellFireFlares : public Spell {
public:
    ListHead flares;            // 0x18: the FireFlares thrown so far
    int f1C;
    int power;                  // 0x20
    GameObject *f24;
    int f28;
    Light light;                // 0x2C
    char pad68[0x74 - 0x68];
    int sound;                  // 0x74
    virtual ~SpellFireFlares();
    void operator delete(void *p) { blockFree(p); }
};

SpellFireFlares::~SpellFireFlares()
{
    ListNode *next;
    for (ListNode *n = flares.first; n; n = next) {
        GameObject *o = (GameObject *)n->object;
        next = n->next;
        if (o)
            delete o;
    }
    soundStopSound(sound);
    sound = -1;
    lightDeactivate(&light);
}

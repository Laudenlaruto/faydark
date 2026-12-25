// SpellWizardBeam::~SpellWizardBeam (unit main/SkillWizardBeam), on its own: the spell is declared only as far as the
// destructor uses it (same arrangement as spellconeoffiredtor.cpp).
#include "list.h"
#include "vec.h"

void P_DeleteTrail(int trail);
void blockFree(void *p);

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

class SpellWizardBeam : public Spell {
public:
    char f18;                   // 0x18
    char f19;                   // 0x19
    char f1A;                   // 0x1A
    char pad1B;
    int trailA;                 // 0x1C
    int trailB;                 // 0x20
    int trailC;                 // 0x24
    char pad28[0xB8 - 0x28];
    int nm;                     // 0xB8
    int trailD[6];              // 0xBC
    int trailE[6];              // 0xD4
    char padEC[0x32C - 0xEC];
    float ramp[6];              // 0x32C
    float f344;
    float f348;
    float f34C;
    struct { int trail; int v; } bolt[5];       // 0x350
    int color;                  // 0x378
    int trailF;                 // 0x37C
    void operator delete(void *p) { blockFree(p); }
    virtual ~SpellWizardBeam();
    virtual void run(Point3 p, short heading);
};

// Deletes the beam's trails: the three of the beam, the bolts', the glow and a pair per extra beam.
SpellWizardBeam::~SpellWizardBeam()
{
    P_DeleteTrail(trailA);
    P_DeleteTrail(trailB);
    P_DeleteTrail(trailC);
    for (int i = 0; i < 5; i++)
        P_DeleteTrail(bolt[i].trail);
    P_DeleteTrail(trailF);
    for (int j = 0; j < nm; j++) {
        P_DeleteTrail(trailD[j]);
        P_DeleteTrail(trailE[j]);
    }
}

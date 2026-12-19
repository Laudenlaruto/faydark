// SpellWizardBeam::~SpellWizardBeam (unit main/SkillWizardBeam), on its own: the spell is declared only as far as the
// destructor uses it (same arrangement as spellconeoffiredtor.cpp).
#include "list.h"
#include "vec.h"

void blockFree(void *p);
void P_DeleteTrail(int id);

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    int pad08[3];
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellWizardBeam : public Spell {
public:
    int trailA;                 // 0x1C
    int trailB;                 // 0x20
    int trailC;                 // 0x24
    char pad28[0xB8 - 0x28];
    int nm;                     // 0xB8
    int trailD[6];              // 0xBC
    int trailE[6];              // 0xD4
    char padEC[0x350 - 0xEC];
    struct { int trail; int pad; } bolt[5];     // 0x350
    int pad378;
    int trailF;                 // 0x37C
    void operator delete(void *p) { blockFree(p); }
    virtual ~SpellWizardBeam();
    virtual void run(Point3 p, short heading);
};

#ifdef NONMATCHING
// NONMATCHING: 30/75 aligned, size 0x118 vs 0x12c; retail keeps &list04 in a sixth saved register, hoisted before the pair loop.
// Releases every trail the beam started: the three fixed ones, the five bolts, the last one and the nm pairs.
SpellWizardBeam::~SpellWizardBeam()
{
    P_DeleteTrail(trailA);
    P_DeleteTrail(trailB);
    P_DeleteTrail(trailC);
    int *b = &bolt[0].trail;
    for (int i = 4; i >= 0; i--, b += 2)
        P_DeleteTrail(*b);
    P_DeleteTrail(trailF);
    int *d = trailD, *e = trailE;
    for (int i = 0; i < nm; i++) {
        P_DeleteTrail(*d++);
        P_DeleteTrail(*e++);
    }
}
#endif

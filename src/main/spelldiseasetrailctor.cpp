// SpellDiseaseTrail's constructor (unit main/SkillDiseaseTrail), on its own: retail has Spell's and DiseaseTrail's
// constructors inlined in it, and an inline definition would drop the out-of-line copy from diseasetrailctor.cpp.
// creature.h's Spell has no fields: its own is declared here under the real name.
#define Spell CreatureSpell
#include "gameobject.h"
#undef Spell

class Spell {
public:
    char spRank;                // 0x00
    ListHead spList;            // 0x04
    void *spSkill;              // 0x08
    GameObject *caster;         // 0x0C
    int spRand;                 // 0x10
    Spell(char r, void *s, GameObject *c);
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};

void objectAddToRunList(GameObject *o);
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
extern char D_00486180[];
extern char D_00477BA0[];

// A stand-in with the one virtual used.
class Skill {
public:
    char pad00[0x60];
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual int getRankValue(int index, int rank);
};

inline Spell::Spell(char r, void *s, GameObject *c)
{
    spRank = r;
    spList.first = 0;
    spSkill = s;
    caster = c;
    syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
    spRand = syncRandState >> 16;
}

class DiseaseTrail : public GameObject {
public:
    Point3 f4C;
    int f58;
    ListHead f5C;
    int rank;                   // 0x60
    Skill *skill;               // 0x64
    DiseaseTrail(int rank, Point3 pos, Point3 dir, GameObject *owner, Skill *skill);
    void msg_run();
};

inline DiseaseTrail::DiseaseTrail(int r, Point3 p, Point3 dir, GameObject *owner, Skill *s) : GameObject(p, 0, 0)
{
    flags |= 0x4421F;
    ListHead *list = &f5C;
    list->first = 0;
    if (owner)
        listOnewayLink(list, (ListHead *)owner, owner);
    skill = s;
    rank = r;
    pos = p;
    radius = 33.0f;
    height = 36.0f;
    objectUpdateInGrid(this);
    f4C = dir;
    f58 = frameNm + skill->getRankValue(1, rank) * 60;
    objectAddToRunList(this);
}

class SpellDiseaseTrail : public Spell {
public:
    ListHead trail;            // 0x18
    Point3 at;                  // 0x1C
    int pad28;
    float end;                  // 0x2C: frameNm + 180 when it was made
    SpellDiseaseTrail(Point3 at, int rank, Creature *caster, Skill *skill);
    void run(Point3 p, short heading);
};

SpellDiseaseTrail::SpellDiseaseTrail(Point3 a, int r, Creature *c, Skill *s) : Spell(r, s, (GameObject *)c)
{
    caster = (GameObject *)c;
    ListHead *l = &trail;
    l->first = 0;
    spRank = r;
    spSkill = s;
    at = a;
    end = (int)(frameNm + 180.0f);
    DiseaseTrail *t = new (blockAlloc(sizeof(DiseaseTrail))) DiseaseTrail(spRank, at, at, caster, (Skill *)spSkill);
    if (t) {
        listOnewayLink(l, (ListHead *)t, t);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486180, D_00477BA0), caster->pos, 1.0f);
    }
}

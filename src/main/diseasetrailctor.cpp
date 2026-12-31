// DiseaseTrail's constructor (unit main/SkillDiseaseTrail), on its own: skill.h clashes with creature.h (both define Spell).
#include "gameobject.h"

void objectAddToRunList(GameObject *o);

#include "skill.h"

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

// A trail of disease left by the spell: lives for the skill's second rank value in seconds' worth of frames.
DiseaseTrail::DiseaseTrail(int r, Point3 p, Point3 dir, GameObject *owner, Skill *s) : GameObject(p, 0, 0)
{
    flags |= 0x4421F;
    if (owner)
        listOnewayLink(&f5C, (ListHead *)owner, owner);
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

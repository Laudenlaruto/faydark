// The base Skill::cast and Skill::piggyBackCast (unit main/GameObject_3): skills without their own cast do nothing.
// Stand-in declarations: skill.h does not declare them.
#include "item.h"

class Creature;

class Skill {
public:
    int cast(int rank, Creature *c, Point3 at, short heading);
    int piggyBackCast(int rank, Creature *c, Point3 at, short heading);
};

int Skill::cast(int rank, Creature *c, Point3 at, short heading) { return 0; }

int Skill::piggyBackCast(int rank, Creature *c, Point3 at, short heading) { return 0; }

// FireStorm (unit main/SkillFireStorm), on its own: SkillFireStorm::cast in the skill files only needs the declaration.
#include "gameobject.h"
#include "creature.h"
#include "light.h"
#include "vec.h"

void soundStopSound(int id);

class FireStorm : public GameObject {
public:
    ListHead f4C;
    Light light;                // 0x50
    char pad8C[0xA4 - 0x50 - sizeof(Light)];
    int sound;                  // 0xA4
    ~FireStorm();
};

FireStorm::~FireStorm()
{
    soundStopSound(sound);
    sound = -1;
    lightDeactivate(&light);
}

void objectAddToRunList(GameObject *o);
void objectUpdateInGrid(GameObject *o);
extern int frameNm;

class FireStormFlare : public GameObject {
public:
    int f4C;
    float f50;
    Skill *skill;               // 0x54
    int f58;
    short f5C;
    short f5E;
    Point3 f60;
    int f6C;                    // frame the flare dies
    FireStormFlare(Point3 at, Point3 vel, int owner, Skill *skill, float scale);
};

FireStormFlare::FireStormFlare(Point3 at, Point3 vel, int owner, Skill *s, float scale) : GameObject(at, 0, 0)
{
    skill = s;
    flags |= 0x421D;
    f4C = owner;
    pos = at;
    f58 = 0;
    f5C = 0;
    f6C = frameNm + 0x78;
    f60 = vel;
    radius = scale * 12.0f;
    f50 = scale;
    objectUpdateInGrid(this);
    objectAddToRunList(this);
}

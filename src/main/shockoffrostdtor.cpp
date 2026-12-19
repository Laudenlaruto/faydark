// ShockOfFrost::~ShockOfFrost (unit main/SkillShockOfFrost), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"
#include "light.h"

void lightDeactivate(Light *l);

class ShockOfFrost : public Projectile {
public:
    ListHead f54;               // 0x54
    Light light;                // 0x58
    ~ShockOfFrost();
};

// Takes its light off the grid; the lists and the projectile go with it.
ShockOfFrost::~ShockOfFrost()
{
    lightDeactivate(&light);
}

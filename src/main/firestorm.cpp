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

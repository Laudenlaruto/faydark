// HammerOfWrath::~HammerOfWrath (unit main/SkillHammerOfWrath), on its own: the HammerOfWrath object is declared only as
// far as its destructor uses it.
#include "gameobject.h"
#include "list.h"

extern signed char wrathHammerCount;

class HammerOfWrath : public GameObject {
public:
    char pad4C[0x4C - sizeof(GameObject)];
    ListHead f4C;               // 0x4C
    ListHead f50;               // 0x50
    virtual ~HammerOfWrath();
};

// One fewer hammer in flight (never below zero); the two lists release themselves.
HammerOfWrath::~HammerOfWrath()
{
    if (--wrathHammerCount < 0)
        wrathHammerCount = 0;
}

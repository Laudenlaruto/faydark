// Wheel::~Wheel (unit main/Vehicle), on its own: the shared Vehicle header does not declare the wheel.
#include "gameobject.h"
#include "animationstate.h"

// Fills the gap between the object and its animation state.
struct WheelGap {
    char pad_gap[0x54 - sizeof(GameObject)];
};

class Wheel : public GameObject, public WheelGap, public AnimationState {
public:
    char pad_wheel[0x1B8 - 0x54 - sizeof(AnimationState)];
    virtual ~Wheel();
};

Wheel::~Wheel() {}

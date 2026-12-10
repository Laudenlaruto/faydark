// Vehicle::~Vehicle (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "gameobject.h"
#include "animationstate.h"
#include "list.h"

// Fills the gap between the object and its animation state.
struct VehicleGap {
    char pad_gap[0x78 - sizeof(GameObject)];
};

class Vehicle : public GameObject, public VehicleGap, public AnimationState {
public:
    char pad_vehicle[0x858 - 0x78 - sizeof(AnimationState)];
    ListHead list;              // 0x858
    char pad85C[0x86C - 0x85C];
    int index;                  // 0x86C: this vehicle's slot in vehicleList
    virtual ~Vehicle();
};

extern Vehicle *vehicleList[];
extern int vehicleCount;

// Closes the gap it leaves in vehicleList, renumbering the vehicles after it.
Vehicle::~Vehicle()
{
    for (int i = index; i < vehicleCount - 1; i++) {
        vehicleList[i] = vehicleList[i + 1];
        vehicleList[i]->index--;
    }
    vehicleCount--;
}

// Wheel::msg_run (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "gameobject.h"

extern _worldHeader *world;
extern "C" float sqrtf(float);

class Vehicle {
public:
    char pad000[0x180];
    int f180;                   // 0x180
    char pad184[0x72C - 0x184];
    float wheelVelocity[4][3];  // 0x72C: per wheel (12 bytes each)
};

class Wheel : public GameObject {
public:
    char pad_wheel[0x15C - sizeof(GameObject)];
    int f15C;                   // 0x15C
    char pad160[0x178 - 0x160];
    float f178;                 // 0x178
    char pad17C[0x180 - 0x17C];
    int index;                  // 0x180: this wheel's slot in its vehicle
    int driven;                 // 0x184
    int inWater;                // 0x188
    Vehicle *vehicle;           // 0x18C
    void msg_run();
};

// Stirs the water under the wheel: more ripples the faster it turns, a lazy one now and then when it is still.
void Wheel::msg_run()
{
    f15C = vehicle->f180;
    Point3 at;
    at.x = pos.x;
    at.y = pos.y;
    at.z = pos.z - f178 * 39.0f;
    inWater = worldCheckForWater(world, at, 24.0f, 0);
    if (inWater) {
        float *v = vehicle->wheelVelocity[index];
        int speed = (int)sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        if (speed <= 0) {
            if (eRand() % 20 == 0)
                worldPerturbWater(world, at, 400.0f, 24.0f);
        } else if ((unsigned short)(eRand() & 1) && (int)eRand() % speed != 0) {
            worldPerturbWater(world, at, (float)(speed * 100), 24.0f);
        }
    }
}

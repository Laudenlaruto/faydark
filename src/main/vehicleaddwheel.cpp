// Vehicle::addWheel (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 89/91 aligned, same size: retail forms the wheels[] slot address as (this + 0xC) + (4 * count + 0x410)
// where we fold it to this + (4 * count) + 0x41C; only those two instructions differ.
#ifdef NONMATCHING
#include "gameobject.h"

class Vehicle;

class Wheel : public GameObject {
public:
    char pad_wheel[0x184 - sizeof(GameObject)];
    int driven;                 // 0x184: the engine turns this wheel
    int f188;
    char pad18C[0x1B8 - 0x18C];
    Wheel(char *name, int key, float radius, Vehicle *owner, int index);
};

class Vehicle {
public:
    char pad000[0x334];
    float drivenWheels;         // 0x334: how many wheels the engine turns
    char pad338[0x3E8 - 0x338];
    int wheelCount;             // 0x3E8
    char pad3EC[0x41C - 0x3EC];
    Wheel *wheels[8];           // 0x41C
    char pad43C[0x4D4 - 0x43C];
    Point3 wheelOffset[4];      // 0x4D4
    void addWheel(char *name, int key, float radius, float x, float y, float z);
};

// Puts a new wheel in the next slot (replacing whatever was there), then recounts the driven wheels.
void Vehicle::addWheel(char *name, int key, float radius, float x, float y, float z)
{
    delete wheels[wheelCount];
    Wheel **slot = &wheels[wheelCount];
    wheelOffset[wheelCount].x = x;
    wheelOffset[wheelCount].y = y;
    wheelOffset[wheelCount].z = z;
    Wheel *w = (Wheel *)blockAlloc(sizeof(Wheel));
    if (w)
        new (w) Wheel(name, key, radius, this, wheelCount++);
    *slot = w;
    drivenWheels = 0;
    for (int i = 0; i < wheelCount; i++)
        if (wheels[i]->driven)
            drivenWheels += 1.0f;
}
#endif

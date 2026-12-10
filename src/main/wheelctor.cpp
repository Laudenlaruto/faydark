// Wheel::Wheel (unit main/Vehicle), on its own: the shared Vehicle header does not declare the wheel or these fields.
// NONMATCHING draft, 100/109 aligned, same size: retail loads the 8 into a0 and stores it after the flags, and stores driven (0x184)
// before index (0x180) while keeping index in s4; the scheduler here orders both the other way round.
#ifdef NONMATCHING
#include "creature.h"
#include "animationstate.h"

extern "C" char *strcpy(char *, const char *);
extern "C" char *strstr(const char *, const char *);
void objectAddToRunList(GameObject *o);

// Fills the gap between the object and its animation state.
struct WheelGap {
    _modelHeader *model;        // 0x4C
    _modelHeader *texture;      // 0x50
};

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x4C - 0x1C];
    char lump[4];               // 0x4C: the vehicle's model lump
};

class Wheel : public GameObject, public WheelGap, public AnimationState8 {
public:
    char pad_wheel[0x160 - 0x54 - sizeof(AnimationState8)];
    long long chunks;           // 0x160
    char pad168[0x174 - 0x168];
    float steer;                // 0x174
    float radius2;              // 0x178
    float f17C;                 // 0x17C
    int index;                  // 0x180
    int driven;                 // 0x184
    char pad188[0x18C - 0x188];
    Vehicle *vehicle;           // 0x18C
    char pad190[0x1B8 - 0x190];
    Wheel(char *name, int driven, float steer, Vehicle *vehicle, int index);
    virtual ~Wheel();
};

// A wheel of `vehicle`: loads the model named `name` (and its texture, the same name with ".tex") from the vehicle's lump
// and takes its size from the model's bounding box.
Wheel::Wheel(char *name, int driven, float steer, Vehicle *vehicle, int index) : GameObject(vehicle->pos, 0, 0)
{
    int minX, minY, minZ, maxX, maxY, maxZ;
    char buf[0x80];
    flags |= 0x4001;
    this->vehicle = vehicle;
    capacity = 8;
    strcpy(buf, name);
    strcpy(strstr(buf, ".vif"), ".tex");
    model = (_modelHeader *)lumpFindResource(this->vehicle->lump, name);
    texture = (_modelHeader *)lumpFindResource(this->vehicle->lump, buf);
    chunks = modelGetActiveChunks(model, 0);
    objectAddToRunList(this);
    c28 = 0x18;
    radius = 24.0f;
    modelGetBoundingBox(model, chunks, &minX, &minY, &minZ, &maxX, &maxY, &maxZ);
    this->index = index;
    this->driven = driven;
    this->steer = steer;
    radius2 = (maxZ - minZ) / 2 * 0.02564102411f;
    f17C = radius2 * 3.141592503f * 2.0f;
}
#endif

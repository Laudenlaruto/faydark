// SkulBoat::SkulBoat (unit main/Boat), on its own.
#include "gameobject.h"
#include "creature.h"

extern _worldHeader *world;

// The vehicle base as the boat constructor sees it.
class Vehicle : public GameObject {
public:
    Vehicle(Point3 at, short heading, char **tags, int n);
    void Reset(int n);
    ~Vehicle();                 // vehicledtor.cpp
};

class SkulBoat : public Vehicle {
public:
    char pad4C[0x660 - 0x4C];
    Point3 start;               // 0x660
    SkulBoat(Point3 at, short heading, char **tags);
};

// Puts the boat on the water at its start.
// A vehicle that remembers where it was put and resets afloat.
SkulBoat::SkulBoat(Point3 at, short heading, char **tags) : Vehicle(at, heading, tags, 1)
{
    worldCheckForWater(world, pos, 32.0f, &pos.z);
    start = pos;
    flags &= 0xFFEFFFFF;
    Reset(0);
}

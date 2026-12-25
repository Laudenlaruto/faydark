// LavaTractor::LavaTractor (unit main/LavaTractor), on its own: the shared Vehicle header does not declare these fields.
#include "gameobject.h"

class Vehicle : public GameObject {
public:
    Vehicle(Point3 at, short ang, char **tags, int placed);
    void Reset(int kind);
};

// The base of the lava vehicles; its constructor is inlined, so the position is copied once more.
class LavaVehicle : public Vehicle {
public:
    LavaVehicle(Point3 at, short ang, char **tags) : Vehicle(at, ang, tags, 0) {}
};

class LavaTractor : public LavaVehicle {
public:
    LavaTractor(Point3 at, short ang, char **tags);
    virtual void eventActivate();
};

LavaTractor::LavaTractor(Point3 at, short ang, char **tags) : LavaVehicle(at, ang, tags)
{
    Reset(0);
}

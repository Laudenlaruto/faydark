// LavaTractor::LavaTractor (unit main/LavaTractor), on its own: the shared Vehicle header does not declare these fields.
#include "gameobject.h"

class Vehicle : public GameObject {
public:
    Vehicle(Point3 at, short ang, char **tags, int placed);
    void Reset(int kind);
};

class LavaTractor : public Vehicle {
public:
    LavaTractor(Point3 at, short ang, char **tags);
    virtual void eventActivate();
};

#ifdef NONMATCHING
// NONMATCHING: 9/32 aligned, 0x64 vs 0x80: retail copies the Point3 to a second stack temp (sp+0x10) before the Vehicle
// constructor call; plain, cast and constructor-style arguments all pass the first copy straight through.
LavaTractor::LavaTractor(Point3 at, short ang, char **tags) : Vehicle(at, ang, tags, 0)
{
    Reset(0);
}
#endif

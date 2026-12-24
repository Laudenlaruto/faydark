// SkulBoat::set (unit main/SkulBoat), on its own.
#include "gameobject.h"
#include "creature.h"

class Vehicle : public GameObject {
public:
    char pad4C[0x2FC - 0x4C];
    float f2FC;
    char pad300[0x358 - 0x300];
    float f358, f35C, f360, f364, f368, f36C, f370, f374, f378, f37C, f380;
    int f384, f388;
    float f38C, f390, f394, f398, f39C, f3A0, f3A4, f3A8, f3AC, f3B0, f3B4;
    char pad3B8[0x3E8 - 0x3B8];
    int f3E8;
    char pad3EC[0x414 - 0x3EC];
    int f414;
    char pad418[0x808 - 0x418];
    float *f808, *f80C, *f810, *f814;
    char pad818[0x918 - 0x818];
    float f918, f91C, f920, f924, f928, f92C, f930, f934;
    void setMassAndIBody();
};

class SkulBoat : public Vehicle {
public:
    void set();
};

#ifdef NONMATCHING
// NONMATCHING: 76/82 identical. Only $f14 and $f15 are swapped (45.0 and 0.4615, two stores each). The fields are set in ascending order
// as in LavaTractor::set, which matches.
// The boat's mass, drag and hull tuning.
void SkulBoat::set()
{
    f374 = 10000.0f;
    f380 = 250.0f;
    f378 = 120.0f;
    f37C = 120.0f;
    setMassAndIBody();
    f3A0 = 50.0f;
    f3A4 = 50.0f;
    f3A8 = 50.0f;
    f3AC = 50.0f;
    f39C = 15.0f;
    f398 = 25.0f;
    f414 = 1;
    f358 = 150.0f;
    f35C = 45.0f;
    f360 = 30.0f;
    f364 = 45.0f;
    f368 = 0.8999999762f;
    f36C = -0.04999999702f;
    f370 = -0.09999999404f;
    f2FC = 1.099999905f;
    f3B0 = 40.0f;
    f3B4 = 2.0f;
    f918 = 0.461538434f;
    f91C = 90000.0f;
    f920 = 5000.0f;
    f924 = 1.0f;
    f928 = 0.461538434f;
    f92C = 90000.0f;
    f930 = 5000.0f;
    f934 = 1.0f;
    f808 = &f918;
    f80C = &f928;
    f810 = &f928;
    f814 = &f918;
    f38C = 1.0f;
    f384 = 0;
    f388 = 0;
    f3E8 = 0;
    f390 = 1.0f;
    f394 = 0.04999999702f;
}
#endif

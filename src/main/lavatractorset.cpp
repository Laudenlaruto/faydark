// LavaTractor::set (unit main/LavaTractor), on its own: the shared Vehicle header does not declare these fields.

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
    void addWheel(char *model, int a, float b, float c, float d, float e);
};

class LavaTractor : public Vehicle {
public:
    void set();
};

extern char D_00476D30[];
extern char D_00476D40[];

// The tractor's mass, drag, hull and its four wheels.
void LavaTractor::set()
{
    f374 = 2021.0f;
    f378 = 152.0f;
    f380 = 250.0f;
    f37C = 88.0f;
    setMassAndIBody();
    f3A0 = 79.0f;
    f3A4 = 111.0f;
    f3A8 = 113.0f;
    f3AC = 96.0f;
    f39C = 15.0f;
    f398 = 25.0f;
    f358 = 105.0f;
    f35C = 40.0f;
    f360 = 26.0f;
    f364 = 27.429541f;
    f368 = 0.8999999762f;
    f36C = -1.616773f;
    f370 = -5.925798893f;
    f2FC = 2.389903784f;
    f3B0 = 16.269703f;
    f3B4 = 2.0f;
    f384 = 0;
    f388 = 0;
    f414 = 0;
    f3E8 = 0;
    addWheel(D_00476D30, 1, 1.0f, 31.0f, -89.0f, -19.0f);
    addWheel(D_00476D40, 1, 0.0f, 47.0f, 63.0f, -19.0f);
    addWheel(D_00476D40, 1, 0.0f, -47.0f, 63.0f, -19.0f);
    addWheel(D_00476D30, 1, 1.0f, -31.0f, -89.0f, -19.0f);
    f918 = 0.4102564f;
    f91C = 14248.0f;
    f920 = 2004.0f;
    f924 = 1.0f;
    f928 = 0.4102564f;
    f92C = 14737.0f;
    f930 = 2131.0f;
    f934 = 1.006972f;
    f808 = &f918;
    f80C = &f928;
    f810 = &f928;
    f814 = &f918;
    f38C = 7.905735f;
    f390 = 0.632904f;
    f394 = 0.007000999991f;
}

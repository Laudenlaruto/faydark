// LavaTractor::set (unit main/LavaTractor), on its own: the shared Vehicle header does not declare these fields.

class Vehicle {
public:
    char pad000[0x2FC];
    float f2FC;                         // 0x2FC
    char pad300[0x358 - 0x300];
    float f358, f35C, f360, f364, f368, f36C, f370;
    float f374, f378, f37C, f380;       // 0x374: mass and body size
    int i384, i388;
    char pad38C[4];
    float f38C, f390, f394, f398, f39C, f3A0, f3A4, f3A8, f3AC, f3B0, f3B4;
    char pad3B8[0x3E8 - 0x3B8];
    int i3E8;
    char pad3EC[0x414 - 0x3EC];
    int i414;
    char pad418[0x808 - 0x418];
    float *p808, *p80C, *p810, *p814;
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

#ifdef NONMATCHING
// NONMATCHING: 97/155 aligned, same size (0x26c): the stores and constant loads are scheduled in a different order
// (retail loads 79, 113, 15, 25 first and keeps 111 and 96 for after the 2.0); a permuter candidate.
// Sets up the tractor's physics: mass, body size, wheels and engine curve constants.
void LavaTractor::set()
{
    f374 = 2021.0f;
    f378 = 152.0f;
    f380 = 250.0f;
    f37C = 88.0f;
    setMassAndIBody();
    f3A0 = 79.0f;
    f3A8 = 113.0f;
    f39C = 15.0f;
    f398 = 25.0f;
    f358 = 105.0f;
    f35C = 40.0f;
    f360 = 26.0f;
    f364 = 27.42954063f;
    f368 = 0.8999999762f;
    f36C = -1.61677289f;
    f370 = -5.925798893f;
    f2FC = 2.389903784f;
    f3B0 = 16.26970291f;
    f3B4 = 2.0f;
    f3A4 = 111.0f;
    f3AC = 96.0f;
    i384 = 0;
    i388 = 0;
    i414 = 0;
    i3E8 = 0;
    addWheel(D_00476D30, 1, 1.0f, 31.0f, -89.0f, -19.0f);
    addWheel(D_00476D40, 1, 0.0f, 47.0f, 63.0f, -19.0f);
    addWheel(D_00476D40, 1, 0.0f, -47.0f, 63.0f, -19.0f);
    addWheel(D_00476D30, 1, 1.0f, -31.0f, -89.0f, -19.0f);
    float *a = &f918;
    float *b = &f928;
    f924 = 1.0f;
    f91C = 14248.0f;
    f394 = 0.007000999991f;
    f920 = 2004.0f;
    f928 = 0.4102563858f;
    f92C = 14737.0f;
    f930 = 2131.0f;
    f934 = 1.006971955f;
    p810 = b;
    p814 = a;
    f38C = 7.905734539f;
    f390 = 0.6329039931f;
    f918 = 0.4102563858f;
    p808 = a;
    p80C = b;
}
#endif

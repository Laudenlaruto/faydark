// srs/VIWalkCamera: Halt and OrbitRight. The class is partial.
#include "vimath.h"

class VIWalkCamera {
public:
    int Halt();
    int OrbitRight(float amount);

    char pad0[200];
    VIVect3 fC8;                // 0x0C8
    VIVect3 fD4;                // 0x0D4
    VIVect3 fE0;                // 0x0E0
    VIVect3 fEC;                // 0x0EC
    char padF8[336 - 248];
    VIVect3 f150;               // 0x150
    VIVect3 f15C;               // 0x15C
    VIVect3 f168;               // 0x168
    VIVect3 f174;               // 0x174
    char pad180[440 - 384];
    VIVect3 f1B8;               // 0x1B8
    VIVect3 orbitForce;         // 0x1C4
    float f1D0;
    float f1D4;
    float f1D8;
    char pad1DC[496 - 476];
    float orbitSpeed;           // 0x1F0
    char pad1F4[528 - 500];
    VIVect3 f210;               // 0x210
    VIVect3 f21C;               // 0x21C
    float f228;
    float f22C;
    float f230;
    char pad234[636 - 564];
    int mode;                   // 0x27C
};

int VIWalkCamera::Halt()
{
    f168.Set(0.0f, 0.0f, 0.0f);
    f150.Set(0.0f, 0.0f, 0.0f);
    f174.Set(0.0f, 0.0f, 0.0f);
    f15C.Set(0.0f, 0.0f, 0.0f);
    f21C.Set(0.0f, 0.0f, 0.0f);
    f210.Set(0.0f, 0.0f, 0.0f);
    f22C = f230 = 0.0f;
    fE0.Set(0.0f, 0.0f, 0.0f);
    fC8.Set(0.0f, 0.0f, 0.0f);
    fEC.Set(0.0f, 0.0f, 0.0f);
    fD4.Set(0.0f, 0.0f, 0.0f);
    orbitForce.Set(0.0f, 0.0f, 0.0f);
    f1B8.Set(0.0f, 0.0f, 0.0f);
    f1D4 = f1D8 = 0.0f;
    return 0;
}

int VIWalkCamera::OrbitRight(float amount)
{
    VIVect3 delta;
    VIVect3 axis;
    if (mode == 1 || mode == 3) {
        amount = amount >? -1.0f;
        amount = amount <? 1.0f;
        axis.Set(1.0f, 0.0f, 0.0f);
        delta.AddScaled(axis, orbitSpeed);
        orbitForce.AddScaled(delta, amount);
    }
    return 0;
}

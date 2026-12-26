// VIWalkCamera::OrbitIn.

class VIOrbitVector {
public:
    VIOrbitVector() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class VIWalkCamera {
public:
    int OrbitIn(float amount);

    char pad0[0x1D8];
    float f1D8;
    char pad1DC[0x1F4 - 0x1DC];
    float f1F4;
    char pad1F8[0x27C - 0x1F8];
    int mMode;
};

int VIWalkCamera::OrbitIn(float amount)
{
    VIOrbitVector position;
    VIOrbitVector target;

    if (mMode == 1 || mMode == 3) {
        float a = amount >? -1.0f;
        a = a <? 1.0f;
        amount = -a;
        f1D8 += f1F4 * amount;
    }
    return 0;
}

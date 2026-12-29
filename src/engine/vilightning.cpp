// Small accessors of srs/VILightning. The classes are partial: only the members these functions touch.

struct VIColor32F {
    float r, g, b, a;
};

class VILightning {
public:
    void SetColor(const VIColor32F &newColor);
    float Charge() const;
    void SetCharge(float a0);
    void SetMaxBranchCount(int a0);

    char pad0[0x18B0 - 0x0];
    VIColor32F color;           // 0x18B0
    int f18C0;
    char pad18C4[0x18C8 - 0x18C4];
    float f18C8;
};

float VILightning::Charge() const
{
    return f18C8;
}

void VILightning::SetCharge(float a0)
{
    f18C8 = a0;
}

void VILightning::SetMaxBranchCount(int a0)
{
    f18C0 = a0 < 4 ? a0 : 3;
}

void VILightning::SetColor(const VIColor32F &newColor)
{
    color = newColor;
}

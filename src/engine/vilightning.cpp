// Small accessors of srs/VILightning. The classes are partial: only the members these functions touch.

class VILightning {
public:
    float Charge() const;
    void SetCharge(float a0);

    char pad0[0x18C8 - 0x0];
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

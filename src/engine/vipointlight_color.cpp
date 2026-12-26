// VIPointLight colour accessors.
struct VIColor32F {
    float r, g, b, a;
};

class VIPointLight {
public:
    char pad0[0x40];
    VIColor32F color;       // 0x40
    int SetColor(VIColor32F &c);
    VIColor32F GetColor() const;
};

int VIPointLight::SetColor(VIColor32F &c)
{
    color = c;
    return 0;
}

#ifdef NONMATCHING
// retail has jr; nop after the last sdr, ours fills the delay slot.
VIColor32F VIPointLight::GetColor() const
{
    return color;
}
#endif

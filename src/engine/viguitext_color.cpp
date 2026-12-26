// VIGUIText roll-over colour.
struct VIColor32F {
    float r, g, b, a;
};

class VIGUIText {
public:
    char pad0[0xA8];
    VIColor32F rollColor;   // 0xA8
    VIColor32F GetRollColor();
};

#ifdef NONMATCHING
// retail has jr; nop after the last sdr, ours fills the delay slot.
VIColor32F VIGUIText::GetRollColor()
{
    return rollColor;
}
#endif

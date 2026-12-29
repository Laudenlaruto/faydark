// VIFont: the color of its text. The classes are partial.

struct VIColor32 {
    unsigned char r, g, b, a;
};

struct VIColor32F {
    float r, g, b, a;

    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    VIColor32F &operator=(const VIColor32 &color)
    {
        r = color.r * (1.0f / 255.0f);
        g = color.g * (1.0f / 255.0f);
        b = color.b * (1.0f / 255.0f);
        a = color.a * (1.0f / 255.0f);
        return *this;
    }
};

class VIFont {
public:
    void SetTextColor(const VIColor32 &color);

    VIColor32F textColor;       // 0x00
};

void VIFont::SetTextColor(const VIColor32 &color)
{
    textColor = color;
}

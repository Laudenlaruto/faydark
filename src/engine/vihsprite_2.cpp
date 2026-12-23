// Small accessors of srs/VIHSprite_2. The classes are partial: only the members these functions touch.

class VIHSprite {
public:
    int GetDefaultAnim();
    float GetDefaultScale() const;

    char pad0[0xD0 - 0x0];
    float fD0;
    char padD4[0x184 - 0xD4];
    int f184;
};

int VIHSprite::GetDefaultAnim()
{
    return f184;
}

float VIHSprite::GetDefaultScale() const
{
    return fD0;
}

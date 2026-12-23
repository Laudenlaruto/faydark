// Small accessors of srs/VIPointSprite_2. The classes are partial: only the members these functions touch.

class VIPointSprite {
public:
    int GetPointType();

    char pad0[0x40 - 0x0];
    int f40;
};

int VIPointSprite::GetPointType()
{
    return f40;
}

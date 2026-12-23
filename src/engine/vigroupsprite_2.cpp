// Small accessors of srs/VIGroupSprite_2. The classes are partial: only the members these functions touch.

class VIGroupSprite {
public:
    int GetNumMembers();

    char pad0[0x40 - 0x0];
    int f40;
};

int VIGroupSprite::GetNumMembers()
{
    return f40;
}

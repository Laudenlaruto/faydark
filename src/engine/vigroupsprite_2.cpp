// Small accessors of srs/VIGroupSprite_2. The classes are partial: only the members these functions touch.

class VISprite;
struct VIGroupSpriteMember {
    VISprite *sprite;
    char pad4[0x20 - 4];
};

class VIGroupSprite {
public:
    int GetNumMembers();
    VISprite *GetMemberSprite(int a0);

    char pad0[0x40 - 0x0];
    int f40;
    VIGroupSpriteMember members[1];
};

int VIGroupSprite::GetNumMembers()
{
    return f40;
}

VISprite *VIGroupSprite::GetMemberSprite(int a0)
{
    return members[a0].sprite;
}

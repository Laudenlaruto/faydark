// Small accessors of srs/VICSprite_2. The classes are partial: only the members these functions touch.

class VICSprite {
public:
    int GetSkeletonType();
    int GetRace();
    int GetSex();
    int IsDead();

    char pad0[0x194 - 0x0];
    int f194;
    int f198;
    int f19C;
    char pad1A0[0x1168 - 0x1A0];
    int f1168;
};

int VICSprite::GetSkeletonType()
{
    return f194;
}

int VICSprite::GetRace()
{
    return f198;
}

int VICSprite::GetSex()
{
    return f19C;
}

int VICSprite::IsDead()
{
    return f1168;
}

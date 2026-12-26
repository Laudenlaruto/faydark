// Small accessors of srs/VILODSprite_2. The classes are partial: only the members these functions touch.

struct VILODLevel {
    int sprite;
    int f4;
};

class VILODSprite {
public:
    int GetLevelSprite(int a0);
    int GetNumLevels();
    int SetVisible(int a0);

    char pad0[0x40 - 0x0];
    int f40;
    int f44;
    char pad48[0x4C - 0x48];
    VILODLevel levels[1];       // 0x4C
};

int VILODSprite::GetNumLevels()
{
    return f44;
}

int VILODSprite::SetVisible(int a0)
{
    if (a0) {
    f40 &= ~1;
    } else {
    f40 |= 1;
    }
    return 0;
}

int VILODSprite::GetLevelSprite(int a0)
{
    return levels[a0].sprite;
}

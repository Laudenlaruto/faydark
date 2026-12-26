// Small accessors of srs/VILODSprite_2. The classes are partial: only the members these functions touch.

class VILODSprite {
public:
    int GetNumLevels();
    int SetVisible(int a0);

    char pad0[0x40 - 0x0];
    int f40;
    int f44;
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

// Small accessors of srs/VILODSprite_2. The classes are partial: only the members these functions touch.

class VILODSprite {
public:
    int GetNumLevels();

    char pad0[0x44 - 0x0];
    int f44;
};

int VILODSprite::GetNumLevels()
{
    return f44;
}

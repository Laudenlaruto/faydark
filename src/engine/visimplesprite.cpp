// Small accessors of srs/VISimpleSprite. The classes are partial: only the members these functions touch.

class VISimpleSprite {
public:
    int GetPrimBuffer() const;
    int GetMaterialPal() const;

    char pad0[0x40 - 0x0];
    int f40;
    char pad44[0x48 - 0x44];
    int f48;
};

int VISimpleSprite::GetPrimBuffer() const
{
    return f40;
}

int VISimpleSprite::GetMaterialPal() const
{
    return f48;
}

// Small accessors of srs/VIHSprite. The classes are partial: only the members these functions touch.
class VIScene;

class VIHSprite {
public:
    int Root();
    int End();
    int Size();
    int IsCenterTransformBlending(VIScene & a0);

    char pad0[0x40 - 0x0];
    int f40;
    char pad44[0x12C - 0x44];
    int f12C;
};

int VIHSprite::Size()
{
    return f40;
}

int VIHSprite::IsCenterTransformBlending(VIScene & a0)
{
    return f12C != 0;
}

int VIHSprite::Root()
{
    if (f40)
        return 0;
    return End();
}

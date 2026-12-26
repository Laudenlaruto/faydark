// srs/VIHSpriteAnim.

class VIHSpriteAnim {
public:
    VIHSpriteAnim();
    int Clear();
    int f0;
    int f4;
    char unknown8[0x34 - 8];
    int f34;
};

VIHSpriteAnim::VIHSpriteAnim()
{
    f4 = 0;
    f0 = 0;
    f34 = 0;
    Clear();
}

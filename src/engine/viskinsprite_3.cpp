// srs/VISkinSprite.

class VISkinSprite {
public:
    int SetVisible(int visible);
    char unknown0[0x40];
    int flags;
};

int VISkinSprite::SetVisible(int visible)
{
    if (visible)
        flags &= ~1;
    else
        flags |= 1;
    return 0;
}

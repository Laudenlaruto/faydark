// srs/VIHSprite.

struct VIHSpritePlayback {
    char unknown0[0x28];
    float speed;
    char unknown2C[0x68 - 0x2C];
};

class VIHSprite {
public:
    int SetPlaySpeed(int index, float speed);
    int PrecalcPlayback(int index);
    char unknown0[0x80];
    VIHSpritePlayback *playbacks;
};

int VIHSprite::SetPlaySpeed(int index, float speed)
{
    VIHSpritePlayback &p = playbacks[index];
    p.speed = speed;
    return PrecalcPlayback(index) < 0 ? -1 : 0;
}

// srs/VIHSprite.

class VIScene {
public:
    long GetTime();
};

class VIHSprite {
public:
    int IsCenterTransformBlendComplete(VIScene &scene);
    char unknown0[0x12C];
    int duration;
    long startTime;
};

int VIHSprite::IsCenterTransformBlendComplete(VIScene &scene)
{
    if (!duration || scene.GetTime() - startTime > duration)
        return 1;
    return 0;
}

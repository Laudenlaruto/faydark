// srs/VIHSprite.

class VIScene;
enum VIPlaybackType { VIPlaybackNone };

struct VIAnimation {
    char unknown0[0x1C];
    float speed;
    VIPlaybackType type;
};

class VIScene {
public:
    VIAnimation *Animation(int index);
};

class VIHSprite {
public:
    int AddPlay(int animation, VIScene &scene);
    int AddPlay(int animation, VIPlaybackType type, float speed, VIScene &scene);
};

int VIHSprite::AddPlay(int animation, VIScene &scene)
{
    VIAnimation *a = scene.Animation(animation);
    return AddPlay(animation, a->type, a->speed, scene);
}

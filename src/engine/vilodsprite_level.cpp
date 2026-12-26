// srs/VILODSprite: the sprite of one level of detail.

class VIScene {
public:
    int ReleaseSprite(int id);
    int ShareSprite(int id);
};

struct VILODLevel {
    int sprite;
    float distance;
    int &Sprite() { return sprite; }
};

class VILODSprite {
public:
    int SetLevelSprite(int level, int sprite, VIScene &scene);

    char pad0[0x4C];
    VILODLevel levels[8];           // 0x4C
};

int VILODSprite::SetLevelSprite(int level, int sprite, VIScene &scene)
{
    int &current = (level + levels)->sprite;
    if (current != -1) {
        scene.ReleaseSprite(current);
        current = -1;
    }
    current = sprite;
    scene.ShareSprite(sprite);
    return 0;
}

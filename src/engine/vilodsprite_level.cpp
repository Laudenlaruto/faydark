// srs/VILODSprite: the sprite of one level of detail.

class VIScene {
public:
    int ReleaseSprite(int id);
    int ShareSprite(int id);
};

struct VILODLevel {
    int sprite;
    float distance;
};

class VILODSprite {
public:
    int SetLevelSprite(int level, int sprite, VIScene &scene);

    char pad0[0x4C];
    VILODLevel levels[8];           // 0x4C
};

int VILODSprite::SetLevelSprite(int level, int sprite, VIScene &scene)
{
    if (levels[level].sprite != -1) {
        scene.ReleaseSprite(levels[level].sprite);
        levels[level].sprite = -1;
    }
    levels[level].sprite = sprite;
    scene.ShareSprite(sprite);
    return 0;
}

// srs/VIScene.

struct VISprite {
    char unknown0[0x34];
    int type;
};

class VIScene {
public:
    VISprite *Sprite(int index);
    int GetSpriteType(int index);
    int SetPortals(int enable);
    int flags;
    char unknown4[0x1FE0 - 4];
    float timeOfDay;
};

int VIScene::GetSpriteType(int index)
{
    return Sprite(index)->type;
}

int VIScene::SetPortals(int enable)
{
    if (!enable)
        flags |= 1;
    else
        flags &= ~1;
    return 0;
}

// VIGroupSprite: GetInstType. The classes are partial.

class VIScene;

class VISpriteBase {
public:
    char pad0[60];
    virtual ~VISpriteBase();    // vtable at 0x3C
};

class VISprite : public VISpriteBase {
public:
    virtual int GetInstType(VIScene &scene) const;
};

class VIScene {
public:
    VISprite *Sprite(int index);
};

class VIGroupSprite : public VISprite {
public:
    struct Member {
        int sprite;             // 0x00
        int unknown4[7];
    };

    virtual int GetInstType(VIScene &scene) const;

    int count;                  // 0x40
    Member members[1];          // 0x44
};

// 1 if one of them says so.
int VIGroupSprite::GetInstType(VIScene &scene) const
{
    for (int i = 0; i < count; i++) {
        if (scene.Sprite(members[i].sprite)->GetInstType(scene) == 1)
            return 1;
    }
    return 0;
}

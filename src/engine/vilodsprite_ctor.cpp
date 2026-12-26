// Sprite subclass constructors.

class VISprite {
public:
    VISprite();

    char pad0[0x34];
    int mType;
    int pad38;
    virtual void Update();
};

class VILODSprite : public VISprite {
public:
    VILODSprite();
    virtual void Update();

    int mData;
};

class VISkinSprite : public VISprite {
public:
    VISkinSprite();
    virtual void Update();

    int mData;
};

VILODSprite::VILODSprite()
{
    mType = 7;
    mData = 0;
}

VISkinSprite::VISkinSprite()
{
    mType = 3;
    mData = 0;
}

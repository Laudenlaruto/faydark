// More sprite subclass constructors.

class VISprite {
public:
    VISprite();

    char pad0[0x34];
    int mType;
    int pad38;
    virtual void Update();
};

class VIPointSprite : public VISprite {
public:
    VIPointSprite();
    virtual void Update();

    int f40;
};

class VIFloraSprite : public VISprite {
public:
    VIFloraSprite();
    virtual void Update();

    int f40;
    int f44;
};

class VISimpleSprite : public VISprite {
public:
    VISimpleSprite();
    virtual void Update();

    int f40;
    int f44;
    int f48;
};

class VIStreamAudioSprite : public VISprite {
public:
    VIStreamAudioSprite();
    virtual void Update();

    int f40;
    int f44;
    char f48;
};

VIPointSprite::VIPointSprite()
{
    mType = 2;
    f40 = 0;
}

VIFloraSprite::VIFloraSprite()
{
    mType = 0xD;
    f40 = -1;
    f44 = -1;
}

VISimpleSprite::VISimpleSprite()
{
    mType = 1;
    f40 = -1;
    f44 = -1;
    f48 = -1;
}

VIStreamAudioSprite::VIStreamAudioSprite()
{
    mType = 0xC;
    f40 = 1;
    f44 = 0;
    f48 = 0;
}

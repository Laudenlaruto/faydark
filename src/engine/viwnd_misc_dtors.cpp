// Small destructors of VIWndCombo, VIWndLegal and the VISprite subclasses.

class VIWndLayout {
public:
    char pad0[0x20];
};

class VIWnd : public VIWndLayout {
public:
    virtual ~VIWnd();
};

class VIWndCombo : public VIWnd {
public:
    virtual ~VIWndCombo();
};

class VIWndLegal : public VIWnd {
public:
    virtual ~VIWndLegal();
};

class VISpriteLayout {
public:
    char pad0[0x3C];
};

class VISprite : public VISpriteLayout {
public:
    virtual ~VISprite();
};

class VILODSprite : public VISprite {
public:
    virtual ~VILODSprite();
};

class VIPointLight : public VISprite {
public:
    virtual ~VIPointLight();
};

class VISkinSprite : public VISprite {
public:
    virtual ~VISkinSprite();
};

class VIFloraSprite : public VISprite {
public:
    virtual ~VIFloraSprite();
};

class VIGroupSprite : public VISprite {
public:
    virtual ~VIGroupSprite();
};

class VIPointSprite : public VISprite {
public:
    virtual ~VIPointSprite();
};

class VISoundSprite : public VISprite {
public:
    virtual ~VISoundSprite();
};

class VISimpleSprite : public VISprite {
public:
    virtual ~VISimpleSprite();
};

class VIStreamAudioSprite : public VISprite {
public:
    virtual ~VIStreamAudioSprite();
};

VIWndCombo::~VIWndCombo()
{
}

VIWndLegal::~VIWndLegal()
{
}

VILODSprite::~VILODSprite()
{
}

VIPointLight::~VIPointLight()
{
}

VISkinSprite::~VISkinSprite()
{
}

VIFloraSprite::~VIFloraSprite()
{
}

VIGroupSprite::~VIGroupSprite()
{
}

VIPointSprite::~VIPointSprite()
{
}

VISoundSprite::~VISoundSprite()
{
}

VISimpleSprite::~VISimpleSprite()
{
}

VIStreamAudioSprite::~VIStreamAudioSprite()
{
}

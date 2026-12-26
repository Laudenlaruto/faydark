// Small destructors of VIWndCombo, VIWndLegal and the VISprite subclasses.

class VIWndLayout {
public:
    char pad0[0x20];
};

class VIWnd : public VIWndLayout {
public:
    virtual void Dummy();
    virtual ~VIWnd();
};

class VIWndCombo : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndCombo();
};

class VIWndLegal : public VIWnd {
public:
    virtual void Dummy();
    virtual ~VIWndLegal();
};

class VISpriteLayout {
public:
    char pad0[0x3C];
};

class VISprite : public VISpriteLayout {
public:
    virtual void Dummy();
    virtual ~VISprite();
};

class VILODSprite : public VISprite {
public:
    virtual void Dummy();
    virtual ~VILODSprite();
};

class VIPointLight : public VISprite {
public:
    virtual void Dummy();
    virtual ~VIPointLight();
};

class VISkinSprite : public VISprite {
public:
    virtual void Dummy();
    virtual ~VISkinSprite();
};

class VIFloraSprite : public VISprite {
public:
    virtual void Dummy();
    virtual ~VIFloraSprite();
};

class VIGroupSprite : public VISprite {
public:
    virtual void Dummy();
    virtual ~VIGroupSprite();
};

class VIPointSprite : public VISprite {
public:
    virtual void Dummy();
    virtual ~VIPointSprite();
};

class VISoundSprite : public VISprite {
public:
    virtual void Dummy();
    virtual ~VISoundSprite();
};

class VISimpleSprite : public VISprite {
public:
    virtual void Dummy();
    virtual ~VISimpleSprite();
};

class VIStreamAudioSprite : public VISprite {
public:
    virtual void Dummy();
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

// Destructors of VIGUIText and the buttons.

extern "C" void __wrap_free(void *p);

class VIGUIStringDataModel {
public:
    virtual ~VIGUIStringDataModel();

    char pad0[0x8];
};

class VIGUIObjectLayout {
public:
    char pad0[0x94];
};

class VIGUIObject : public VIGUIObjectLayout {
public:
    virtual void Dummy();
    virtual ~VIGUIObject();
};

class VIGUIText : public VIGUIObject {
public:
    virtual void Dummy();
    virtual ~VIGUIText() {}

    char pad98[0xCC - 0x98];
    VIGUIStringDataModel mModel;                // 0xCC
};

class VIGUIButton : public VIGUIText {
public:
    virtual void Dummy();
    virtual ~VIGUIButton();

    char pad[0x104 - 0xCC - sizeof(VIGUIStringDataModel)];
    char *mText;                                // 0x104
    char *mText2;                               // 0x108
};

class VIGUIToggleButton : public VIGUIObject {
public:
    virtual void Dummy();
    virtual ~VIGUIToggleButton();
};

VIGUIButton::~VIGUIButton()
{
    if (mText) {
        __wrap_free(mText);
        mText = 0;
    }
    if (mText2) {
        __wrap_free(mText2);
        mText2 = 0;
    }
}

VIGUIToggleButton::~VIGUIToggleButton()
{
}

// srs/VIGUIPage: the selector object. Partial classes.
enum VIGUISelectEffect {};

class VIGUIObject {
public:
    int SetSelectEffect(VIGUISelectEffect effect);
    int SetAlphaFadeVal(float value);
};

class VIGUIPage {
public:
    void SetSelector(VIGUIObject *object);

    char pad0[0x68];
    VIGUIObject *selector;          // 0x68
};

void VIGUIPage::SetSelector(VIGUIObject *object)
{
    selector = object;
    object->SetSelectEffect((VIGUISelectEffect)3);
    selector->SetAlphaFadeVal(0.05f);
}

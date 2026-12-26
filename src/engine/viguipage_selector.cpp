// VIGUIPage::SetSelector.

enum VIGUISelectEffect { VIGUI_SELECT_3 = 3 };

class VIGUIObject {
public:
    void SetSelectEffect(VIGUISelectEffect effect);
    void SetAlphaFadeVal(float value);
};

class VIGUIPage {
public:
    void SetSelector(VIGUIObject *object);

    char pad0[0x68];
    VIGUIObject *selector;                      // 0x68
};

#ifdef NONMATCHING
// matches with -G0 only: the float literal goes gp-relative under -G8
void VIGUIPage::SetSelector(VIGUIObject *object)
{
    selector = object;
    object->SetSelectEffect(VIGUI_SELECT_3);
    selector->SetAlphaFadeVal(0.05f);
}
#endif

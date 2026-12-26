// Small accessors of srs/VIGUIComboBox. The classes are partial: only the members these functions touch.

extern "C" void __wrap_free(void *);
extern "C" char *__wrap_strdup(const char *);

class VIGUIComboBox {
public:
    void SetAction(const char *a0);
    int OnKeyUp(int a0);
    void SetPopupSize(int a0, int a1);

    char pad0[0x11C - 0x0];
    int f11C;
    int f120;
    char pad124[0x12C - 0x124];
    char *f12C;
};

int VIGUIComboBox::OnKeyUp(int a0)
{
    return 0;
}

void VIGUIComboBox::SetPopupSize(int a0, int a1)
{
    f11C = a0;
    f120 = a1;
}

void VIGUIComboBox::SetAction(const char *a0)
{
    if (f12C)
        __wrap_free(f12C);
    if (a0)
        f12C = __wrap_strdup(a0);
    else
        f12C = 0;
}

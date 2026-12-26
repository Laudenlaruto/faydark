// Small accessors of srs/VIGUIButton. The classes are partial: only the members these functions touch.

extern "C" void __wrap_free(void *);
extern "C" char *__wrap_strdup(const char *);

class VIGUIButton {
public:
    void SetNextPage(const char *a0);
    void SetAction(const char *a0);
    char pad0[0x104];
    char *f104;
    char *f108;
    int OnKeyUp(int a0);
};

int VIGUIButton::OnKeyUp(int a0)
{
    return 0;
}

void VIGUIButton::SetNextPage(const char *a0)
{
    if (f104)
        __wrap_free(f104);
    if (a0)
        f104 = __wrap_strdup(a0);
    else
        f104 = 0;
}

void VIGUIButton::SetAction(const char *a0)
{
    if (f108)
        __wrap_free(f108);
    if (a0)
        f108 = __wrap_strdup(a0);
    else
        f108 = 0;
}

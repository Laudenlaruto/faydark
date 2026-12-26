// Small accessors of srs/VIWndEdit. The classes are partial: only the members these functions touch.

class VIWndEdit {
public:
    void SetDisplayRows(int a0);
    int IsCrEnabled();
    void EnableSp(int a0);
    int IsSpEnabled();
    int CaretOffset();
    void ClearParams();

    char pad0[0x24 - 0x0];
    int f24;
    int f28;
    char pad2C[0x188 - 0x2C];
    int f188;
    char pad18C[0x194 - 0x18C];
    int f194;
    char pad198[0x1B8 - 0x198];
    int f1B8;
    int f1BC;
};

void VIWndEdit::SetDisplayRows(int a0)
{
    f188 = a0;
}

int VIWndEdit::IsCrEnabled()
{
    return f1B8;
}

void VIWndEdit::EnableSp(int a0)
{
    f1BC = a0;
}

int VIWndEdit::IsSpEnabled()
{
    return f1BC;
}

int VIWndEdit::CaretOffset()
{
    return f194;
}

void VIWndEdit::ClearParams()
{
    f24 = 0;
    f28 = 0;
}

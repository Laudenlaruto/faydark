// Small accessors of srs/VIWndEdit_2. The classes are partial: only the members these functions touch.

class VIWndEdit {
public:
    float Fade() const;
    int GetText();
    void SetParam1(int a0);
    void SetParam2(int a0);
    void SetMode(int a0);

    char pad0[0x24 - 0x0];
    int f24;
    int f28;
    char pad2C[0x168 - 0x2C];
    float f168;
    char pad16C[0x18C - 0x16C];
    int f18C;
    char pad190[0x1A8 - 0x190];
    int f1A8;
};

float VIWndEdit::Fade() const
{
    return f168;
}

int VIWndEdit::GetText()
{
    return f1A8;
}

void VIWndEdit::SetParam1(int a0)
{
    f24 = a0;
}

void VIWndEdit::SetParam2(int a0)
{
    f28 = a0;
}

void VIWndEdit::SetMode(int a0)
{
    f18C = a0;
}

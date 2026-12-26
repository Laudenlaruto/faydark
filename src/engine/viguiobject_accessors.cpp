// Small members of srs/VIGUIObject. The class is partial: only the members these functions touch.

class VIGUIObject {
public:
    void SetSize(short a0, short a1);
    void SetButtonPosition(short a0, short a1);
    void SetImageOffset(short a0, short a1);
    void SetAlpha(float a0);

    char pad0[0x3A - 0x0];
    short f3A;
    short f3C;
    char pad3E[0x68 - 0x3E];
    short f68;
    short f6A;
    short f6C;
    short f6E;
    float f70;
    char pad74[0x78 - 0x74];
    float f78;
};

void VIGUIObject::SetSize(short a0, short a1)
{
    f3A = a0;
    f3C = a1;
}

void VIGUIObject::SetButtonPosition(short a0, short a1)
{
    f68 = a0;
    f6A = a1;
}

void VIGUIObject::SetImageOffset(short a0, short a1)
{
    f6C = a0;
    f6E = a1;
}

void VIGUIObject::SetAlpha(float a0)
{
    f70 = a0;
    f78 = a0;
}

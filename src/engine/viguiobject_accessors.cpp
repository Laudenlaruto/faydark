// Small members of srs/VIGUIObject. The class is partial: only the members these functions touch.

extern "C" char *strncpy(char *, const char *, unsigned int);

#include "viparticle.h"

class VIGUIObject {
public:
    void SetBGColor(VIColor32F a0);
    void SetSize(short a0, short a1);
    void SetButtonPosition(short a0, short a1);
    void SetImageOffset(short a0, short a1);
    void SetAlpha(float a0);
    void SetPosition(short a0, short a1);
    void SetName(const char *a0);
    void CleanUp();

    static int m_alphaFillMaterial;

    char pad0[0x30 - 0x0];
    short f30;
    short f32;
    char pad34[0x36 - 0x34];
    short f36;
    char pad38[0x3A - 0x38];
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
    char pad7C[0x84 - 0x7C];
    VIColor32F bgColor;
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

void VIGUIObject::SetPosition(short a0, short a1)
{
    f30 = a0;
    f36 = a0;
    f32 = a1;
}

void VIGUIObject::SetName(const char *a0)
{
    if (a0)
        strncpy((char *)this, a0, 0x1F);
}

void VIGUIObject::SetBGColor(VIColor32F a0)
{
    bgColor = a0;
}

void VIGUIObject::CleanUp()
{
    m_alphaFillMaterial = -1;
}

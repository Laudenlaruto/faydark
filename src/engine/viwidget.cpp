// Small accessors of srs/VIWidget. The classes are partial: only the members these functions touch.

#include "vimath.h"

class VIString {
public:
    static void strcpy16(unsigned short *, unsigned int, const unsigned short *);
};

class VIWidget {
public:
    ~VIWidget();
    void Free();
    void Reset();
    int Type() const;
    const char *Label() const;
    int Value() const;
    int State() const;
    void SetState(int a0);
    int OptionCount() const;
    int Selection() const;
    void SetSelection(int a0);
    int ListSelection() const;
    int Error() const;
    void SetError(int a0);
    VIWidget();
    void SetLabel(const unsigned short *a0);
    void SetListSelection(int a0);

    int f0;
    char f4;
    char pad5[0x44 - 0x5];
    VIVect2I f44;
    char pad4C[0x54 - 0x4C];
    int f54;
    int f58;
    int f5C;
    char pad60[0x68 - 0x60];
    int f68;
    char pad6C[0x70 - 0x6C];
    int f70;
    char pad74[0x78 - 0x74];
    int f78;
};

VIWidget::~VIWidget()
{
}

void VIWidget::Reset()
{
    f70 = 0;
}

int VIWidget::Type() const
{
    return f0;
}

const char *VIWidget::Label() const
{
    return &f4;
}

int VIWidget::Value() const
{
    return f54;
}

int VIWidget::State() const
{
    return f58;
}

void VIWidget::SetState(int a0)
{
    f58 = a0;
}

int VIWidget::OptionCount() const
{
    return f78;
}

int VIWidget::Selection() const
{
    return f58;
}

void VIWidget::SetSelection(int a0)
{
    f58 = a0;
}

int VIWidget::ListSelection() const
{
    return f68;
}

int VIWidget::Error() const
{
    return f5C;
}

void VIWidget::SetError(int a0)
{
    f5C = a0;
}

VIWidget::VIWidget() : f0(0)
{
    f5C = 0;
    f58 = 0;
    f54 = 0;
}

void VIWidget::SetLabel(const unsigned short *a0)
{
    VIString::strcpy16((unsigned short *)&f4, 0x40, a0);
}

void VIWidget::SetListSelection(int a0)
{
    if (a0 < 0)
        a0 = 0;
    if (a0 >= f78 - 1)
        a0 = f78 - 1;
    f68 = a0;
}

void VIWidget::Free()
{
    if (f54)
        delete[] (char *)f54;
    f54 = 0;
}

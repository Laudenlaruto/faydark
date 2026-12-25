// Small accessors of srs/VIGUIComboBox_2. The classes are partial: only the members these functions touch.

class VIGUIComboBox {
public:
    int GetSelectedIndex();

    char pad0[0x110 - 0x0];
    int f110;
};

int VIGUIComboBox::GetSelectedIndex()
{
    return f110;
}

#include "vicontainers.h"


template int VIList<char *>::End() const;
template int VIList<char *>::Size() const;
template int VIList<char *>::Next(int) const;
template VIList<char *>::VIList();


template VIList<char *>::~VIList();

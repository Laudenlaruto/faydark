// Small accessors of srs/VIGUIComboBox_2.
#pragma implementation "viguicombobox.h"
#include "viguicombobox.h"

template int VIList<char *>::End() const;
template int VIList<char *>::Size() const;
template int VIList<char *>::Next(int) const;
template VIList<char *>::VIList();

template VIList<char *>::~VIList();

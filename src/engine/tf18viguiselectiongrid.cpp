// Container instantiations of srs/tf18VIGUISelectionGrid.
#include "vicontainers.h"

class VIGUIObject;

template int VIList<VIGUIObject *>::End() const;
template int VIList<VIGUIObject *>::Size() const;
template int VIList<VIGUIObject *>::Next(int) const;
template VIList<VIGUIObject *>::VIList();


template VIList<VIGUIObject *>::~VIList();

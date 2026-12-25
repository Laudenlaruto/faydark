// Container instantiations of srs/tf10VIFlatFile.
#include "vicontainers.h"

class VIFlatFile;

template VIList<VIFlatFile *>::VIList();
template int VIList<VIFlatFile *>::End() const;
template int VIList<VIFlatFile *>::Next(int) const;


template VIList<VIFlatFile *>::~VIList();

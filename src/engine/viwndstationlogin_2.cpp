// Container instantiations of srs/VIWndStationLogin_2.
#include "vicontainers.h"

class VIWorldLeaf;
class VIWorldNode;
class VIWorldRegion;
class VIZone;

template VIArray<VIZone>::VIArray();
template VIArray<VIWorldRegion>::VIArray();
template VIArray<int>::VIArray();
template VIArray<VIWorldNode>::VIArray();
template VIArray<VIWorldLeaf>::VIArray();

#include "vicontainers.h"

template VIArray<int>::~VIArray();

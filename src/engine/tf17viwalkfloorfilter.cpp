// Container instantiations of srs/tf17VIWalkFloorFilter.
#include "vicontainers.h"

class VICollBuffer;

template VIPool<VICollBuffer *>::VIPool();
template int VIPool<VICollBuffer *>::End() const;
template int VIPool<VICollBuffer *>::Size() const;

#include "vicontainers.h"

class VIClipEntry;
class VIPlane;
class VIVect3;

template VIPool<VICollBuffer *>::~VIPool();
template int VIPool<VICollBuffer *>::Clear();

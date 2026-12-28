// VIPool<VILoaderTrans>::DestroyPool, with Next() and End() inlined.
#define VIPOOL_INLINE_END
#define VIPOOL_INLINE_NEXT
#include "vicontainers.h"
struct VILoaderTrans { int unknown[12]; }; // a placeholder of retail's size

template int VIPool<VILoaderTrans>::DestroyPool();

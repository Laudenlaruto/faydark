// VIPool<VIHSpritePlayNode>::DestroyPool, with Next() inlined but not End().
#define VIPOOL_INLINE_NEXT
#include "vicontainers.h"
struct VIHSpritePlayNode { int unknown[11]; }; // a placeholder of retail's size

template int VIPool<VIHSpritePlayNode>::DestroyPool();

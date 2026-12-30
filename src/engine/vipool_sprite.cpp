// The containers of VIHSprite: VIPool iterators, as retail inlined them into DestroyPool().
#define VIPOOL_INLINE_ITERATORS
#define VIPOOL_CALL_DESTROYPOOL
#include "vicontainers.h"
// The element types are placeholders of retail's size.
struct VIHSpriteAttachment { int unknown[2]; };
struct VIHSpritePlay { int unknown[24]; };

template int VIPool<VIHSpriteAttachment>::DestroyPool();
template int VIPool<VIHSpritePlay>::DestroyPool();
template int VIPool<VIHSpriteAttachment>::Allocate();     // after DestroyPool(), which it calls

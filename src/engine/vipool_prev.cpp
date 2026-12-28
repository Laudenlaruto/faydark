// VIPool<T>::Prev: the element before an iterator; from End(), the last one.
#include "vicontainers.h"
// The element types are placeholders of retail's size.
struct VIHSpriteAttachment { int unknown[2]; };
struct VIEEBucket { int unknown[4]; };

template int VIPool<VIHSpriteAttachment>::Prev(int) const;
template int VIPool<VIEEBucket>::Prev(int) const;
